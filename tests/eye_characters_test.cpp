/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The characters of single eyes (characters/characters.h). Built for the watch as it comes, which has one character; for
// a pack whose eyes have a second character with the numbers of the first; for one whose eyes have three characters
// (tests/packs, tools/eyes_preview/CMakeLists.txt), and once more with effects that draw the ball back; and for every
// pack. What must hold:
//
//   - The table of the fields of a character holds against the value: every byte of it is one field, and no other.
//   - Every character of the build is complete, in its ranges, and has numbers that go together. A file that says seven
//     things changes seven.
//   - A key takes one eye to the next in every moment of a blink, a fight, a glare and the power: what the last eye did
//     only fades, and the next one begins with its own numbers.
//   - An effect takes the stare, and the pace back from it, from the character of the eye that shows it.
//
// That an eye of such a pack lives as in a pack whose only character is its own is told by the films of
// eye_styles_test: the tests eye_characters_same and eye_characters_alike_*.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "effects/by_hand.h"
#include "../main/apps/app_eyes/engine/kinds/habit_limits.h"
#include "eye_habit_ranges.h"
#include "eye_pictures.h"
#include <cmath>
#include <cstring>
#include <set>
#include <type_traits>
#include <vector>

// Where the engine has its own numbers and its own list of effects.
namespace eyes::characters {
inline const Written& nobodys()
{
    static const Written own = EYES_HABIT_PLACES;
    return own;
}
}  // namespace eyes::characters

using namespace eyes;

