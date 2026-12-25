/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "usb_mic.h"
#include "script_drive.h"
#include "../audio/cue_sound.h"
#include "../model/talk_controls.h"
#include "../model/talk_gate.h"
#include <hal/hal.h>
#include <esp_private/usb_phy.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <mooncake_log.h>
#include <soc/rtc_cntl_struct.h>
#include <tusb.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cstring>
#include <string>
#include <string_view>

static_assert(model::TalkGate::SampleRate == USB_MIC_SAMPLE_RATE);
static_assert(model::TalkSession::OpenMs == 0 || audio_cue::Chosen.start.length < model::TalkSession::OpenMs);

namespace {

constexpr const char* Tag  = "UsbMic";
constexpr int BlockSamples = USB_MIC_SAMPLE_RATE / 200;  // 5 ms
constexpr int QueueSamples = USB_MIC_SAMPLE_RATE / 125;  // 8 ms, absorbs the block size and clock drift
constexpr uint32_t AllowMs = 300;
// Clear on the wrist, but short enough to die away before the microphone opens.
constexpr uint32_t PulseMs         = 40;
constexpr uint8_t PulseStrength    = 45;
constexpr int SpeakerLead          = 2;    // Blocks. Covers a late turn of the audio task.
constexpr int SpeakerBlocks        = 7;    // One more than the driver holds.
constexpr uint32_t DetachMs        = 100;  // Long enough for the computer to notice that the old device left.
constexpr uint32_t TaskStackBytes  = 4096;
constexpr UBaseType_t UsbPriority  = 12;
constexpr UBaseType_t MicPriority  = 11;
constexpr BaseType_t Core          = 1;  // The UI runs on core 0.
constexpr uint8_t EndpointIn       = 0x81;
constexpr uint8_t DriveEndpointOut = 0x02;
constexpr uint8_t DriveEndpointIn  = 0x82;
constexpr uint8_t DriveInterface   = 2;
constexpr const char* Manufacturer = "M5Stack";
constexpr const char* Product      = "StopWatch Mic";

enum StringIndex : uint8_t { StringLanguage, StringManufacturer, StringProduct, StringSerial };

// The TinyUSB callbacks have no context argument, and there is only one USB port.
std::atomic_bool stream_open{false};
std::atomic_bool stream_restarted{false};

constexpr tusb_desc_device_t DeviceDescriptor = {
    .bLength            = sizeof(tusb_desc_device_t),
    .bDescriptorType    = TUSB_DESC_DEVICE,
    .bcdUSB             = 0x0200,
    .bDeviceClass       = 0,
    .bDeviceSubClass    = 0,
    .bDeviceProtocol    = 0,
    .bMaxPacketSize0    = CFG_TUD_ENDPOINT0_SIZE,
    .idVendor           = 0x303A,  // Espressif, with TinyUSB's example product ID for an audio device.
    .idProduct          = 0x4010,
    .bcdDevice          = 0x0101,
    .iManufacturer      = StringManufacturer,
    .iProduct           = StringProduct,
    .iSerialNumber      = StringSerial,
    .bNumConfigurations = 1,
};

// First USB Audio Class 1: microphone -> USB stream, with no volume or mute control and no output of any kind.
// Then the drive with the scripts.
constexpr int TerminalBytes = TUD_AUDIO10_DESC_INPUT_TERM_LEN + TUD_AUDIO10_DESC_OUTPUT_TERM_LEN;
constexpr int ConfigBytes   = TUD_CONFIG_DESC_LEN + TUD_AUDIO10_DESC_STD_AC_LEN + TUD_AUDIO10_DESC_CS_AC_LEN(1) +
                            TerminalBytes + 2 * TUD_AUDIO10_DESC_STD_AS_LEN + TUD_AUDIO10_DESC_CS_AS_INT_LEN +
                            TUD_AUDIO10_DESC_TYPE_I_FORMAT_LEN(1) + TUD_AUDIO10_DESC_STD_AS_ISO_EP_LEN +
                            TUD_AUDIO10_DESC_CS_AS_ISO_EP_LEN + TUD_MSC_DESC_LEN;

constexpr uint8_t ConfigDescriptor[] = {
    TUD_CONFIG_DESCRIPTOR(1, 3, 0, ConfigBytes, 0, 500),
    TUD_AUDIO10_DESC_STD_AC(0, 0, StringProduct),
    TUD_AUDIO10_DESC_CS_AC(0x0100, TerminalBytes, 1),
    TUD_AUDIO10_DESC_INPUT_TERM(1, AUDIO_TERM_TYPE_IN_GENERIC_MIC, 0, 1, AUDIO10_CHANNEL_CONFIG_NON_PREDEFINED, 0, 0),
    TUD_AUDIO10_DESC_OUTPUT_TERM(2, AUDIO_TERM_TYPE_USB_STREAMING, 0, 1, 0),
    TUD_AUDIO10_DESC_STD_AS_INT(1, 0, 0, 0),
    TUD_AUDIO10_DESC_STD_AS_INT(1, 1, 1, 0),
    TUD_AUDIO10_DESC_CS_AS_INT(2, 1, AUDIO10_DATA_FORMAT_TYPE_I_PCM),
    TUD_AUDIO10_DESC_TYPE_I_FORMAT(1, 2, 16, USB_MIC_SAMPLE_RATE),
    TUD_AUDIO10_DESC_STD_AS_ISO_EP(EndpointIn, TUSB_XFER_ISOCHRONOUS | TUSB_ISO_EP_ATT_ASYNCHRONOUS,
                                   USB_MIC_PACKET_BYTES, 1, 0),
    TUD_AUDIO10_DESC_CS_AS_ISO_EP(0, AUDIO10_CS_AS_ISO_DATA_EP_LOCK_DELAY_UNIT_UNDEFINED, 0),
    TUD_MSC_DESCRIPTOR(DriveInterface, 0, DriveEndpointOut, DriveEndpointIn, 64),
};
static_assert(sizeof(ConfigDescriptor) == ConfigBytes);

bool selectPhy(usb_phy_controller_t controller, usb_phy_handle_t& handle)
{
    usb_phy_config_t config = {};
    config.controller       = controller;
    config.target           = USB_PHY_TARGET_INT;
    config.otg_mode         = controller == USB_PHY_CTRL_OTG ? USB_OTG_MODE_DEVICE : USB_PHY_MODE_DEFAULT;
    config.otg_speed        = USB_PHY_SPEED_FULL;
    const auto result       = usb_new_phy(&config, &handle);
    if (result != ESP_OK) mclog::tagError(Tag, "usb phy: {}", esp_err_to_name(result));
    return result == ESP_OK;
}

void selectSerialPort()
{
    // Installing the PHY for the serial port switches the pins back. The driver is not needed after that.
    usb_phy_handle_t phy = nullptr;
    if (selectPhy(USB_PHY_CTRL_SERIAL_JTAG, phy)) usb_del_phy(phy);
}

}  // namespace

