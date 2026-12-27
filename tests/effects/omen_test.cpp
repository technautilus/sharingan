/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/omen.h"
#include "effect_check.h"

using namespace eyes;

// It is bright at once and on you; then it looks far to one side, with narrower lids and still bright; and it is on you
// again before the light has gone out.
int main()
{
    Omen omen;
    for (const uint8_t kind : {kinds::Tomoe, kinds::Mangekyo, kinds::Eternal, kinds::Rinnegan})
        check(omen, eye_of(kind));
    int left = 0, right = 0;
    for (uint32_t seed = 1; seed <= 200; ++seed) {
        Dice dice(seed * 2654435761u);
        omen.plan({eye_of(kinds::Rinnegan), 4.6f}, dice);
        omen.begin();
        float bright = 0.0f, went = 0.0f, back = 0.0f, aside = 0.0f, narrow = 0.0f;
        for (float time = Refresh; !omen.over(); time += Refresh) {
            omen.update(Refresh);
            Pose pose;
            omen.show(pose);
            Lean lean;
            omen.lean(lean);
            const float far = std::fabs(lean.look_x);
            if (bright == 0.0f && pose.glow > 0.8f) bright = time;
            if (went == 0.0f && far > 0.1f) went = time;
            if (far > 0.1f) assert(pose.glow > 0.8f);  // While it looks there, the light is on.
            if (far > 0.1f) back = time;
            if (far > std::fabs(aside)) aside = lean.look_x;
            narrow = std::max(narrow, lean.upper);
            assert(lean.upper < 0.17f && lean.lower < 0.23f);  // The lids narrow, and do not shut.
            pose.glow = 0.0f;
            assert(pose == Pose{});  // It lights the eye, and moves nothing of the ball or the pattern.
        }
        assert(bright > 0.0f && bright < 0.25f && went > bright + 0.2f);
        assert(std::fabs(aside) > 0.6f && narrow > 0.1f);
        assert(back - went > 1.5f && back - went < 2.1f && back < 3.1f);
        ++(aside < 0.0f ? left : right);
    }
    assert(left > 60 && right > 60);
    std::puts("a light, and a look at what you do not see");
}
