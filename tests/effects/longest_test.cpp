/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// How long a description can last (engine/play/longest.h): the player never takes longer, whatever the dice give, and
// every effect that there is lasts no longer than a pack file may say.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "../../main/apps/app_eyes/engine/pack/fields.h"
#include "../../main/apps/app_eyes/engine/play/longest.h"
#include "../../main/apps/app_eyes/engine/play/played.h"
#include "effect_check.h"
#include <string>
#include <tuple>

using namespace eyes;
using play::Channel, play::Mix, play::Per;

namespace {

class Any final : public play::PlayedWith<play::MostTracks> {
public:
    using PlayedWith::PlayedWith;
    bool fits(const EyeDesign&) const override
    {
        return true;
    }
    bool glows() const override
    {
        return false;
    }
    bool turns() const override
    {
        return false;
    }
};

// How long one use of it takes. The player begins one key in a picture: so many pictures it may be behind.
constexpr float Behind = (play::MostPlanned + 2) * Refresh;
float took(eyes::Effect& effect, uint32_t seed, float eye_pace)
{
    Dice dice(seed * 2654435761u);
    effect.plan({designs()[0], eye_pace}, dice);
    effect.begin();
    float seconds = 0.0f;
    for (; !effect.over() && seconds < 100.0f; seconds += Refresh) effect.update(Refresh);
    return seconds;
}

void holds(const std::string& name, eyes::Effect& effect, float longest, int uses, float eye_pace = 1.0f)
{
    for (int seed = 1; seed <= uses; ++seed) {
        const float seconds = took(effect, uint32_t(seed), eye_pace);
        need(seconds <= longest + Behind,
             name + " took " + std::to_string(seconds) + " seconds, and longest() says " + std::to_string(longest));
    }
}

// The effects that are built.
int those_of_the_build()
{
    int count      = 0;
    const auto one = [&]<typename Kind>(const Kind*) {
        if constexpr (requires { Kind::Description; }) {
            const float longest = play::longest(Kind::Description);
            std::printf("%s %.1f\n", Kind::Description.name, longest);
            need(longest <= pack::MostSeconds, std::string(Kind::Description.name) + " lasts " +
                                                   std::to_string(longest) + " seconds: no file may say it");
            Kind effect;
            holds(Kind::Description.name, effect, longest, 60);
            // For an eye that is slower, or faster: what counts in the pace of the eye takes so much longer.
            for (const float pace : {0.4f, 0.8f, 3.0f})
                holds(Kind::Description.name, effect, play::longest(Kind::Description, pace), 20, pace);
            ++count;
        }
    };
    [&]<typename... Kinds>(const std::tuple<Kinds...>*) {
        (one(static_cast<const Kinds*>(nullptr)), ...);
    }(static_cast<const Effects::Roster*>(nullptr));
    return count;
}

// And others, as the dice write them: whatever is sound.
int those_of_the_dice()
{
    Dice dice(20261228);
    const auto between = [&](float from, float to) { return dice.between(from, to); };
    const auto pick    = [&](int below) { return int(dice.next() % uint32_t(below)); };
    int sound = 0, slow = 0;
    for (int i = 0; i < 20000; ++i) {
        play::Effect effect{.name = "thrown"};
        effect.tracks.count = int8_t(1 + pick(3));
        for (int t = 0; t < effect.tracks.count; ++t) {
            play::Track& track = effect.tracks.items[t];
            track.keys.count   = int8_t(1 + pick(3));
            track.outs         = {{Channel::Split, Mix::Add, 1.0f}};
            track.follows      = t > 0 && pick(2) == 0;
            track.beats        = {1, uint8_t(1 + pick(2))};
            track.every.times  = between(0.0f, 2.0f);
            track.every.per    = pick(3) == 0 ? Per::Pace : Per::Second;
            for (int k = 0; k < track.keys.count; ++k) {
                play::Key& key = track.keys.items[k];
                key.at.times   = pick(3) == 0 ? 0.0f : between(0.0f, 3.0f);
                key.at.varies  = {0.5f, between(0.5f, 1.5f)};
                key.to.of      = {0.0f, between(0.0f, 0.3f)};
                key.to.like    = int8_t(k > 0 && pick(3) == 0 ? pick(k) : -1);
                key.pace       = std::exp(between(-1.5f, 4.0f));
                key.held       = pick(2) == 0 ? between(0.0f, 2.0f) : 0.0f;
                key.at.per     = pick(3) == 0 ? Per::Pace : Per::Second;
                key.pace_per   = pick(3) == 0 ? Per::Pace : Per::Second;
                if (pick(4) == 0)
                    key.back = play::Character::SettlePace;
                else
                    key.back = std::exp(between(-1.5f, 4.0f));
            }
            play::Key& last = track.keys.items[track.keys.count - 1];
            if (last.held == 0.0f) last.to = {.times = 0.0f};
            track.cut_pace = 10.0f;
            track.gone     = std::exp(between(-9.0f, -2.0f));
        }
        if (!play::sound(effect)) continue;
        ++sound;
        const float eye_pace = pick(2) == 0 ? 1.0f : between(0.3f, 3.0f);
        const float longest  = play::longest(effect, eye_pace);
        slow += longest > pack::MostSeconds;
        Any played(effect);
        holds("a thrown effect", played, longest, 3, eye_pace);
    }
    need(sound > 1000 && slow > 10, "the dice write many effects that are sound, and some that last too long");
    return sound;
}

}  // namespace

int main()
{
    const auto settle = std::find_if(HabitFields.begin(), HabitFields.end(),
                                     [](const HabitField& one) { return std::string_view(one.name) == "settle_pace"; });
    need(settle->least == play::SettleLeast && settle->greatest == play::SettleMost,
         "a character has a settle pace in this range");
    const int built = those_of_the_build(), thrown = those_of_the_dice();
    std::printf("%d effects of the build and %d that the dice wrote last no longer than longest() says\n", built,
                thrown);
}
