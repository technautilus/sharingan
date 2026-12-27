/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Effects that move the lids and the look (Channel::Upper and those after it in engine/play/track.h), in the life of an
// eye and on the screen. The two of eye_leaning.h are the effects of this build, beside Glow, which does neither.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <cmath>

using namespace eyes;

namespace {

static_assert(Effects::Leans && NodOff::Leans && Measure::Leans && !Glow::Leans);
static_assert(play::MostTracks == 4 && effects::measure.tracks.count == 4);

bool near(float one, float other)
{
    return std::fabs(one - other) < 1e-5f;
}

// A lid by its numbers: where it stands, wide open for this eye, what the effect does, what a blink does.
void a_lid_is_where_it_should_be()
{
    need(near(lid(0.2f, 0.0f, 0.0f, 0.0f), 0.2f), "nothing moves a lid that nobody leans on");
    need(near(lid(0.2f, 0.0f, 0.5f, 0.0f), 0.6f), "half way down is half of the way from where the lid stands to shut");
    need(near(lid(0.2f, 0.0f, 1.0f, 0.0f), 1.0f), "all of the way down is shut");
    need(near(lid(0.2f, 0.1f, -0.5f, 0.0f), 0.15f), "below zero a lid opens by a part of the way to wide open");
    need(near(lid(0.2f, 0.1f, -1.0f, 0.0f), 0.1f), "and all of the way is as wide as this eye opens");
    need(near(lid(0.0f, 0.1f, -1.0f, 0.0f), 0.0f), "a lid that is further open already stays there");
    need(near(lid(0.2f, 0.0f, 0.5f, 0.3f), 0.6f) && near(lid(0.2f, 0.0f, 0.5f, 0.8f), 0.84f),
         "a blink and an effect do not add up: the one that shuts the lid further counts");
    need(near(lid(0.2f, 0.0f, -1.0f, 1.0f), 1.0f), "a blink shuts a lid that is held open");
}

// An eye that is awake, and rests.
Life awake(const EyeDesign& eye, uint32_t seed)
{
    Life life(seed);
    life.be(eye);
    while (!life.awake()) life.update(Refresh, true);
    for (float time = 0.0f; time < 1.0f; time += Refresh) life.update(Refresh, true);
    return life;
}

// One use of the power that shows one effect. In every picture, `look` gets the pose, and the seconds since it was
// asked.
template <typename Look>
void use(Life& life, int8_t effect, Look look)
{
    need(life.cast(effect), "it may use its power");
    for (float time = 0.0f; time < 20.0f; time += Refresh) {
        life.update(Refresh, true);
        look(life.pose(), time);
        if (time > 0.1f && !life.casting()) return;
    }
    need(false, "the power ends");
}

void the_life_follows()
{
    const Effects effects;
    const int8_t nods = effects.named("nod_off"), measures = effects.named("measure");
    for (const EyeDesign& eye : designs()) {
        const Style& style = styles::of(eye);
        for (uint32_t seed = 1; seed <= 6; ++seed) {
            const std::string who = std::string(eye.name) + ", seed " + std::to_string(seed) + ": ";
            Life life             = awake(eye, seed * 2654435761u);
            Pose before           = life.pose();
            float sunk = 0.0f, down = 0.0f, followed = 0.0f;
            const auto smooth = [&](const Pose& pose) {
                need(pose.upper >= 0.0f && pose.upper <= 1.0f && pose.lower >= 0.0f && pose.lower <= 1.0f,
                     who + "a lid is between wide open and shut");
                need(std::fabs(pose.look.x) <= style.look_wide + life.habits().tiny_jump + 1e-4f,
                     who + "the look does not go further aside than this eye looks");
                before = pose;
            };
            use(life, nods, [&](const Pose& pose, float) {
                smooth(pose);
                sunk     = std::max(sunk, pose.upper);
                down     = std::max(down, pose.look.y);
                followed = std::max(followed, pose.follow);
            });
            need(sunk > 0.7f, who + "it nods off: its upper lid sinks, " + std::to_string(sunk));
            need(down > 0.7f * style.look_down, who + "and its look with it, " + std::to_string(down));
            need(followed > 0.6f * down, who + "which the lids follow, " + std::to_string(followed));
            need(near(life.pose().upper, before.upper), who + "and it is over without a jump");

            for (float time = 0.0f; time < 12.0f; time += Refresh) life.update(Refresh, true);
            float aside = 0.0f, up = 0.0f, lower = 0.0f, open = 1.0f;
            use(life, measures, [&](const Pose& pose, float) {
                smooth(pose);
                aside = std::max(aside, std::fabs(pose.look.x)), lower = std::max(lower, pose.lower);
                open = std::min(open, pose.lower);
                up = std::max(up, std::fabs(pose.look.y));
            });
            need(aside > 0.55f * style.look_wide, who + "it looks aside, " + std::to_string(aside));
            need(up > 0.0f, who + "and one value moves the look both ways");
            // For its power a character may open the lid first: it rises from there.
            need(lower > open + 0.3f * (1.0f - open),
                 who + "while its lower lid rises, from " + std::to_string(open) + " to " + std::to_string(lower));
        }
    }
}

// A finger ends all of it at once: from where it is, evenly, and nothing of it comes back.
void a_finger_ends_it()
{
    const int8_t nods = Effects().named("nod_off");
    for (const float after : {0.5f, 1.4f, 2.3f, 2.5f}) {
        Life life = awake(designs().front(), 77);
        need(life.cast(nods), "it may use its power");
        for (float time = 0.0f; time < after; time += Refresh) life.update(Refresh, true);
        const Pose held = life.pose();
        life.update(Refresh, false);
        need(life.pose().upper <= held.upper + 1e-5f && life.pose().upper > 0.5f * held.upper,
             "the lid lets go from where it is");
        for (float time = 0.0f; time < 2.0f * feel::QuickEnd; time += Refresh) life.update(Refresh, false);
        need(life.quiet(), "and soon nothing of the effect is left");
    }
}

// Shaken in the middle of it, the look of the fight and that of the effect come together: never further than the eye
// looks.
void a_fight_cuts_it_short()
{
    const int8_t measures = Effects().named("measure");
    int together          = 0;
    for (uint32_t seed = 1; seed <= 40; ++seed) {
        Life life          = awake(designs().front(), seed * 2654435761u);
        const Style& style = styles::of(designs().front());
        need(life.cast(measures), "it may use its power");
        for (float time = 0.0f; time < 3.0f; time += Refresh) {
            life.update(Refresh, true, time > 1.0f ? 0.9f : 0.0f);
            need(std::fabs(life.pose().look.x) <= style.look_wide + life.habits().tiny_jump + 1e-4f,
                 "in a fight the look does not go further aside than this eye looks");
            together += life.fighting() && life.casting();
        }
        need(life.fighting() && !life.casting(), "it fights, and nothing of the effect is left");
    }
    need(together > 100, "the two were in one picture");
}

// On the screen, as far as a description may take them, all at once: there is always a picture, and it lies on the
// round screen.
void drawn_at_the_limits()
{
    Picture picture;
    int count = 0;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        PosedEye posed(designs()[eye]);
        const Style& style = styles::of(designs()[eye]);
        for (const float upper : {-1.0f, 0.5f})
            for (const float lower : {-1.0f, 0.5f, 1.0f})
                for (const float x : {-1.0f, 1.0f})
                    for (const float y : {-style.look_up, style.look_down}) {
                        const Pose pose{.look   = {x * style.look_wide, y},
                                        .upper  = lid(style.upper_rest, style.upper_wide, upper, 0.0f),
                                        .lower  = lid(style.lower_rest, style.lower_wide, lower, 0.0f),
                                        .follow = y,
                                        .white  = 1.0f};
                        posed.draw(pose, picture);
                        int lit = 0;
                        for (int at = 0; at < ScreenSize * ScreenSize; ++at) {
                            if (picture[at] == 0) continue;
                            ++lit;
                            need(std::hypot(at % ScreenSize + 0.5f - Radius, at / ScreenSize + 0.5f - Radius) <=
                                     Radius + 1.0f,
                                 "nothing lies beside the round screen");
                        }
                        need(lit > 1000,
                             std::string(designs()[eye].name) + " is seen: " + std::to_string(lit) + " pixels");
                        ++count;
                    }
    }
    std::printf("%d pictures with the lids and the look at their limits\n", count);
}

}  // namespace

int main()
{
    a_lid_is_where_it_should_be();
    the_life_follows();
    a_finger_ends_it();
    a_fight_cuts_it_short();
    drawn_at_the_limits();
    std::puts("ok");
}
