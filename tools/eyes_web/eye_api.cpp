/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_api.h"
#include "engine.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <numbers>
#include <vector>

namespace {

using namespace eyes;

constexpr int Pixels = ScreenSize * ScreenSize;

// Puts the strips of a screen together, as the panel of the watch does.
void draw(EyeScreen& screen, std::vector<uint16_t>& picture)
{
    static std::vector<uint16_t> strip(ScreenSize * EyeRaster::StripRows);
    picture.assign(Pixels, 0);
    for (int number = 0; number < EyeRaster::Strips; ++number) {
        const int left = EyeScreen::border(number), width = ScreenSize - 2 * left, top = number * EyeRaster::StripRows;
        for (int half = 0; half < EyeScreen::Halves; ++half) screen.draw(number, half, strip.data());
        for (int row = 0; row < std::min(EyeRaster::StripRows, ScreenSize - top); ++row)
            std::copy_n(&strip[row * width], width, &picture[(top + row) * ScreenSize + left]);
    }
}

void pose(EyeScreen& screen, float seconds)
{
    screen.update(seconds);
    for (int half = 0; half < EyeScreen::Halves; ++half) screen.prepare(half);
    screen.finish();
}

const uint8_t* rgba(const std::vector<uint16_t>& picture)
{
    static std::vector<uint8_t> colours(Pixels * 4);
    uint8_t* to = colours.data();
    for (const uint16_t pixel : picture) {
        const unsigned c = __builtin_bswap16(pixel), r = c >> 11, g = c >> 5 & 63, b = c & 31;
        *to++ = uint8_t(r << 3 | r >> 2), *to++ = uint8_t(g << 2 | g >> 4), *to++ = uint8_t(b << 3 | b >> 2);
        *to++ = 255;
    }
    return colours.data();
}

/**
 * @brief A hand that shakes the watch: what the sensor of the watch would say, and what the app makes of it.
 */
class Hand {
public:
    void shake(bool shaking)
    {
        _shakes = shaking;
    }
    // How hard the watch is shaken, as the app asks for every picture: in use, it does not count.
    float strength(float seconds, bool in_use)
    {
        constexpr float Force = 2.0f, Strokes = 4.0f;  // In g, and so many times to and fro in a second.
        _time = _shakes ? _time + seconds : 0.0f;
        Shaking::Motion motion;
        motion.force = {Force * std::sin(2.0f * std::numbers::pi_v<float> * Strokes * _time), 0.0f, 1.0f};
        _sensor.update(seconds, motion, in_use);
        return _sensor.strength();
    }

private:
    Shaking _sensor;
    bool _shakes = false;
    float _time  = 0.0f;
};

std::unique_ptr<EyeScreen> screen;
std::vector<uint16_t> picture(Pixels);
Hand hand;
bool touched = false;

}  // namespace

int eye_size()
{
    return ScreenSize;
}
float eye_iris()
{
    return feel::Size;
}
int eye_count()
{
    return int(designs().size());
}
int eye_first()
{
    return FirstEye;
}
const char* eye_name(int eye)
{
    return design_file(eye);
}

void eye_open(int eye, uint32_t seed)
{
    screen  = std::make_unique<EyeScreen>(eye, seed);
    hand    = {};
    touched = false;
}
int eye_current()
{
    return screen->current();
}
void eye_step(int eyes)
{
    screen->step(eyes);
}
void eye_touch(int down, int x, int y, uint32_t now)
{
    touched = down != 0;
    screen->touch(touched, x, y, now);
}
void eye_shake(int shaking)
{
    hand.shake(shaking != 0);
}

int eye_fights()
{
    return screen->life().fighting();
}

void eye_draw(float seconds)
{
    screen->shake(hand.strength(seconds, touched || !screen->still()));
    pose(*screen, seconds);
    draw(*screen, picture);
}
const uint16_t* eye_picture()
{
    return picture.data();
}
const uint8_t* eye_rgba()
{
    return rgba(picture);
}

const uint8_t* eye_still(int eye)
{
    // It turns in from the eye before it, as on the watch, and has come to rest long before it blinks.
    const auto other = std::make_unique<EyeScreen>(eye);
    for (int i = 0; i < 100 && !(i > 0 && other->idle()); ++i) pose(*other, EyeScreen::LongestStep);
    static std::vector<uint16_t> still;
    draw(*other, still);
    return rgba(still);
}
