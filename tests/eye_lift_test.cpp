/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What takes up a lid that hangs, and how far: LiftAtTap, LiftAtPower and LiftInFight of a character. In a build with
// several characters, where a life takes its numbers from a value: so the test changes them one by one.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace eyes;

namespace {

constexpr float Hangs = 0.45f;
constexpr float Near  = 0.02f;  // A lid may swing over by a hair's breadth.

// Nobody: the quiet values of the engine, with a lid that hangs, a power that asks nothing of the lids, and a fight.
Habits somebody(float tap, float power, float fight)
{
    Habits habits{};
    habits.droop = Hangs, habits.lift_at_tap = tap, habits.lift_at_power = power, habits.lift_in_fight = fight;
    habits.open_of = 0, habits.still_of = 100, habits.still_most = 0.0f;
    habits.cast_hold_from = habits.cast_hold_to = 1.0f;
    habits.blink_after_power = 0, habits.blink_ends = 0, habits.alert_time = 3.0f, habits.follow_of = 0;
    habits.glance_of = habits.away_of = habits.stare_of = habits.ember_of = habits.gesture_of = 0;
    habits[On::ShakeLight] = Does::Fight, habits[On::ShakeHard] = Does::AsLight;
    habits[On::AfterShakeLight] = Does::Glare, habits[On::AfterShakeHard] = Does::AsLight;
    habits.fight_lids = habits.fight_ball = 0.0f;
    return habits;
}

// The highest and the lowest place of the upper lid in a part of the life. 0 is wide open, and 1 is shut.
struct Reach {
    float high = 1.0f, low = 0.0f, last = 0.0f;
    void add(float upper)
    {
        high = std::min(high, upper), low = std::max(low, upper), last = upper;
    }
};

struct Watched {
    const Habits& habits;
    const Style& style;
    Life life;
    float rests, hangs;
    Watched(const Habits& habits, uint32_t seed)
        : habits(habits), style(styles::of(designs().front())), life(seed * 2654435761u)
    {
        life.be(designs().front());
        life.behave_as(habits);
        rests = style.upper_rest, hangs = rests + Hangs * (1.0f - rests);
        to_rest();
    }
    float step(float shaken = 0.0f)
    {
        life.update(Refresh, true, shaken);
        return life.pose().upper;
    }
    // Until the lid has hung still for a third of a second.
    void to_rest()
    {
        int still = 0;
        for (int i = 0; still < 20; ++i) {
            const float upper = step();
            still             = life.awake() && !life.casting() && std::fabs(upper - hangs) < 0.001f ? still + 1 : 0;
            need(i < 6000, "the lid comes to hang");
        }
    }
    // A use of its power: until an effect shows it, halfway through that, when the lid has come to where it goes, and
    // after it.
    struct Use {
        Reach before, after;
        float shows = 0.0f;
    };
    Use use(float after)
    {
        Use use;
        while (!life.effects().busy()) use.before.add(step()), need(life.casting(), "an effect shows the power");
        std::vector<float> shows;
        while (life.casting()) shows.push_back(step());
        use.shows = shows[shows.size() / 2];
        for (float time = 0.0f; time < after; time += Refresh) use.after.add(step());
        return use;
    }
    Use tap(float after = 1.0f)
    {
        while (!life.cast()) step();
        step();
        return use(after);
    }
    // Where the lid stands with so much of what it hangs gone.
    float with(float part, float up) const
    {
        return hangs + (up - hangs) * part;
    }
};

void about(float is, float should, const std::string& what)
{
    need(std::fabs(is - should) < Near, what + ": " + std::to_string(is) + " and not " + std::to_string(should));
}

void a_tap_and_the_power()
{
    for (const float tap : {0.0f, 0.5f, 1.0f})
        for (const float power : {0.0f, 0.5f, 1.0f})
            for (uint32_t seed = 1; seed <= 3; ++seed) {
                const std::string who = "tap " + std::to_string(tap) + ", power " + std::to_string(power) + ", ";
                const Habits habits   = somebody(tap, power, 1.0f);
                Watched eye(habits, seed);
                const auto use = eye.tap();
                about(use.before.high, eye.with(tap, eye.rests), who + "so far up at the tap");
                about(use.shows, eye.with(power, eye.rests), who + "so far up with the power");
                // After it the lid is where one who is awake has it, or hangs as before.
                about(use.after.last, eye.with(power, eye.style.upper_alert), who + "so far up after it");
                eye.to_rest();  // And it always comes back.
            }
}

// The power that comes by itself was not asked for by a tap.
void by_itself()
{
    for (const float power : {0.0f, 1.0f}) {
        Habits habits   = somebody(1.0f - power, power, 1.0f);
        habits.stare_of = 90, habits.stare_every = habits.cast_every = 0.0f, habits.cast_of = 1;
        Watched eye(habits, 5);
        for (int i = 0; !eye.life.casting(); ++i) eye.step(), need(i < 6000, "the power comes by itself");
        about(eye.use(0.0f).before.high, eye.with(power, eye.rests), "a power by itself is no tap");
    }
}

// An eye that is awake has its lid up, and a tap that takes up nothing does not let it sink.
void up_stays_up()
{
    Habits habits     = somebody(0.0f, 0.0f, 1.0f);
    habits.alert_time = 30.0f;
    Watched eye(habits, 3);
    for (int i = 0; i < 120; ++i) eye.step(1.0f);
    while (eye.life.fighting()) eye.step();
    for (int i = 0; i < 700; ++i) eye.step();  // The glare is over.
    const auto use = eye.tap();
    need(use.before.last < eye.rests + Near && use.shows < eye.rests + Near,
         "a lid that is up stays up at a tap: " + std::to_string(use.before.last));
}

void a_fight()
{
    for (const float fight : {0.0f, 0.5f, 1.0f})
        for (const float blows : {0.0f, 0.3f}) {
            Habits habits     = somebody(1.0f, 1.0f, fight);
            habits.fight_lids = blows, habits.glare_from = habits.glare_to = 2.0f;
            Watched eye(habits, 7);
            const std::string who = "fight " + std::to_string(fight) + ", blows " + std::to_string(blows) + ", ";
            Reach fights, glares;
            for (int i = 0; i < 180; ++i) fights.add(eye.step(1.0f));
            need(eye.life.fighting(), who + "it fights");
            for (int i = 0; eye.life.pose().glare < 0.98f; ++i) eye.step(), need(i < 600, who + "it glares");
            for (int i = 0; i < 30; ++i) glares.add(eye.step());
            // A blow that moves the lids throws them wide open after it, as far as they are taken up.
            if (blows == 0.0f)
                about(fights.high, eye.with(fight, eye.style.upper_alert), who + "so far up in the fight");
            else
                need(fight == 0.0f ? fights.high > eye.hangs - Near : fights.high < eye.with(fight, eye.rests),
                     who + "so far up after a blow: " + std::to_string(fights.high));
            about(glares.last, eye.with(fight, eye.rests), who + "so far up in the glare");
        }
}

}  // namespace

int main()
{
    a_tap_and_the_power();
    by_itself();
    up_stays_up();
    a_fight();
    std::puts("ok");
}
