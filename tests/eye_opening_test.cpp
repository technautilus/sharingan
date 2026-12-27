/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Opening the app with less and less fast memory. With -fsanitize=address it also finds what is used after it was
// given back.
//
//   c++ -std=c++20 -Wall -Wextra -fsanitize=address,undefined tests/eye_opening_test.cpp -o build/eye_opening_test && build/eye_opening_test
#undef NDEBUG
#include "../main/apps/app_eyes/engine/model/opening.h"
#include <array>
#include <cassert>
#include <cstdio>
#include <memory>
#include <numeric>
#include <vector>

namespace {

int fast  = 0;  // KB of the fast memory that are left,
int parts = 0;  // and pieces that somebody has, in both memories.

// A piece of memory: in the fast one if it fits.
struct Piece {
    explicit Piece(int size) : _size(size), _fast(size <= fast), _bytes(new char[size]())
    {
        ++parts;
        if (_fast) fast -= _size;
    }
    Piece(const Piece&)            = delete;
    Piece& operator=(const Piece&) = delete;
    ~Piece()
    {
        --parts;
        if (_fast) fast += _size;
    }
    bool isFast() const
    {
        return _fast;
    }
    void use()
    {
        for (int i = 0; i < _size; ++i) ++_bytes[i];
    }

private:
    int _size;
    bool _fast;
    std::unique_ptr<char[]> _bytes;
};

// The sizes of the real ones, in KB. Parts of the picture may be outside of the fast memory.
constexpr std::array Sizes{16, 40, 44, 3, 7, 20, 8, 9};
constexpr int Strip = 15;

struct Picture {
    std::vector<std::unique_ptr<Piece>> pieces;
    Picture()
    {
        for (const int size : Sizes) pieces.push_back(std::make_unique<Piece>(size));
    }
    bool allFast() const
    {
        for (const auto& piece : pieces)
            if (!piece->isFast()) return false;
        return true;
    }
    void use()
    {
        for (const auto& piece : pieces) piece->use();
    }
};

struct Display {
    std::array<std::unique_ptr<Piece>, 2> strips;
    bool start()  // As DirectDisplay::start(): both strips must be fast.
    {
        for (auto& strip : strips) {
            strip = std::make_unique<Piece>(Strip);
            if (!strip->isFast()) return false;
        }
        return true;
    }
    void use()
    {
        for (const auto& strip : strips) strip->use();
    }
};

}  // namespace

int main()
{
    int first = 0, second = 0, none = 0;
    for (int size = 0; size <= 250; ++size) {
        // And a display that does not open for another reason, once or always.
        for (int broken = 0; broken <= 2; ++broken) {
            fast      = size;
            int tries = 0;
            std::unique_ptr<Picture> picture;
            std::unique_ptr<Display> display;
            const bool open = eyes::openBoth(
                picture, display, [] { return std::make_unique<Picture>(); },
                [&] {
                    auto made = std::make_unique<Display>();
                    const bool started = made->start();
                    if (tries++ < broken || !started) made.reset();
                    return made;
                });
            // It opens whenever the strips fit in alone.
            assert(open == (size >= 2 * Strip && broken < 2));
            assert(open == bool(picture) && open == bool(display));
            if (open) {
                assert(parts == int(Sizes.size()) + 2);
                picture->use(), display->use();
                if (size >= std::accumulate(Sizes.begin(), Sizes.end(), 2 * Strip)) assert(picture->allFast());
                broken == 0 && tries == 1 && picture->allFast() ? ++first : ++second;
            } else {
                assert(parts == 0 && fast == size);
                ++none;
            }
            picture.reset(), display.reset();
            assert(parts == 0 && fast == size);
        }
    }
    assert(first > 0 && second > 0 && none > 0);
    std::printf("all fast at once: %d, with parts outside or at the second try: %d, not opened: %d\nok\n", first, second,
                none);
}
