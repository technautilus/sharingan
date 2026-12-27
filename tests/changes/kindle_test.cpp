/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The change in which the light goes out and the next eye lights up in the dark (changes/kindle.h).
#undef NDEBUG
#include "change_film.h"
#include <algorithm>

using namespace eyes;
using changes::Kindle;

namespace {

// The light of all pixels of each picture, 0..1 of the most that there can be. The first key comes at once, the others
// at their picture.
std::vector<float> lights(int from, const std::vector<Press>& presses, int pictures = 120)
{
    const auto screen = std::make_unique<EyeScreen>(from);
    Picture picture;
    for (int i = 0; i < 100; ++i) screen->update(Refresh);
    std::vector<float> all;
    for (int i = 0; i < pictures; ++i) {
        for (const Press& press : presses)
            if (press.picture == i) screen->step(press.eye - screen->current());
        draw(*screen, picture);
        double sum = 0.0;
        for (const uint16_t pixel : picture) sum += brightness(pixel);
        all.push_back(float(sum / (190.0 * picture.size())));
    }
    return all;
}

}  // namespace

int main()
{
    assert(gets("nagato", "itachi", Kindle::How) && gets("nagato", "momoshiki", Kindle::How));
    assert(!gets("itachi", "sasuke", Kindle::How));  // Both have a white.

    const int white = eye_named("itachi"), none = eye_named("nagato"), last = eye_named("momoshiki_gold");
    for (const auto& [from, to] : {std::pair{white, none}, {none, white}, {none, last}}) {
        for (const Seen& one : film(from, {{0, to}})) assert(one.turned == 0.0f && one.smear == 0.0f);
        const auto seen  = lights(from, {{0, to}});
        const auto least = std::min_element(seen.begin(), seen.end());
        std::printf("from eye %d to %d it is dark after %d pictures\n", from + 1, to + 1, int(least - seen.begin()));
        assert(*least < 0.002f && seen.front() > 0.02f && seen.back() > 0.02f);
        // The light goes and comes once.
        for (auto at = seen.begin() + 1; at <= least; ++at) assert(*at < at[-1] + 0.004f);
        // Softly: no picture has much more light than the one before it, or less.
        const float full = std::max(seen.front(), seen.back());
        for (std::size_t i = 1; i < seen.size(); ++i) assert(std::fabs(seen[i] - seen[i - 1]) < 0.2f * full);
    }
    // A key in the dark: the next change begins with a light eye, and the light does not come back at one blow.
    const auto seen  = lights(white, {{0, none}});
    const int dark   = int(std::min_element(seen.begin(), seen.end()) - seen.begin());
    const auto twice = lights(white, {{0, none}, {dark, last}});
    const float full = twice.back();
    assert(full > 0.02f);
    for (std::size_t i = 1; i < twice.size(); ++i) assert(twice[i] - twice[i - 1] < 0.3f * full);
    std::puts("ok");
}