/* -------------------------------------------------------------------------- */
/*                              TinyUSB callbacks                             */
/* -------------------------------------------------------------------------- */
extern "C" {

const uint8_t* tud_descriptor_device_cb()
{
    return reinterpret_cast<const uint8_t*>(&DeviceDescriptor);
}

const uint8_t* tud_descriptor_configuration_cb(uint8_t)
{
    return ConfigDescriptor;
}

const uint16_t* tud_descriptor_string_cb(uint8_t index, uint16_t)
{
    static uint16_t descriptor[33];
    std::string text;
    switch (index) {
        case StringLanguage:
            descriptor[0] = (TUSB_DESC_STRING << 8) | 4;
            descriptor[1] = 0x0409;
            return descriptor;
        case StringManufacturer:
            text = Manufacturer;
            break;
        case StringProduct:
            text = Product;
            break;
        case StringSerial:
            text = GetHAL().getFactoryMacString();
            break;
        default:
            return nullptr;
    }
    for (std::size_t i = 0; i < text.size(); ++i) descriptor[i + 1] = text[i];
    descriptor[0] = (TUSB_DESC_STRING << 8) | (2 * text.size() + 2);
    return descriptor;
}

void tud_umount_cb()
{
    stream_open = false;
}

bool tud_audio_set_itf_cb(uint8_t, const tusb_control_request_t* request)
{
    const bool open = tu_u16_low(request->wValue) != 0;
    if (open) stream_restarted = true;
    stream_open = open;
    return true;
}

}  // extern "C"

