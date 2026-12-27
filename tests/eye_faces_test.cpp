/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// An effect that moves the faces of the lids, in the life of an eye and on the screen. The effect is that of
// eye_faces.h, and the characters are those of the pack tests/packs/faces: how far a face goes is the character's.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include <algorithm>
#include <cmath>

using namespace eyes;

namespace {

static_assert(Effects::Leans && Moods::Leans && !Glow::Leans);
// Whatever an effect asks for, a face goes from none to all of it.
static_assert(held(Lean{.smile = -0.5f}).smile == 0.0f && held(Lean{.smile = 1.5f}).smile == 1.0f);
static_assert(held(Lean{.slant = -1.5f}).slant == -1.0f && held(Lean{.slant = 1.5f}).slant == 1.0f);
// Whoever says nothing has no face.
static_assert(Habits{}.smile_most == 0.0f && Habits{}.laugh_most == 0.0f && Habits{}.worry_most == 0.0f &&
              Habits{}.anger_most == 0.0f);

int8_t moods()
{
    return Effects().named("moods");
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

bool about(float one, float other)
{
    return std::fabs(one - other) < 0.02f;
}

// An eye goes as far with each face as its character says, evenly, and is as before when the effect is over.
void a_character_says_how_far()
{
    int faces = 0, none = 0, laughing = 0, silent = 0;
    for (const EyeDesign& eye : designs()) {
        for (uint32_t seed = 1; seed <= 3; ++seed) {
            Life life             = awake(eye, seed * 2654435761u);
            const Habits& habits  = life.habits();
            const std::string who = std::string(eye.name) + ", seed " + std::to_string(seed) + ": ";
            need(life.pose().smile == 0.0f && life.pose().slant == 0.0f,
                 who + "an eye that shows no effect has no face");
            float smile = 0.0f, worry = 0.0f, anger = 0.0f, laugh = 0.0f, step = 0.0f;
            bool shuts  = false;
            Pose before = life.pose();
            need(life.cast(moods()), who + "it may use its power");
            for (float time = 0.0f; time < 20.0f; time += Refresh) {
                life.update(Refresh, true);
                const Pose pose = life.pose();
                need(pose.smile >= 0.0f, who + "a smile is never less than none");
                need(pose == held(pose), who + "and no face goes further than it can be drawn");
                if (pose.upper <= eyes::styles::of(eye).upper_rest) smile = std::max(smile, pose.smile);
                worry = std::max(worry, -pose.slant), anger = std::max(anger, pose.slant);
                step = std::max({step, std::fabs(pose.smile - before.smile), std::fabs(pose.slant - before.slant)});
                if (pose.upper > 0.97f) laugh = std::max(laugh, pose.smile), shuts = true;
                before = pose;
                if (time > 0.1f && !life.casting()) break;
            }
            need(!life.casting(), who + "the power ends");
            need(about(smile, habits.smile_most),
                 who + "it smiles as far as its character says: " + std::to_string(smile));
            need(shuts && about(laugh, habits.laugh_most),
                 who + "with shut lids it laughs as far as it says, or not at all: " + std::to_string(laugh));
            need(about(worry, habits.worry_most), who + "it worries as far as it says: " + std::to_string(worry));
            need(about(anger, habits.anger_most), who + "and is as angry: " + std::to_string(anger));
            need(step < 0.2f, who + "no face comes or goes with a jump: " + std::to_string(step));
            need(before.smile == 0.0f && before.slant == 0.0f, who + "nothing of a face is left");
            (habits.smile_most > 0.0f ? faces : none) += 1;
            laughing += habits.laugh_most > habits.smile_most, silent += habits.laugh_most < habits.smile_most;
        }
    }
    need(faces >= 6 && none > faces, "eyes with faces and eyes without were in the test");
    need(laughing > 0 && silent > 0, "one that laughs more than it smiles, and one that never laughs");
}

// A finger or a key ends a face at once: from where it is, evenly, and nothing of it comes back.
void a_finger_ends_it()
{
    // When the finger comes: in a smile, in a laugh, worried, and angry.
    constexpr bool (*When[])(const Pose&, const Habits&) = {
        [](const Pose& pose, const Habits& habits) {
            return pose.smile > 0.8f * habits.smile_most && pose.upper < 0.5f;
        },
        [](const Pose& pose, const Habits& habits) {
            return pose.smile >= 0.8f * habits.laugh_most && pose.upper > 0.9f;
        },
        [](const Pose& pose, const Habits& habits) { return pose.slant < -0.8f * habits.worry_most; },
        [](const Pose& pose, const Habits& habits) { return pose.slant > 0.8f * habits.anger_most; },
    };
    for (const EyeDesign& eye : designs()) {
        for (const auto when : When) {
            Life life = awake(eye, 77);
            if (life.habits().smile_most == 0.0f) continue;
            need(life.cast(moods()), "it may use its power");
            for (float time = 0.0f; time < 20.0f && !when(life.pose(), life.habits()); time += Refresh)
                life.update(Refresh, true);
            Pose before = life.pose();
            need(when(before, life.habits()), "it has the face");
            const Pose first = before;
            life.update(Refresh, false);
            need(life.pose().smile >= 0.5f * before.smile &&
                     std::fabs(life.pose().slant) >= 0.5f * std::fabs(before.slant),
                 "a face lets go slowly at first");
            for (float time = 0.0f; time < 2.0f * feel::QuickEnd; time += Refresh) {
                const Pose pose = life.pose();
                need(pose.smile <= before.smile + 1e-5f && std::fabs(pose.slant) <= std::fabs(before.slant) + 1e-5f,
                     "and only ever goes");
                need(before.smile - pose.smile <= 0.6f * first.smile &&
                         std::fabs(before.slant - pose.slant) <= 0.6f * std::fabs(first.slant),
                     "in the three pictures of an ending, as the lids do");
                before = pose;
                life.update(Refresh, false);
            }
            need(life.quiet(), "and soon nothing of it is left");
        }
    }
}

// On the screen: with a face the lids stand elsewhere, and an eye whose character has none looks as without the effect.
void the_lids_show_it()
{
    Picture plain, faced;
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        const EyeDesign& design = designs()[eye];
        if (!design.white) continue;
        Life life = awake(design, 5);
        need(life.cast(moods()), "it may use its power");
        int most = 0;
        PosedEye one(design), other(design);
        for (int picture = 0; picture < 240; ++picture) {
            life.update(Refresh, true);
            if (picture % 12) continue;
            Pose pose = life.pose();
            one.draw(pose, faced);
            pose.smile = pose.slant = 0.0f;
            other.draw(pose, plain);
            int others = 0;
            for (int at = 0; at < ScreenSize * ScreenSize; ++at) others += plain[at] != faced[at];
            most = std::max(most, others);
        }
        const bool faces = life.habits().smile_most > 0.0f;
        need(faces ? most > 2000 : most == 0, std::string(design.name) +
                                                  (faces ? " shows its faces: " : " has no face: ") +
                                                  std::to_string(most) + " other pixels");
    }
}

}  // namespace

int main()
{
    a_character_says_how_far();
    a_finger_ends_it();
    the_lids_show_it();
    std::puts("ok");
}
