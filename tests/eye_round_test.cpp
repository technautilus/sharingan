/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The light of an eye ends at the rim of the round screen, also while an eye with a size of its own comes. In the first
// pictures of its white such an eye is still drawn in the size of its pack, and lids that open wide have a corner beyond
// the rim then (engine/view/lids.cpp). Built for a pack of the tests that has such eyes (tests/packs/smaller).
//
//   - No row of the lids has light beyond the rim, while the white and the size come, wherever the eye looks and
//     however far it is shut.
//   - No pixel of a life is lit out there, from the first picture until the eye is awake.
#include "eye_pictures.h"
#include <cstdio>

using namespace eyes;

namespace {

// Whether the middle of a pixel lies on the round screen.
bool on_the_screen(int x, int y)
{
    const int right = 2 * x + 1 - ScreenSize, down = 2 * y + 1 - ScreenSize;
    return right * right + down * down <= ScreenSize * ScreenSize;
}

std::string at(int eye, int x, int y)
{
    return std::string(design_file(eye)) + " has no light beyond the rim, but at " + std::to_string(x) + ", " +
           std::to_string(y);
}

void the_lids_end_at_the_rim()
{
    int cut = 0;  // Poses with light up to the rim: there must be some, or nothing is tried here.
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        PosedEye posed(eye);
        posed.sized_as_posed = true;
        for (int step = 0; step < 6 * 5 * 9 * 5; ++step) {
            Life::Pose pose;
            pose.white  = 0.05f + 0.19f * (step % 6);
            pose.sized  = 0.25f * (step / 6 % 5);
            pose.look.x = 0.08f * (step / 30 % 9 - 4);
            pose.upper = pose.lower = 0.2f * (step / 270);
            posed.pose(pose);
            bool reaches = false;
            for (int y = 0; y < ScreenSize; ++y) {
                const int from = posed.lids->from(y), to = posed.lids->to(y);
                if (from >= to) continue;
                need(on_the_screen(from, y), at(eye, from, y));
                need(on_the_screen(to - 1, y), at(eye, to - 1, y));
                reaches = reaches || !on_the_screen(from - 1, y) || !on_the_screen(to, y);
            }
            cut += reaches;
        }
    }
    need(cut > 0, "some of these eyes reach the rim");
}

void a_life_ends_at_the_rim()
{
    Picture picture;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        EyeScreen screen(eye);
        // It is shaken awake, and its white comes behind the first blink.
        for (int i = 0; i < 240; ++i) {
            screen.shake(i >= 180 ? 0.8f : 0.0f);
            draw(screen, picture);
            for (int y = 0; y < ScreenSize; ++y)
                for (int x = 0; x < ScreenSize; ++x)
                    if (picture[y * ScreenSize + x] && !on_the_screen(x, y)) need(false, at(eye, x, y));
        }
    }
}

}  // namespace

int main()
{
    the_lids_end_at_the_rim();
    a_life_ends_at_the_rim();
    std::puts("eye_round_test: nothing is lit beyond the rim");
}