/* -------------------------------------------------------------------------- */
/*                                   Session                                  */
/* -------------------------------------------------------------------------- */
namespace usb {

void restoreSerialPort()
{
    if (RTCCNTL.usb_conf.sw_hw_usb_phy_sel && RTCCNTL.usb_conf.sw_usb_phy_sel) selectSerialPort();
}

namespace {

// What the picture shows of a slide. Small enough to be read as a whole while the audio task writes it.
struct SlidePicture {
    static constexpr float One = 10000.0f;
    int16_t lift               = 0;
    bool follows               = false;
    bool hints                 = false;
};

}  // namespace

struct UsbMic::Session {
    ~Session();

    bool start();
    // The computer has opened the stream, and the queue has been filled for it.
    bool isListening() const;

    std::atomic_bool allowed{false};
    std::atomic<uint32_t> allowed_until{0};
    std::atomic_bool blocked{false};
    std::atomic<model::TalkSession::Phase> phase{model::TalkSession::Phase::Off};
    std::atomic_bool pressing{false};
    std::atomic<SlidePicture> slide{SlidePicture{}};
    std::atomic_int level{0};

private:
    using Body = void (Session::*)();

    std::atomic_bool _stopping{false};
    std::atomic_int _running_tasks{0};
    bool _codec_started   = false;
    bool _stack_started   = false;
    usb_phy_handle_t _phy = nullptr;

    model::TalkControls _controls;
    model::TalkSession _talk;
    model::TalkGate _gate;
    audio_cue::Player _cues{audio_cue::Chosen, USB_MIC_SAMPLE_RATE};
    int _speaker_rest   = 0;  // Blocks to leave out.
    bool _speaker_ahead = false;