namespace {

const Habits& habits_of(int eye)
{
    return characters::of(designs()[eye]);
}

// Somebody who has a character, with nothing of their own.
struct Whoever {
    EYES_HAS_A_CHARACTER
};

void table_holds()
{
    std::array<int, sizeof(Habits)> fields{};
    std::set<std::string_view> names;
    int last = 0;
    for (const HabitField& field : HabitFields) {
        need(field.number > last, "the numbers of the fields of a character go up, and none is used twice");
        last = field.number;
        need(names.insert(field.name).second, std::string("one field of a character is called ") + field.name);
        need(field.place + field.size() <= int(sizeof(Habits)), std::string(field.name) + " lies in the value");
        need(field.least < field.greatest && field.text[0] != 0, std::string(field.name) + " has a range and a line of text");
        for (int byte = 0; byte < field.size(); ++byte) ++fields[field.place + byte];
    }
    // Behind the flag at its end each Power has three bytes that are nothing.
    for (std::size_t byte = 0; byte < fields.size(); ++byte) {
        const bool nothing = byte < sizeof(Habits::powers) && byte % sizeof(Power) > offsetof(Power, tires);
        need(fields[byte] == !nothing, "every byte of a character is one field of its table, and no other: byte " +
                                           std::to_string(byte) + " is " + std::to_string(fields[byte]));
    }
    // The stare leaves an effect room to draw the pattern together: TightBounds in engine/model/pose.h is twice as far.
    for (const HabitField& field : HabitFields)
        if (std::string_view(field.name) == "stare_tight")
            need(field.greatest == 0.1f, "a stare draws the pattern together by a tenth at most");
    need(outside(Habits{}).empty(), "the engine's own character is in the ranges of its table: " + outside(Habits{}));
    // A build with one character has its numbers as constants: nobody holds anything for them.
    if (characters::Beside == 0) need(std::is_empty_v<Whoever>, "with one character in the build nobody holds anything for it");
}

// The fields in which two characters differ, by their names.
std::set<std::string_view> between(const Habits& one, const Habits& other)
{
    std::set<std::string_view> names;
    for (const HabitField& field : HabitFields)
        if (number_in(one, field) != number_in(other, field)) names.insert(field.name);
    return names;
}

// Whether something of a character is read where the engine has its own.
bool of_nobody(const void* place)
{
    const characters::Written& own = characters::nobodys();
    return std::find(own.begin(), own.end(), place) != own.end();
}

void characters_are_complete()
{
    need(int(characters::All.size()) == 1 + characters::Beside,
         "the build has the character of the pack and those that the pack names beside it");
    for (const Habits& habits : characters::All) {
        need(outside(habits).empty(), "every character of the build is in its ranges: " + outside(habits));
        const char* const why = broken(habits);
        need(!why, std::string("the numbers of every character of the build go together: ") + (why ? why : ""));
    }
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        need(&habits_of(eye) == &characters::All[characters::Worn_by.of[eye]], "an eye has the character that the pack gives it");
        // However far its look goes, and jumps from there, the iris stays on the screen: a style and a character of two
        // files must keep that together.
        const Style& style = styles::of(designs()[eye]);
        need(style.iris_size * (1.0f + style.look_wide + habits_of(eye).tiny_jump) < 1.0f,
             std::string("the iris of ") + design_file(eye) + " stays on the screen: IrisSize x (1 + LookWide + TinyJump) is less than 1");
        Life life;
        life.be(designs()[eye]);
        need(&life.habits() == &habits_of(eye), "the life has the character of its eye");
    }
    const EyeDesign stranger = designs().front();
    need(&characters::of(stranger) == &characters::All[0], "an eye that is not one of the pack has the character of the pack");
    // What nobody has said is nobody's: no trait, no mood, and no effect.
    constexpr Habits Nobody;
    static_assert(Nobody.away_of == 0 && Nobody.stare_of == 0 && Nobody.ember_of == 0 && Nobody.glare_glow == 0.0f &&
                  Nobody.glare_light == 0.0f && Nobody.on_shake == Shake::Disturbed &&
                  Nobody.after_shake == After::Blink);
    static_assert(Nobody.stare_near == 0.0f && Nobody.stare_tight == 0.0f && Nobody.open_of == 0 &&
                  Nobody.still_of == 100);
    for (const Power& power : Nobody.powers)
        need(power.open == 0.0f && power.strain == 0.0f && !power.tires && power.pace == Nobody.powers[0].pace,
             "the power costs nobody more than another");
    need(eyes::Nobody.effects().size() == 1 && eyes::Nobody.effects()[0].effect == NoEffect, "nobody has an effect");
    if (std::string_view(EYES_TEXT(EYES_CHARACTER)) == "plain") {
        need(between(characters::All[0], Habits{}).empty(), "characters/plain.h is nobody's");
        need(characters::Share[0].share == Shares{}.share, "and has no effect");
    }
    // The file of the watch as it comes says all of its numbers itself, and how it answers every event: it takes
    // nothing from nobody. The numbers that its table gives stand in no file.
    if (std::string_view(EYES_TEXT(EYES_CHARACTER)) == "uchiha") {
        namespace engine                       = characters;
        const std::array<const void*, 7> given = {&engine::OnShake,        &engine::OnShakeHard, &engine::AfterShake,
                                                  &engine::AfterShakeHard, &engine::OnFinger,    &engine::FingerBlinks,
                                                  &engine::FingerCasts};
        for (const void* place : characters::pack::Places)
            need(!of_nobody(place) || std::find(given.begin(), given.end(), place) != given.end(),
                 "characters/uchiha.h says every number of a character");
        need(std::size(characters::pack::Events) == std::size_t(EventCount), "and answers every event");
    }
#ifdef EYES_BARE_OF_THE_TEST
    // The pack tests/packs/bare names its eyes and nothing else.
    need(std::string_view(EYES_TEXT(EYES_CHARACTER)) == "plain" && std::string_view(EYES_TEXT(EYES_STYLE)) == "plain",
         "a pack that names no character and no style has those of nobody");
    need(Effects::Count == 0, "a pack that names no effect has none");
    // Shaken, it is disturbed, and that is all: no lids that narrow at you, and no light.
    Life life(5);
    life.be(designs().front());
    for (float time = 0.0f; time < 12.0f; time += Refresh) {
        life.update(Refresh, true, time > 5.0f && time < 7.0f ? 0.9f : 0.0f);
        const Pose pose = life.pose();
        need(pose.glare == 0.0f && pose.bright == 0.0f && pose.glow == 0.0f, "nobody glares or glows, also not shaken");
    }
    const Style own;
    const auto bytes = [](const Style& style) { return reinterpret_cast<const char*>(&style); };
    for (const StyleField& field : StyleFields)
        need(std::memcmp(bytes(styles::All[0]) + field.place, bytes(own) + field.place, field.size()) == 0,
             std::string("the engine's own style and styles/plain.h have the same ") + field.name);
#endif
#ifdef EYES_CHARACTERS_OF_THE_TEST
    // The three characters of tests/packs/three_characters: the second is a whole one, and the third says seven things.
    need(characters::Beside == 2, "the pack of the test names two characters beside its own");
    const Habits &pack = characters::All[0], &whole = characters::All[1], &some = characters::All[2];
    need(between(pack, Habits{}).size() > 40 && between(whole, pack).size() > 40,
         "the character of the pack of the test is not the engine's own, and the second is another one");
    std::set<std::string_view> said = between(some, pack);
    for (const char* name : {"glance_of", "ember_of", "stare_every", "stare_near", "stare_tight", "settle_pace"})
        need(said.erase(name) == 1, std::string("a character has what its file says: ") + name);
    for (const std::string_view name : said)
        need(name.substr(0, 6) == "power_", "what a file does not say is as in the character of the pack: " + std::string(name));
    need(some.powers[0].strain == 0.80f && some.powers[3].tires && some.stare_tight == 0.090f && some.ember_of == 0,
         "a character has what its file says");
#endif
}

