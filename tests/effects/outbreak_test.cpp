/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Rage is held back, breaks out, and is stopped (effects/outbreak.h).
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/outbreak.h"
#include "with_lids.h"

using namespace eyes;

int main()
{
    Outbreak outbreak;
    const EyeDesign& eye = eye_of(kinds::Tomoe);
    for (const EyeDesign& every : designs()) assert(outbreak.fits(every));
    check(outbreak, eye);

    float fewest = 100.0f, most = 0.0f, shortest = 100.0f;
    for (uint32_t seed = 1; seed <= 100; ++seed) {
        const float pace = 2.85f + 0.003f * seed;
        const auto shown = moments(outbreak, eye, seed, pace);
        const int count  = int(shown.size());
        // The break: from one picture to the next the lids are on their way to wide open.
        int breaks = 0;
        while (breaks < count && shown[breaks].lean.upper > -0.01f) ++breaks;
        assert(breaks < count && shown[breaks - 1].pose.near < -0.1f);
        // Until then it trembles in its size, six to eight times in a second: so often it is pulled back.
        std::vector<float> pulls;
        for (int i = 1; i + 1 < breaks; ++i) {
            const float here = shown[i].pose.near;
            if (shown[i].at > 2.4f / pace && here > shown[i - 1].pose.near && here >= shown[i + 1].pose.near)
                pulls.push_back(shown[i].at);
        }
        assert(pulls.size() == 8);
        const float often = 7.0f / (pulls.back() - pulls.front());
        fewest = std::min(fewest, often), most = std::max(most, often);
        // The upper lid gets angrier all the while, and is wholly angry when it breaks. It stays angry, but less: so it
        // is seen that it is torn open.
        for (int i = 1; i < breaks; ++i) assert(shown[i].lean.slant >= shown[i - 1].lean.slant);
        assert(shown[breaks - 1].lean.slant > 0.95f);
        for (int i = breaks + 3; shown[i].at < shown[breaks].at + 0.6f; ++i)
            assert(shown[i].lean.slant > 0.55f && shown[i].lean.slant < 0.65f);
        // The lids are torn open in a twentieth of a second or little more.
        assert(shown[breaks + 3].lean.upper < -0.9f && shown[breaks + 3].lean.lower < -0.9f);
        // At the height all stops: nothing moves that anybody could see.
        float still = 0.0f, longest = 0.0f;
        for (int i = breaks + 1; i < count; ++i) {
            const bool same = std::fabs(shown[i].pose.near - shown[i - 1].pose.near) < 2e-3f &&
                              std::fabs(shown[i].lean.upper - shown[i - 1].lean.upper) < 0.02f;
            still           = same && shown[i].pose.near > 0.1f ? still + Refresh : 0.0f;
            longest         = std::max(longest, still);
        }
        shortest = std::min(shortest, longest);
        for (const Moment& now : shown)
            assert(now.pose.glow == 0.0f && now.pose.turn == 0.0f && now.lean.look_x == 0.0f &&
                   now.lean.smile == 0.0f && now.lean.slant >= 0.0f);
    }
    std::printf("outbreak: it trembles %.1f to %.1f times in a second, and stands still for %.2f s or longer\n", fewest,
                most, shortest);
    assert(fewest >= 6.0f && most <= 8.0f && shortest >= 0.6f);
    std::puts("ok");
}
