/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The table of a character that says what it does at each event (engine/kinds/events.h): what a file leaves out comes
// from the character of its pack, then from nobody, and a row that no eye can act out is refused.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "apps/app_eyes/engine/kinds/habits.h"
#include <cassert>
#include <cstdio>

using namespace eyes;

namespace {

// clang-format off
constexpr Event OfPack[] = {
    {On::Rest,            Does::Gesture, {{"Nod"}}},
    {On::Tap,             Does::Power,   {{"Flash", 3}, {"Beat"}}},
    {On::ShakeLight,      Does::Fight},
    {On::AfterShakeHard,  Does::Power,   {{"Flash"}}},
};
constexpr Event OfOne[] = {
    {On::Tap,             Does::Look},
    {On::ShakeHard,       Does::Shut},
    {On::AfterShakeHard,  Does::AsLight},
};
// clang-format on
constexpr Answered Pack = Nobody.with(OfPack), One = Pack.with(OfOne);

template <std::size_t N>
constexpr bool sound(const Event (&rows)[N])
{
    return sound_events(rows);
}
template <std::size_t N>
constexpr bool can(const Event (&rows)[N])
{
    return one_list_each(Pack.with(rows));
}

}  // namespace

int main()
{
    // Every event stands in its own place, and nobody answers with something that the event may have.
    for (int i = 0; i < EventCount; ++i) {
        assert(Nobody.to[std::size_t(i)].on == On(i) && One.to[std::size_t(i)].on == On(i));
        assert(possible(On(i), Nobody.to[std::size_t(i)].does));
    }
    assert(sound_events(Nobody.to) && one_list_each(Nobody));
    assert(Nobody.effects().size() == 1 && Nobody.effects()[0].effect == NoEffect && Nobody.gestures().size() == 1);

    // A row of its own, one of its pack, and one of nobody.
    assert(One[On::ShakeHard].does == Does::Shut && One[On::ShakeLight].does == Does::Fight);
    assert(One[On::AfterShakeLight].does == Does::Blink && One[On::Finger].does == Does::Look);
    // With an answer its list is gone too.
    assert(Pack.effects().size() == 2 && Pack.effects()[0].share == 3 && Pack.effects()[1].effect == "Beat");
    assert(One.effects().size() == 1 && One.effects()[0].effect == NoEffect);
    assert(One.gestures()[0].effect == "Nod");

    // What the life reads of it.
    const Habits habits = answering(Habits{}, One), of_pack = answering(Habits{}, Pack);
    assert(habits[On::ShakeLight] == Does::Fight && habits[On::ShakeHard] == Does::Shut);
    assert(habits[On::AfterShakeLight] == Does::Blink && habits[On::AfterShakeHard] == Does::AsLight);
    assert(of_pack[On::AfterShakeHard] == Does::Power && of_pack[On::ShakeHard] == Does::AsLight);

    // What the file of a pack has: every event, and each list that stands for another one is said.
    const auto rows = Pack.rows();
    for (int i = 0; i < EventCount; ++i)
        assert(rows[std::size_t(i)].on == On(i) && rows[std::size_t(i)].does == Pack[On(i)].does);
    static constexpr Answered Short =
        Pack.with(std::array{Event{On::ShakeLight, Does::Gesture}, Event{On::AfterFinger, Does::Power}});
    const auto full = Short.rows();
    assert(full[std::size_t(On::ShakeLight)].effects[0].effect == "Nod");
    assert(full[std::size_t(On::AfterFinger)].effects.size() == 2 && full[std::size_t(On::Finger)].effects.empty());
    assert(full[std::size_t(On::AfterShakeHard)].effects.size() == 1);

    // Refused: an event twice, an answer that its event cannot have, and effects beside an answer that shows none.
    assert(sound(OfPack) && sound(OfOne));
    assert(!sound({{On::Tap, Does::Look}, {On::Rest, Does::Nothing}, {On::Tap, Does::Power, {{"Beat"}}}}));
    assert(!sound({{On::Tap, Does::Sleep}}) && !sound({{On::ShakeLight, Does::KnockedOut}}));
    assert(!sound({{On::ShakeLight, Does::AsLight}}) && !sound({{On::AfterFinger, Does::Gesture}}));
    assert(!sound({{On::ShakeLight, Does::Fight, {{"Beat"}}}}));

    // Not possible yet: another list of gestures for each event, and another power than the first one of the tap.
    assert(can({{On::ShakeLight, Does::Gesture}}) && can({{On::ShakeLight, Does::Gesture, {{"Nod"}}}}));
    assert(!can({{On::ShakeLight, Does::Gesture, {{"Wink"}}}}));
    assert(!can({{On::ShakeLight, Does::Gesture, {{"Nod", 2}}}}));
    assert(!can({{On::AfterShakeLight, Does::Power, {{"Beat"}}}}) && !can({{On::AfterShakeLight, Does::Power}}));
    assert(can({{On::AfterFinger, Does::Power}}) && !can({{On::AfterFinger, Does::Power, {{"Flash"}}}}));
    // Without a first effect there is none to name: such an eye blinks.
    assert(!can({{On::Tap, Does::Look}}));
    assert(can({{On::Tap, Does::Look}, {On::AfterShakeHard, Does::Power}}));

    std::puts("What follows what: rows of its own, of the pack and of nobody, and none that no eye can act out");
}