// What an eye does, picture by picture: it opens, blinks and looks about, fights, wins with a glare and a blink, and
// uses its power.
constexpr int KeysFight = 700, KeysWon = 760, KeysTap = 1150, KeysLong = 1500;
void live(Life& life, int picture)
{
    if (picture == KeysTap) life.cast();
    life.update(Refresh, true, picture >= KeysFight && picture < KeysWon ? 1.0f : 0.0f);
}

// The ball and the pattern go to both sides of their rest: a stare brings the ball nearer, and an effect may draw it back.
// Such a number fades if it comes back towards 0 from its own side.
bool fades(float now, float last)
{
    return now >= std::fmin(last, 0.0f) - 1e-6f && now <= std::fmax(last, 0.0f) + 1e-6f;
}

// A key in the middle of everything that an eye does: the next eye comes, which has another character.
void keys()
{
    if (characters::Beside == 0) return;  // Nothing to mix up.
    if (designs().size() == 1) return;    // A key shows the same eye again: a pack of the editor, for one.
    const int count = int(designs().size());
    int runs = 0, lidded = 0, blinks = 0, fights = 0, glares = 0, powers = 0, back = 0;
    for (int from = 0; from < std::min(count, 6); ++from) {
        const int to = (from + 1) % count, third = (from + 2) % count;
        if (&habits_of(from) == &habits_of(to)) continue;
        const Habits& young = habits_of(to);
        Life life(101 + from);
        life.be(designs()[from]);
        for (int at = 0; at < KeysLong; live(life, at++)) {
            // The key comes in every picture of a blink, and in every fifth of the rest.
            const Pose before = life.pose();
            const bool quiet  = life.quiet();
            if (before.press == 0.0f && at % 5 != 0) continue;
            ++runs, lidded += !quiet, blinks += before.press > 0.0f, fights += life.fighting(), glares += before.glare > 0.5f;
            powers += life.casting(), back += before.near < -0.01f;
            need(&life.habits() == &habits_of(from), "before the key it is the eye that is shown");
            Life next = life;
            next.be(designs()[to]);
            need(&next.habits() == &young, "the life has the character of its eye from the picture of the key on");
            // Now and then a second key comes right after it, and the first one that way again.
            if (at % 3 == 0) next.update(Refresh, false), next.be(designs()[third]), next.be(designs()[to]);
            // The old pose fades, and nothing in it grows. What it did is over, whether the watch rests or not. One
            // that never blinks is there again as soon as the watch rests.
            const bool rests = at % 2 == 0 && !characters::never_blinks(young);
            Pose last        = before;
            for (int picture = 0; !next.quiet(); ++picture) {
                next.update(Refresh, rests);
                const Pose pose = next.pose();
                need(pose.upper <= last.upper + 1e-6f && pose.lower <= last.lower + 1e-6f && pose.white <= last.white + 1e-6f &&
                         pose.glare <= last.glare + 1e-6f && fades(pose.near, last.near) && pose.glow <= last.glow + 1e-6f &&
                         pose.press <= last.press + 1e-6f && fades(pose.tight, last.tight) && pose.turn == 0.0f,
                     "after a key what the last eye did only fades");
                need(picture < int(feel::QuickEnd / Refresh) + 2, "after a key it is gone within feel::QuickEnd");
                last = pose;
            }
            need(!next.casting() && &next.habits() == &young, "the next eye begins anew, with its own character");
            // Its first blink is a plain one: it takes just as long as its own numbers say.
            if ((at % 25 != 0 && before.press == 0.0f) || characters::never_blinks(young)) continue;
            next.update(Refresh, false);
            while (next.pose().press == 0.0f) next.update(Refresh, true);
            int pictures = 0;
            while (next.pose().press > 0.0f) next.update(Refresh, true), ++pictures;
            const float blink = young.lid_shut + young.lid_held + young.lid_open;
            need(std::fabs(float(pictures) * Refresh - blink) <= 1.5f * Refresh,
                 "after a key the next eye blinks with its own numbers: " + std::to_string(pictures) + " pictures for " +
                     std::to_string(blink) + " s");
            need(&next.habits() == &young, "and goes on with them");
        }
    }
    const int least = characters::Answers ? 10 : 20;  // Not every eye fights.
    // In a pack in which no eye fights, or none glares, no key can come then.
    const bool fighter = std::any_of(characters::All.begin(), characters::All.end(), [](const Habits& one) {
        return one.on_shake == Shake::Fight || one.on_shake_hard == Shake::Fight;
    });
    // This test shakes hard. Where that makes nobody fight, but light shaking does, a fight is only on the way there.
    const bool hard = std::any_of(characters::All.begin(), characters::All.end(), [](const Habits& one) {
        return (one.on_shake_hard == Shake::AsWeak ? one.on_shake : one.on_shake_hard) == Shake::Fight;
    });
    // What comes after hard shaking counts here too: an eye may glare only after a weak one.
    const bool glarer = std::any_of(characters::All.begin(), characters::All.end(), [](const Habits& one) {
        return (one.after_shake_hard == After::AsWeak ? one.after_shake : one.after_shake_hard) == After::Glare;
    });
    need(blinks >= 40 && (fights >= (hard ? least : 1) || !fighter) && (glares >= 20 || !glarer) && powers >= 20 && lidded > runs / 2,
         "the keys of this test come in a blink, a fight, a glare and the power: " + std::to_string(blinks) + " " +
             std::to_string(fights) + " " + std::to_string(glares) + " " + std::to_string(powers) + " of " +
             std::to_string(runs));
#ifdef EYES_BALL_DRAWN_BACK
    need(back >= 20, "the keys of this pack come while an effect draws the ball back, too: " + std::to_string(back));
#endif
    std::printf("eye_characters_test: %d keys, %d of them with lids, %d in a blink, %d in a fight, %d in a glare, %d in the power, "
                "%d with the ball drawn back\n",
                runs, lidded, blinks, fights, glares, powers, back);
}

