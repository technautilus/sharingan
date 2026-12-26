/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/effects/effects.h"
#include "effect_check.h"
#include <set>
#include <string>

using namespace eyes;

// The roster, and what one use of the power picks from it.
int main()
{
    Effects effects;
    // Every effect has its own name, is found by it, and some eye can show it.
    std::set<std::string> names;
    for (int i = 0; i < Effects::Count; ++i) {
        const Effect& effect = effects[i];
        assert(names.insert(effect.name()).second && effects.named(effect.name()) == i && effect.over());
        bool fits = false;
        for (const EyeDesign& eye : designs()) fits = fits || effect.fits(eye);
        assert(fits);
    }
    assert(effects.named("no such effect") == Effects::None && !effects.busy() && effects.left() == 0.0f);
    const int8_t turn = effects.named("turn"), rings = effects.named("ring_push");

    Dice dice(7);
    for (const EyeDesign& eye : designs()) {
        std::array<int, Effects::Count> first{};
        int followed = 0, uses = 0;
        int8_t last = Effects::None;
        for (; uses < 400; ++uses) {
            const Effects::Program program = effects.pick(eye, last, dice);
            // Every eye shows its power with something, and only with what it can show.
            assert(program.count >= 1 && program.count <= int(program.parts.size()) && !program.parts[0].together);
            for (int i = 0; i < program.count; ++i) assert(effects[program.parts[i].effect].fits(eye));
            if (eye.level == Level::Rinnegan) {
                // The last eyes: their rings, and with them what turns.
                assert(program.parts[program.count - 1].effect == rings);
                assert(program.count == (effects[turn].fits(eye) ? 2 : 1));
                if (program.count == 2) assert(program.parts[0].effect == turn && program.parts[1].together);
                continue;
            }
            // Not the same as the last time; and what follows is something else, after it.
            assert(program.parts[0].effect != last);
            if (program.count == 2) assert(program.parts[1].effect != program.parts[0].effect && !program.parts[1].together);
            followed += program.count == 2;
            last = program.parts[0].effect;
            ++first[last];
        }
        if (eye.level == Level::Rinnegan) continue;
        assert(followed > uses / (2 * Effects::FollowOf) && followed < 2 * uses / Effects::FollowOf);
        // All that it can show come up, about as often as each other.
        int can = 0;
        for (int i = 0; i < Effects::Count; ++i) can += effects[i].fits(eye);
        for (int i = 0; i < Effects::Count; ++i) assert(effects[i].fits(eye) ? first[i] > uses / (2 * can) : first[i] == 0);
        // Asked for, an effect is shown alone: but not one that the eye cannot show.
        for (int8_t wish = 0; wish < Effects::Count; ++wish) {
            const Effects::Program program = effects.pick(eye, last, dice, wish);
            if (effects[wish].fits(eye)) assert(program.count == 1 && program.parts[0].effect == wish);
            else assert(program.parts[0].effect != wish);
        }
    }
    std::printf("%d effects, %zu eyes\n", Effects::Count, designs().size());
    std::puts("ok");
}
