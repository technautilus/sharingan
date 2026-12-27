/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Eyes to which no word applies: this test is built with the eyes of the watch as it comes, and with kinds and tags that
// none of them has (tests/CMakeLists.txt). So every effect and every change that asks for a word asks in vain. An eye
// whose power has nothing to show still uses it: its lids answer, nothing else is seen, and it goes on as before.
// Built once more with the words of the watch as it comes, it takes them from a file that has none of them.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include "taken.h"
#include <cmath>
#include <cstdio>

using namespace eyes;

int main()
{
    constexpr float Refresh = 1.0f / 59.0f;
    const Effects effects;
    int uses = 0, moved = 0;
#ifdef STRANGERS_TAKEN
    constexpr WordLists Lists{"calm wild", "sings"};
    take_words(Lists);
    const std::vector<EyeDesign> all = as_in_a_file(designs(), Lists);
#else
    const auto all = designs();
#endif
    for (const EyeDesign& eye : all) {
        need(eye.kind == NoKind && eye.tags == 0, std::string(eye.name) + " has none of the words of this build");
        for (int i = 0; i < Effects::Count; ++i) need(!effects[i].fits(eye), std::string("no effect is for ") + eye.name);
        for (const EyeDesign& next : all)
            if (const Change* how = &changes::Roster::pick(eye, next).change; &next != &eye)
                need(how != &changes::Tomoe::How && how != &changes::Awakening::How,
                     "a change that asks for a word is not taken, and another one is");
        for (uint32_t seed = 1; seed <= 6; ++seed) {
            Life life(seed);
            life.be(eye);
            while (!life.awake()) life.update(Refresh, true);
            life.cast();
            life.update(Refresh, true);
            need(life.casting(), "an eye that is asked uses its power, whatever it can show");
            const Pose asked = life.pose();
            float most       = 0.0f;
            int pictures     = 0;
            for (; life.casting(); life.update(Refresh, true), ++pictures) {
                const Pose pose = life.pose();
                need(pose.turn == 0.0f && pose.split == 0.0f && pose.blood == Pose{}.blood && pose.negative == Pose{}.negative,
                     "nothing of an effect is seen");
                most = std::fmax(most, std::fabs(pose.upper - asked.upper));
                need(pictures < 59 * 12, "and it comes to its end");
            }
            ++uses, moved += most > 0.02f;
            for (int i = 0; i < 59 * 5; ++i) life.update(Refresh, true);
            need(!life.casting(), "and the eye lives on");
        }
    }
    need(moved > uses / 2, "its lids answer: " + std::to_string(moved) + " of " + std::to_string(uses));
    std::printf("eye_strangers_test: %d uses of the power with nothing to show, the lids moved in %d\nok\n", uses, moved);
}
