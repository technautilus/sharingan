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
#include <tuple>
#include <vector>

using namespace eyes;

// The list of the effects, and what one use of the power picks from it. A pack may give any list, so this holds for
// any: what a list does not have is asked for nowhere.
int main()
{
    Effects effects;
    // The numbers of the tags that each of them asks for. One that is a class of its own, and no description, asks for none.
    std::vector<uint16_t> asked;
    [&]<typename... Kinds>(const std::tuple<Kinds...>*) {
        const auto look = [&]<typename Kind>(const Kind&) {
            if constexpr (requires { Kind::Words; }) asked.push_back(Kind::numbers());
            else asked.push_back(0);
        };
        (look(Kinds()), ...);
    }(static_cast<const Effects::Roster*>(nullptr));
    // Every effect has its own name, is found by it, and some eye can show it.
    std::set<std::string> names;
    for (int i = 0; i < Effects::Count; ++i) {
        const Effect& effect = effects[i];
        if (!names.insert(effect.name()).second) {
            std::printf("two effects are called \"%s\": each needs a name() of its own\n", effect.name());
            return 1;
        }
        assert(effects.named(effect.name()) == i && effect.over());
        // An effect of the shelf may ask for a tag that only its own pack has. Then no eye here can carry it, and the
        // eyes are given it, so that the rest of what it asks for is held. That the pack has the word is asked by
        // eye_pack_test.cpp.
        const uint16_t lent = asked[i] & NoTag ? asked[i] : 0;
        if (lent) std::printf("%s asks for a tag that this build does not list\n", effect.name());
        bool fits = false;
        for (EyeDesign eye : designs()) {
            eye.tags |= lent;
            fits = fits || effect.fits(eye);
        }
#ifdef EYES_PACK
        // A pack is told by its own test what it carries for nothing: eye_pack_test.cpp.
        if (!fits) std::printf("no eye of the pack can show %s\n", effect.name());
#else
        need(fits, std::string("no eye can show the effect ") + effect.name() + ": its fits() is never true.");
#endif
    }
    assert(effects.named("no such effect") == Effects::None && !effects.busy() && effects.left() == 0.0f);
    // Effects::None for one that is not in the list.
    const int8_t turn = effects.named("turn"), rings = effects.named("ring_push");
    // What glows and what joins another, by name: the test does not ask the engine for that. Whoever adds an effect of one of
    // these two adds it here.
    const std::set<std::string> glowing{"glow", "cero", "chakra_surge", "twinkle", "sense", "tide", "omen", "beam"};
    for (int i = 0; i < Effects::Count; ++i) {
        const std::string name = effects[i].name();
        need(effects[i].glows() == (glowing.count(name) != 0), "glows() of " + name + " is not what this test says.");
        assert(i == turn ? std::string(effects[i].joins()) == "ring_push" : effects[i].joins() == nullptr);
    }
    // What an eye can show, and what its character has on its list (eye_lists_test.cpp has more of that).
    const auto fits = [&](int8_t effect, const EyeDesign& eye) {
        return effect != Effects::None && effects.shows(effect, eye);
    };

    Dice dice(7);
    for (const EyeDesign& eye : designs()) {
        // In the last eyes a turn is no way of its own to show the power: it goes with the push of their rings. And
        // what closes the power is no way to show it either: it comes when that is over.
        const bool ringed = fits(rings, eye);
        const auto alone  = [&](int8_t effect) {
            return fits(effect, eye) && !effects[effect].closes() && !(ringed && effect == turn);
        };
        const Shares given = Effects::listed(eye, On::Tap);
        int shares = 0, least = MostShare;
        std::array<int, Effects::Count> first{}, closed{};
        int followed = 0, plain = 0, uses = 0, can = 0;
        for (int8_t i = 0; i < Effects::Count; ++i)
            if (alone(i)) ++can, shares += given.share[i], least = std::min(least, int(given.share[i]));
        // A list that leaves an eye less than two is told by eye_pack_test.cpp. With one it shows that one every time, and
        // with none there is nothing to count.
        if (can < 2) std::printf("%s has only %d of these effects to begin with\n", eye.name, can);
        if (can == 0) continue;
        int8_t last = Effects::None;
        // So often that the rarest of a long list comes often enough to be counted.
        for (const int most = std::max(400, 80 * can); uses < most; ++uses) {
            const Effects::Program program = effects.pick(eye, On::Tap, last, dice);
            // Every eye shows its power with something, and only with what it can show.
            assert(program.count >= 1 && program.count <= int(program.parts.size()) && !program.parts[0].together);
            // One thing or two, the second after the first and not the same. Only the turn of the last eyes comes
            // together with something: with the push of their rings, right behind it. What closes the power is the
            // last of all, by itself, and there is one such thing at most. It never follows what glows.
            int ways = 0;
            bool glows = false;
            for (int i = 0; i < program.count; ++i) {
                const Effects::Part part = program.parts[i];
                assert(fits(part.effect, eye));
                glows = glows || glowing.count(effects[part.effect].name());
                if (effects[part.effect].closes()) {
                    assert(i > 0 && i == program.count - 1 && !part.together && !glows);
                    ++closed[part.effect];
                    continue;
                }
                if (part.together) {
                    assert(ringed && part.effect == turn && program.parts[i - 1].effect == rings);
                    continue;
                }
                assert(alone(part.effect) && (i == 0 || part.effect != program.parts[0].effect));
                if (part.effect == rings && fits(turn, eye)) {
                    assert(i + 1 < program.count && program.parts[i + 1].effect == turn && program.parts[i + 1].together);
                }
                ++ways;
            }
            assert(ways >= 1 && ways <= 2);
            // Not the same as the last time, if there is another: but for one with a greater share than others.
            assert(can == 1 || program.parts[0].effect != last || given.share[last] > least);
            followed += ways == 2;
            plain += !glows;
            last = program.parts[0].effect;
            ++first[last];
        }
        if (can == 1) assert(followed == 0);
        else if (const int of = int(characters::of(eye).follow_of); of == 0)
            assert(followed == 0);
        else
            assert(followed > uses / (2 * of) && followed < 2 * uses / of);
        // Each thing that closes the power does so as often as it says, of the times that are left to it by those
        // before it; and never in an eye that cannot show it. It is only counted where it should come often enough.
        constexpr float Enough = 15.0f;
        float left = 1.0f;
        for (int8_t i = 0; i < Effects::Count; ++i) {
            const int of = effects.closes(i, given);
            if (of == 0 || !fits(i, eye)) {
                assert(closed[i] == 0);
                continue;
            }
            const float share = left / of * plain;
            if (share >= Enough)
                need(closed[i] > 0.5f * share && closed[i] < 2.0f * share,
                     std::string(eye.name) + " closes its power with " + effects[i].name() + " " +
                         std::to_string(closed[i]) + " times in " + std::to_string(uses) + " uses, and should about " +
                         std::to_string(int(share)) + " times: it is to come one time in " + std::to_string(of) +
                         ", and it is left out after what glows.");
            left -= left / of;
        }
        // All that it shows come up, about as often as their shares say: without a list, each as often as the others.
        for (int8_t i = 0; i < Effects::Count; ++i)
            assert(alone(i) ? first[i] > uses * given.share[i] / (2 * shares) : first[i] == 0);
        // Asked for, an effect is shown alone: but not one that the eye cannot show.
        for (int8_t wish = 0; wish < Effects::Count; ++wish) {
            const Effects::Program program = effects.pick(eye, On::Tap, last, dice, wish);
            assert(program.count >= 1);
            if (effects.fits(wish, eye))
                assert(program.count == 1 && program.parts[0].effect == wish);
            else assert(program.parts[0].effect != wish);
        }
    }
    std::printf("%d effects, %zu eyes\n", Effects::Count, designs().size());
    std::puts("ok");
}
