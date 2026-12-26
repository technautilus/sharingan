/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <array>
#include <cstdint>

namespace eyes {

// What a strip of a picture needs.
enum class Sending : uint8_t {
    None,    // The panel shows it already.
    Repeat,  // So it does, but it is the turn of this strip to be sent again.
    Change,  // It changes what the panel shows.
};

// A strip of a picture that is the same in every picture which says the same of it, and what it is then.
enum class Ground : uint8_t {
    None,      // It shows something, and that may be different in every picture.
    Night,     // All of it is black.
    Negative,  // All of it is the night as its negative: one grey, as far as the round screen goes.
    // The night, and blood runs down through it: each streak of the blood either from the top of the strip to its
    // bottom, or not at all. This and the numbers after it say which streaks: bled().
    Bled,
};

// The night with streaks of blood that run through all of it. Each streak is a bit of the number, and without any
// it is the night.
constexpr Ground bled(unsigned streaks)
{
    return streaks == 0 ? Ground::Night : Ground(unsigned(Ground::Bled) + streaks - 1);
}

/**
 * @brief Remembers which strips of the panel show nothing but the night, so that they are not drawn and sent again.
 *
 * The panel keeps what it was sent. Above and below the eye more than half of the strips are black in every picture,
 * and the bus takes longer to send a black strip than the watch takes to draw it: sent each time, they cost a quarter
 * of a refresh in waiting for the bus. While the picture is a negative, the night is one grey instead, and is kept in
 * the same way; and so is a strip of the night that blood runs through, once the blood stands in it.
 *
 * Nothing else draws on the panel while the app runs. Should something do so one day, it would stay in a strip that is
 * never sent: so with every second picture one strip is sent in any case, each in its turn. Such a strip is the same
 * picture over itself, and shows no seam whenever it arrives: unlike a strip that changes the picture, it need not wait
 * for the line that the panel is reading, which may still be a quarter of a refresh away from it.
 */
template <int Strips>
class Night {
public:
    // With every second picture one strip is sent again: each of them once in so many pictures.
    static constexpr int Every = 2;
    static constexpr int Round = Every * Strips;

    // The panel may show anything: when the app opens, and when it draws again after a pause.
    void forget()
    {
        _shown.fill(Ground::None);
    }

    // A picture begins.
    void begin()
    {
        _again = -1;
        if (++_pictures < Every) return;
        _pictures = 0;
        _turn     = (_turn + 1) % Strips;
        _again    = _turn;
    }

    // What a strip of this picture needs, with what it says of itself. Asked once for a strip of a picture: what is
    // needed is drawn and sent.
    Sending needed(int strip, Ground ground)
    {
        const bool there = ground != Ground::None && _shown[strip] == ground;
        _shown[strip]    = ground;
        if (!there) return Sending::Change;
        return strip == _again ? Sending::Repeat : Sending::None;
    }

private:
    std::array<Ground, Strips> _shown{};  // What the panel shows there.
    int _pictures = 0;
    int _turn     = 0;   // The strip that was last sent again,
    int _again    = -1;  // and the one of this picture, if it has one.
};

}  // namespace eyes