    template <Body body>
    bool startTask(const char* name, UBaseType_t priority);
    void usbTask();
    void micTask();
    bool updateTalk();
    void alignQueue();
    void send(const int16_t* samples, std::size_t count);
    void feedSpeaker();
};

bool UsbMic::Session::start()
{
    stream_open      = false;
    stream_restarted = false;
    insertScriptDrive();

    _codec_started = GetHAL().startMicStream(USB_MIC_SAMPLE_RATE);
    if (!_codec_started) return false;

    // Taking the PHY detaches the serial port.
    if (!selectPhy(USB_PHY_CTRL_OTG, _phy)) return false;
    GetHAL().delay(DetachMs);

    const tusb_rhport_init_t port = {.role = TUSB_ROLE_DEVICE, .speed = TUSB_SPEED_FULL};
    _stack_started                = tusb_init(0, &port);
    return _stack_started && startTask<&Session::usbTask>("usb_mic_usb", UsbPriority) &&
           startTask<&Session::micTask>("usb_mic_audio", MicPriority);
}

UsbMic::Session::~Session()
{
    if (_stack_started) tud_disconnect();
    _stopping = true;
    while (_running_tasks > 0) GetHAL().delay(2);
    if (_stack_started) tusb_deinit(0);

    if (_phy) {
        usb_del_phy(_phy);
        GetHAL().delay(DetachMs);
        selectSerialPort();
    }
    if (_codec_started) GetHAL().stopMicStream();
}

template <UsbMic::Session::Body body>
bool UsbMic::Session::startTask(const char* name, UBaseType_t priority)
{
    const auto entry = [](void* context) {
        auto& session = *static_cast<Session*>(context);
        (session.*body)();
        --session._running_tasks;  // The session may be gone after this.
        vTaskDelete(nullptr);
    };
    ++_running_tasks;
    if (xTaskCreatePinnedToCore(entry, name, TaskStackBytes, this, priority, nullptr, Core) == pdPASS) return true;
    --_running_tasks;
    mclog::tagError(Tag, "cannot start task {}", name);
    return false;
}

void UsbMic::Session::usbTask()
{
    while (!_stopping) tud_task_ext(20, false);
}

void UsbMic::Session::micTask()
{
    std::array<int16_t, BlockSamples> input;
    std::array<int16_t, BlockSamples> output;

    while (!_stopping) {
        if (!GetHAL().readMicStream(input.data(), input.size())) {
            input.fill(0);
            GetHAL().delay(BlockSamples * 1000 / USB_MIC_SAMPLE_RATE);
        }
        _gate.process(input.data(), output.data(), output.size(), updateTalk());
        level = std::max(level.load(), _gate.peak());
        send(output.data(), output.size());
        feedSpeaker();
    }

    // Let a last cue end by itself. The writes wait until the speaker has room.
    while (_cues.playing() && _speaker_rest == 0) feedSpeaker();
    for (int i = 0; i < SpeakerBlocks; ++i) feedSpeaker();
}

bool UsbMic::Session::isListening() const
{
    return tud_mounted() && !tud_suspended() && stream_open && !stream_restarted;
}

bool UsbMic::Session::updateTalk()
{
    const uint32_t now    = GetHAL().millis();
    const bool is_allowed = allowed && static_cast<int32_t>(now - allowed_until) < 0;
    if (!is_allowed) _controls.reset();
    const auto touch  = GetHAL().getTouchPoint();
    const auto event  = _controls.update({
         .now    = now,
         .yellow = GetHAL().isButtonADown(),
         .blue   = GetHAL().isButtonBDown(),
         .touch  = touch.num > 0,
         .x      = touch.x,
         .y      = touch.y,
    });
    const auto output = _talk.update({
        .now       = now,
        .event     = event,
        .allowed   = is_allowed,
        .listening = isListening(),
    });
    if (output.align) alignQueue();
    if (output.start || output.end)
        _cues.play(output.start ? audio_cue::Player::Cue::Start : audio_cue::Player::Cue::End);
    if (output.pulse) GetHAL().vibrate(PulseMs, PulseStrength);
    blocked  = _talk.blocked();
    phase    = _talk.phase();
    pressing = _controls.buttons().pressing();
    // After the phase, so that the picture never sees a slide end before it sees what has come of it.
    const auto& finger = _controls.slide();
    slide              = SlidePicture{int16_t(finger.lift() * SlidePicture::One), finger.follows(), finger.hints()};
    return output.open;
}

// Drops what is waiting and fills the queue to its target. Only silence is waiting when this is called.
void UsbMic::Session::alignQueue()
{
    static constexpr std::array<int16_t, QueueSamples> silence = {};
    tud_audio_clear_ep_in_ff();
    tud_audio_n_set_ep_in_fifo_threshold(0, sizeof(silence));
    tud_audio_write(silence.data(), sizeof(silence));
}

void UsbMic::Session::send(const int16_t* samples, std::size_t count)
{
    if (!stream_open || tud_suspended()) return;

    if (stream_restarted.exchange(false)) alignQueue();
    tud_audio_write(samples, count * sizeof(int16_t));
}

void UsbMic::Session::feedSpeaker()
{
    // Another sound of the watch is playing or has just ended. Its last samples must run out first.
    if (_speaker_rest > 0) {
        --_speaker_rest;
        return;
    }
    std::array<int16_t, BlockSamples> samples{};
    if (!_speaker_ahead) {
        for (int i = 0; i < SpeakerLead; ++i) GetHAL().writeSpeakerStream(samples.data(), samples.size());
    }
    _cues.next(samples.data(), samples.size());
    _speaker_ahead = GetHAL().writeSpeakerStream(samples.data(), samples.size());
    if (!_speaker_ahead) _speaker_rest = SpeakerBlocks;
}

/* -------------------------------------------------------------------------- */
/*                                   UsbMic                                   */
/* -------------------------------------------------------------------------- */
UsbMic::UsbMic() = default;

UsbMic::~UsbMic()
{
    stop();
}

bool UsbMic::start()
{
    if (_session) return true;
    _session = std::make_unique<Session>();
    if (!_session->start()) stop();
    return _session != nullptr;
}

void UsbMic::stop()
{
    _session.reset();
}

UsbMic::Status UsbMic::status() const
{
    Status status;
    if (!_session) return status;
    status.connected = tud_mounted() && !tud_suspended();
    status.listening = _session->isListening();
    status.blocked   = _session->blocked;
    status.pressing  = _session->pressing;

    const SlidePicture slide = _session->slide;  // Before the phase: see updateTalk().
    status.hints             = slide.hints;
    status.follows           = slide.follows;
    status.lift              = slide.lift / SlidePicture::One;
    status.phase             = _session->phase;
    return status;
}

void UsbMic::allowTalk()
{
    if (!_session) return;
    _session->allowed_until = GetHAL().millis() + AllowMs;
    _session->allowed       = true;
}

void UsbMic::forbidTalk()
{
    if (_session) _session->allowed = false;
}

int UsbMic::takeLevel()
{
    return _session ? _session->level.exchange(0) : 0;
}

}  // namespace usb