// An effect of the power goes on from where the stare of its eye has brought the ball: so it ends where its description
// says, whatever that eye's character is, and goes back at the pace of that character.
void effects_take_the_stare()
{
    constexpr float Pace = 5.0f;
    const auto use = [](Effect& effect, const EyeDesign& eye, uint32_t seed) {
        Dice dice(seed);
        effect.plan({eye, Pace}, dice);
        effect.begin();
        std::vector<Pose> poses;
        for (effect.update(Refresh); !effect.over(); effect.update(Refresh)) effect.show(poses.emplace_back());
        return poses;
    };
    const float gathers = effects::ring_push.tracks[0].keys[0].to.times, pushes = effects::ring_push.tracks[1].keys[0].to.times;
    const float least = effects::ring_push.tracks[1].keys[0].to.of.from;
    const float small = effects::clench.tracks[0].outs[0].times, tight = effects::clench.tracks[0].outs[1].times;
    std::set<const Habits*> seen;
    std::vector<Pose> first;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        const Habits& habits = habits_of(eye);
        if (!seen.insert(&habits).second) continue;
        const EyeDesign& design = designs()[eye];
        const std::string name  = design_file(eye);
        for (uint32_t seed = 1; seed <= 8; ++seed) {
            RingPush push;
            by_hand::RingPush written;
            const std::vector<Pose> poses = use(push, design, seed * 2654435761u);
            need(poses == use(written, design, seed * 2654435761u),
                 "the player takes the numbers of the character of " + name + ", as the class written by hand does");
            float together = 0.0f, near = 0.0f;
            for (const Pose& pose : poses) together = std::fmax(together, pose.tight), near = std::fmax(near, pose.near);
            together += habits.stare_tight, near += habits.stare_near;
            need(together > 0.85f * gathers && together <= gathers, "with the stare of " + name + " the rings gather where they are said to");
            need(near > 0.9f * least * pushes && near <= pushes, "with the stare of " + name + " the rings are pushed out as far as is said");
        }
        // The same dice give the clench the same way for every eye: only how far each goes is its own.
        Clench clench;
        const std::vector<Pose> poses = use(clench, design, 77);
        if (first.empty()) first = poses;
        const Habits& one = habits_of(0);
        need(poses.size() == first.size(), "the clench takes as long in " + name);
        float most = 0.0f;
        for (std::size_t i = 0; i < poses.size(); ++i) {
            const float part = poses[i].near / (small - habits.stare_near);
            most             = std::fmax(most, part);
            need(std::fabs(part - first[i].near / (small - one.stare_near)) < 1e-4f &&
                     std::fabs(poses[i].tight - part * (tight - habits.stare_tight)) < 1e-4f,
                 "with the stare of " + name + " the iris is clenched as small and as tight as is said");
        }
        const float dice = effects::clench.tracks[0].keys[0].to.of.from;
        need(most > 0.9f * dice && most <= 1.0f, "and as far as the dice say");
    }
    // Every eye of a pack may have a character of its own, and then none has that of the pack.
    const bool nobody = !seen.count(&characters::All[0]);
    need(int(seen.size()) == 1 + characters::Beside - nobody && (!nobody || characters::Beside > 0),
         "every character of a single eye has an eye that this test can look at");
}

}  // namespace

int main()
{
    table_holds();
    characters_are_complete();
    keys();
    effects_take_the_stare();
    std::puts("ok");
}
