/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <cstdint>
#include <memory>

namespace usb {

// Call first at startup. If the watch restarted while the port was a microphone, the chip still has the serial
// port switched off, and the watch could not be flashed over USB.
void restoreSerialPort();

/**
 * @brief Turns the USB port from the built-in serial port into a microphone named "StopWatch Mic", and back.
 *
 * Audio streams for as long as the computer asks for it. It is digital silence unless talk is held. Samples
 * only pass through short RAM buffers.
 */
class UsbMic {
public:
    struct Status {
        bool connected = false;  // The computer has configured the microphone and the bus is active.
        bool listening = false;  // An app on the computer is reading the microphone.
    };

    UsbMic();
    ~UsbMic();

    // Takes the USB port. Returns false, with the serial port restored, if anything fails.
    bool start();
    // Gives the USB port back to serial and frees everything.
    void stop();

    Status status() const;
    // Opens the microphone after the given time; until then the computer hears silence.
    void startTalk(uint32_t silenceMs);
    // Keeps it open for a moment. Call it on every loop while the button is held: if the caller stalls, the
    // microphone closes by itself.
    void holdTalk();
    void releaseTalk();
    // Peak level of what is being sent, 0..32768.
    int level() const;

private:
    struct Session;
    std::unique_ptr<Session> _session;
};

}  // namespace usb
