/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// How far a description takes a number of the pose (reach() in engine/play/track.h), and how far it may: what is
// counted there decides which eyes show an effect and which effects there can be, so it is held here. And up to those
// limits the drawing draws every eye.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdio>

using namespace eyes;
using play::Channel, play::Mix;

namespace {

constexpr bool is(play::Reach reach, float least, float greatest)
{
    const auto near = [](float one, float other) { return one - other < 1e-5f && other - one < 1e-5f; };
    return near(reach.least, least) && near(reach.greatest, greatest);
}

// The effects that there are, as their descriptions say it: with the stare, where they name it.
static_assert(is(play::reach(effects::afterimage.tracks, Channel::Split), 0.0f, 0.32f * 1.15f));
static_assert(is(play::reach(effects::glow.tracks, Channel::Glow), 0.0f, 1.0f));
static_assert(is(play::reach(effects::heartbeat.tracks, Channel::Near), 0.0f, 0.08f));
static_assert(is(play::reach(effects::heartbeat.tracks, Channel::Tight), -0.17f, 0.0f));
static_assert(is(play::reach(effects::ring_push.tracks, Channel::Near), 0.0f, 0.12f));
static_assert(is(play::reach(effects::ring_push.tracks, Channel::Tight), 0.0f, 0.16f));
static_assert(is(play::reach(effects::ring_wave.tracks, Channel::Tight), -0.17f, 0.16f));
static_assert(is(play::reach(effects::clench.tracks, Channel::Near), -0.25f, 0.75f * 0.25f));
static_assert(is(play::reach(effects::turn.tracks, Channel::Turn), -6.2831853f, 6.2831853f));
static_assert(is(play::reach(effects::turn.tracks, Channel::Near), 0.0f, 0.0f));

// A key that goes where an earlier one went, but further, and to the other side.
constexpr play::Track Little = {
    .keys     = {{.to = {.of = {-0.04f, 0.02f}}}, {.to = {.times = -1.5f, .like = 0}}, {.to = {.times = 0.0f}}},
    .outs     = {{Channel::Turn, Mix::Step, -1.0f}},
    .cut_pace = 1.0f,
    .gone     = 0.001f};
static_assert(is(play::reach({Little}, Channel::Turn), -0.06f, 0.04f));
// Two tracks together, and one that the dice send to either side.
static_assert(is(play::reach({Little, Little}, Channel::Turn), -0.12f, 0.08f));
constexpr play::Track Either = {.keys = {{.to = {.times = 0.05f, .other_way = 2}, .held = 0.1f, .back = 1.0f}},
                                .outs = {{Channel::Near}, {Channel::Near, Mix::Add, 2.0f}},
                                .cut_pace = 1.0f, .gone = 0.001f};
static_assert(is(play::reach({Either}, Channel::Near), -0.15f, 0.15f));
// The larger of the two: what is below rest is not seen, and two tracks do not add up. But they come on top of a track
// that adds.
constexpr play::Track larger(float from, float to, float times = 1.0f)
{
    return {.keys = {{.to = {.of = {from, 0.0f}}}, {.to = {.of = {0.0f, to}}, .held = 0.1f, .back = 1.0f}},
            .outs = {{Channel::Glow, Mix::Most, times}}, .cut_pace = 1.0f, .gone = 0.001f};
}
constexpr play::Track Added = {.keys = {{.to = {.of = {-0.1f, 0.2f}}, .held = 0.1f, .back = 1.0f}},
                               .outs = {{Channel::Glow}}, .cut_pace = 1.0f, .gone = 0.001f};
static_assert(is(play::reach({larger(-0.8f, 1.0f)}, Channel::Glow), 0.0f, 1.0f));
static_assert(is(play::reach({larger(-0.8f, 1.0f, -1.0f)}, Channel::Glow), 0.0f, 0.8f));
static_assert(is(play::reach({larger(-0.8f, 1.0f), larger(0.0f, 0.55f)}, Channel::Glow), 0.0f, 1.0f));
static_assert(is(play::reach({larger(-0.8f, 0.5f), Added}, Channel::Glow), -0.1f, 0.7f));

// What an eye that may not be turned is asked for.
static_assert(play::turned_by(effects::turn.tracks) > 6.28f && play::turned_by(effects::turn.tracks) < 6.29f);
static_assert(play::turned_by({Little}) > 0.0599f && play::turned_by({Little}) < 0.0601f);
static_assert(play::turned_by({Little, Little}) > 0.1199f && play::turned_by({Little, Little}) < 0.1201f);
static_assert(play::Tremble == 0.1f, "The packs that there are count on this number: it never changes");

// An effect that takes one number of the pose so far, for a moment.
constexpr play::Effect to(Channel channel, float far)
{
    return {.name   = "far",
            .tracks = {{.keys     = {{.to = {.times = far}, .pace = 40.0f, .held = 0.1f, .back = 20.0f}},
                        .outs     = {{channel, channel == Channel::Turn ? Mix::Step : Mix::Add}},
                        .cut_pace = 20.0f,
                        .gone     = 0.001f,
                        .after    = {.held = 0.1f, .over = 0.5f, .left = 0.5f}}}};
}
constexpr bool held(Channel channel, float least, float greatest)
{
    return is(play::limits(channel), least, greatest) && play::sound(to(channel, least)) && play::sound(to(channel, greatest)) &&
           !play::sound(to(channel, least - 0.01f)) && !play::sound(to(channel, greatest + 0.01f));
}
static_assert(
    held(Channel::Split, 0.0f, 1.0f) && held(Channel::Glow, 0.0f, 1.0f) && held(Channel::Near, -0.5f, 0.3f) &&
        held(Channel::Tight, -0.2f, 0.2f) && held(Channel::Turn, -12.6f, 12.6f) && held(Channel::Upper, -1.0f, 1.0f) &&
        held(Channel::Lower, -1.0f, 1.0f) && held(Channel::LookX, -1.0f, 1.0f) && held(Channel::LookY, -1.0f, 1.0f) &&
        held(Channel::Smile, 0.0f, 1.0f) && held(Channel::Slant, -1.0f, 1.0f) && held(Channel::Dim, 0.0f, 0.9f) &&
        held(Channel::Dark, 0.0f, 1.0f) && held(Channel::Pupil, -1.0f, 1.0f) && held(Channel::Ink1, 0.0f, 1.0f) &&
        held(Channel::Ink2, 0.0f, 1.0f) && held(Channel::Ink3, 0.0f, 1.0f) && held(Channel::Ink4, 0.0f, 1.0f),
    "How far an effect may go is what the packs that there are count on: a limit may become wider, and never narrower");
// Two tracks that each stay within a limit may go beyond it together.
static_assert(!play::sound(play::Effect{.name = "both", .tracks = {to(Channel::Tight, 0.15f).tracks[0], to(Channel::Tight, 0.15f).tracks[0]}}));

// Every eye at the limits, on top of what the stare has done where that is no part of them, with the look in a corner
// too: nothing lies outside the round screen, and there is an eye to be seen.
void drawn()
{
    Picture picture;
    int count = 0;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        PosedEye posed(designs()[eye]);
        for (const Channel channel :
             {Channel::Split, Channel::Glow, Channel::Near, Channel::Tight, Channel::Dim, Channel::Dark}) {
            for (const float far : {play::limits(channel).least, play::limits(channel).greatest}) {
                for (const float look : {0.0f, feel::LookWide}) {
                    Pose pose{.look = {look, 0.0f}, .upper = feel::UpperRest, .lower = feel::LowerRest, .white = 1.0f};
                    pose.*(channel == Channel::Split  ? &Pose::split
                           : channel == Channel::Glow ? &Pose::glow
                           : channel == Channel::Near ? &Pose::near
                           : channel == Channel::Dim  ? &Pose::dim
                           : channel == Channel::Dark ? &Pose::dark
                                                      : &Pose::tight) = far;
                    posed.draw(pose, picture);
                    int lit = 0;
                    for (int y = 0; y < ScreenSize; ++y)
                        for (int x = 0; x < ScreenSize; ++x) {
                            if (picture[y * ScreenSize + x] == 0) continue;
                            ++lit;
                            assert(std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) <= Radius + 1.0f);
                        }
                    assert(lit > 1000);
                    ++count;
                }
            }
        }
    }
    std::printf("%d pictures at the limits of what an effect may do\n", count);
}

}  // namespace

int main()
{
    drawn();
    std::puts("ok");
}
