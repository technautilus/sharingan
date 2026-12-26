/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <array>

namespace eyes {

/**
 * @brief Remembers which strips of the panel show nothing but the night, so that they are not drawn and sent again.
 *
 * The panel keeps what it was sent. Above and below the eye more than half of the strips are black in every picture,
 * and the bus takes longer to send a black strip than the watch takes to draw it: sent each time, they cost a quarter
 * of a refresh in waiting for the bus.
 *
 * Nothing else draws on the panel while the app runs. Should something do so one day, it would stay in a strip that is
 * never sent: so with every second picture one strip is sent in any case, each in its turn.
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
        _black.fill(false);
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

    // Whether a strip of this picture must be drawn and sent. Dark, all of it is black in this picture. Asked once
    // for a strip of a picture: what is needed is sent.
    bool needed(int strip, bool dark)
    {
        const bool there = dark && _black[strip];
        _black[strip]    = dark;
        return !there || strip == _again;
    }

private:
    std::array<bool, Strips> _black{};  // The panel shows nothing but black there.
    int _pictures = 0;
    int _turn     = 0;   // The strip that was last sent again,
    int _again    = -1;  // and the one of this picture, if it has one.
};

}  // namespace eyes
