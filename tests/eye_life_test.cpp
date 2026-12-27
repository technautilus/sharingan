/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eye that is alive: when it blinks and where it looks, and the black lids before the iris.
//
//   cmake -S tools/eyes_preview -B build/eyes_preview && cmake --build build/eyes_preview && build/eyes_preview/eye_life_test
#undef NDEBUG
#include "../main/apps/app_eyes/engine/model/life.h"
#include "../main/apps/app_eyes/engine/view/eyeball.h"
#include "../main/apps/app_eyes/engine/view/lids.h"
#include "eye_pictures.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>

using namespace eyes;

// What is counted here depends on what the dice pick, and so on the effects that there are. This test is written for
// these six, and is built with them whatever the watch has by now (EYES_EFFECTS in tools/eyes_preview/CMakeLists.txt):
// a new effect leaves it as it is, and has a test of its own in tests/effects/.
static_assert(std::is_same_v<Effects::Roster, std::tuple<Turn, Afterimage, RingPush, Glow, Negative, Blood>>,
              "eye_life_test is built with the six effects that it is written for: -DEYES_EFFECTS=...");

namespace {

constexpr int Quick = int(feel::QuickEnd / Refresh) + 1;   // Pictures after a key or a finger until only the pattern is left.
constexpr float TurnAngle = effects::turn.tracks[0].outs[0].times;  // Of the turn of the power: once around.
constexpr Life::Pose Pattern{};  // Only the pattern: lids wide open, the look in the middle, night around the iris.

float far(const Life::Pose& pose)
{
    return std::hypot(pose.look.x, pose.look.y);
}
// The direction of the look, as if it went equally far to all sides.
float way(const Life::Pose& pose)
{
    return std::atan2(pose.look.y / (pose.look.y > 0.0f ? feel::FightDown : feel::FightUp), pose.look.x / feel::LookWide);
}

// The same seed gives the same life, another seed another one.
void same_again()
{
    Life one, two, other(12345);
    bool differs = false;
    for (int i = 0; i < 4000; ++i) {
        const float shaken = i > 1500 && i < 1700 ? 0.6f : 0.0f;
        one.update(Refresh, true, shaken), two.update(Refresh, true, shaken), other.update(Refresh, true, shaken);
        assert(one.pose() == two.pose());
        differs = differs || !(one.pose() == other.pose());
    }
    assert(differs);
}

// Nothing while the eye is used, also when the watch is shaken then, and nothing before the first blink. The blink
// itself gives nothing away: the white comes up behind the shut lids.
void only_at_rest()
{
    Life life;
    for (int i = 0; i < 2000; ++i) {
        life.update(Refresh, false, i % 300 < 100 ? 1.0f : 0.0f);
        assert(life.pose() == Pattern && life.quiet());
    }
    int first = -1;
    for (int i = 0; i < 400 && first < 0; ++i) {
        life.update(Refresh, true);
        if (!life.quiet()) first = i;
    }
    const float time = first * Refresh;
    std::printf("first blink after %.2f s of rest\n", time);
    assert(time >= feel::FirstFrom - Refresh && time <= feel::FirstTo + Refresh);
    bool shut = false;
    const int blink = int((feel::LidShut + feel::LidHeld + feel::WhiteIn) / Refresh) + 2;
    for (int i = 0; i < blink; ++i) {
        const Life::Pose pose = life.pose();
        assert(far(pose) == 0.0f && pose.glare == 0.0f);
        shut = shut || pose.upper == 1.0f;
        if (!shut) assert(pose.white == 0.0f && pose.lower == 0.0f && pose.upper > 0.0f);  // It is the blink, over the pattern.
        life.update(Refresh, true);
    }
    // Then it is a whole eye that rests on you.
    const Life::Pose pose = life.pose();
    assert(shut && life.awake() && pose.white == 1.0f);
    assert(std::fabs(pose.upper - feel::UpperRest) < 0.01f && std::fabs(pose.lower - feel::LowerRest) < 0.01f);
}

// Ten calm minutes: it blinks, glances, loses interest and stares, and never fights or glares. A jump is short,
// and the longer the further it goes; between the jumps the look is never far from its point. No two blinks are the
// same: quick ones and slow ones, some only half, some soon after the last and some after a long look. Rarely it
// glows for a while by itself.
void calm()
{
    Life life;
    Life::Pose before = life.pose();
    int moving = 0, blinks = 0, glances = 0, stares = 0, longest = 0, tiny = 0, dips = 0, casts = 0, embers = 0;
    float jumped = 0.0f, since_stare = 100.0f, since_cast = 100.0f, turned = 0.0f, since_ember = 100.0f, ember = 0.0f;
    bool shut = false, away = false, wide = false, dipped = false, casting = false, parted = false, glowed = false;
    bool glowing = false;
    // Each time the upper lid comes down beyond the middle of its way: how far, for how long, and whether the look
    // jumped then. That one is the small blink of a jump.
    struct Down {
        float most   = 0.0f;
        int pictures = 0;
        bool jumped  = false;
    } down;
    constexpr float Low = 0.45f;
    int halves = 0;
    float quickest = 100.0f, slowest = 0.0f, since_blink = 0.0f, soonest = 100.0f, latest = 0.0f;
    for (int i = 0; i < 10 * 3600; ++i) {
        life.update(Refresh, true);
        const Life::Pose now = life.pose();
        // Now and then a stare goes on to the power: the pattern turns by itself, is seen twice, or the eye glows, and
        // the first two only then.
        since_cast += Refresh;
        if (life.casting() && !casting) {
            assert(since_cast >= feel::CastEvery - 0.5f);
            ++casts;
        }
        if (life.casting()) since_cast = 0.0f;
        else assert(life.pose().turn == 0.0f && now.split == 0.0f);
        casting = life.casting();
        turned += life.pose().turn;
        parted = parted || now.split > 0.1f;
        glowed = glowed || (casting && now.glow > 0.5f);
        // And rarely it glows by itself: on you, not as much as with its power, and not too often. The light comes
        // and goes once.
        since_ember += Refresh;
        const bool own = now.glow > 0.0f && !casting;
        if (own && !glowing) {
            assert(since_ember >= feel::EmberEvery - 0.5f);
            ++embers, since_ember = 0.0f, ember = 0.0f;
        }
        if (own) {
            assert(now.glow <= feel::EmberTo + 1e-3f && since_ember < 9.0f);
            if (now.glow > 0.3f) assert(far(now) < 0.1f);
            if (now.glow < ember - 0.05f) assert(now.glow <= before.glow + 1e-5f);
            ember = std::max(ember, now.glow);
        } else if (glowing && !casting) {
            assert(ember >= feel::EmberFrom * 0.95f);
        }
        glowing = own;
        assert(now.glow >= 0.0f && now.glow <= 1.0f);
        assert(now.upper >= 0.0f && now.upper <= 1.0f && now.lower >= 0.0f && now.lower <= 1.0f);
        // No glare: but for its power the lids may narrow a part of the way to it, and less when it glows by itself.
        assert((now.glare == 0.0f || since_cast < 2.5f || since_ember < 6.0f) && now.glare <= feel::NarrowWeak + 1e-3f);
        if (since_cast >= 2.5f) assert(now.glare <= feel::EmberNarrow + 1e-3f);
        assert(!life.fighting() && now.white >= before.white && now.white <= 1.0f);
        assert(std::fabs(now.look.x) <= feel::LookWide + feel::TinyJump + 1e-4f);
        assert(now.look.y >= -feel::LookUp - feel::TinyJump && now.look.y <= feel::LookDown + feel::TinyJump);
        assert(now.press >= 0.0f && now.press <= feel::PressMost + 1e-6f);
        assert(now.near >= -1e-4f && now.near <= feel::StareNear * 1.01f && now.tight <= feel::StareTight * 1.01f);
        // A jump: the look moves more in a picture than it does when it wanders.
        const float step = std::hypot(now.look.x - before.look.x, now.look.y - before.look.y);
        if (step > 0.025f) {
            ++moving, jumped += step;
        } else {
            if (moving > 0) assert(moving * Refresh <= Life().jumpTime({0.0f, 0.0f}, {jumped, 0.0f}) + 2.0f * Refresh);
            if (step > 0.0f && step < feel::TinyJump * 1.2f && far(now) < 0.1f) ++tiny;
            longest = std::max(longest, moving), moving = 0, jumped = 0.0f;
        }
        if (now.upper == 1.0f && !shut) ++blinks;
        shut = now.upper == 1.0f;
        since_blink += Refresh;
        if (now.upper > Low) {
            down.most = std::max(down.most, now.upper), ++down.pictures, down.jumped = down.jumped || step > 0.025f;
        } else if (down.pictures > 0) {
            const float took = down.pictures * Refresh;
            if (down.most == 1.0f) quickest = std::min(quickest, took), slowest = std::max(slowest, took);
            else if (!down.jumped) ++halves, assert(down.most > Low + 0.05f && down.most < 0.8f);
            // The second of two blinks comes at once: that is no rest between them.
            if (!down.jumped && since_blink - took > 0.6f) {
                soonest = std::min(soonest, since_blink - took), latest = std::max(latest, since_blink - took);
            }
            if (!down.jumped) since_blink = 0.0f;
            down = {};
        }
        // The small blink of a far jump: the lid dips and comes back, without shutting.
        const bool dip = now.upper > feel::UpperBored + 0.1f && now.upper < 0.9f && step > 0.025f;
        if (dip && !dipped) ++dips;
        dipped = dip || (dipped && now.upper > feel::UpperBored + 0.05f);
        if (far(now) > 0.2f && !away) ++glances;
        away = far(now) > 0.2f;
        // The stare: lids wide open, the look on you, and not too often. The power begins as one.
        since_stare += Refresh;
        const bool stare = life.awake() && (now.upper < 0.02f || life.casting());
        if (stare && !wide) {
            assert(since_stare >= feel::StareEvery - 0.5f);
            ++stares, since_stare = 0.0f;
        }
        if (stare && !life.casting()) assert(far(now) == 0.0f && now.near > 0.0f);
        wide   = stare;
        before = now;
    }
    std::printf("ten calm minutes: %d blinks, %d small ones in a jump, %d looks aside, %d stares, %d of them with the power, "
                "%d tiny jumps; it glows %d times by itself; a jump takes at most %d pictures\n", blinks, dips, glances, stares,
                casts, tiny, embers, longest);
    std::printf("    the lid of a blink is down for %.2f..%.2f s, and %d blinks are only half; %.1f..%.1f s from one to the "
                "next\n", quickest, slowest, halves, soonest, latest);
    assert(quickest < 0.12f && slowest > 0.26f && halves >= 3 && halves < blinks / 4 && soonest < 1.6f && latest > 6.0f);
    assert(longest <= int(Life().jumpTime({-feel::LookWide, 0.0f}, {feel::LookWide, 0.0f}) / Refresh) + 2);
    assert(blinks >= 60 && blinks <= 220 && glances >= 30 && stares >= 4 && tiny >= 200 && dips >= 1);
    assert(embers >= 2 && embers <= 8);
    // Each time the pattern turned once around or not at all, and what shows the power takes turns.
    const float whole = std::fabs(TurnAngle);
    assert(casts >= 3 && casts < stares && std::fabs(std::remainder(turned, whole)) < 1e-3f);
    assert(int(parted) + int(glowed) + int(std::fabs(turned) > 0.5f * whole) >= 2 && std::fabs(turned) < (casts - 0.5f) * whole);
}

struct Fight {
    int began     = -1;  // Pictures from the first shake to the first jump,
    int open      = -1;  // and until the lids are open.
    int points    = 0;
    float locked  = 0.0f;  // Seconds on a point, on average,
    float reached = 0.0f;  // and how far the points are from the middle.
};

// Shaken from a picture on, for some pictures. Checks the fight and its end; the life is calm again afterwards.
Fight fight(Life& life, float shaken, int pictures)
{
    Fight result;
    Life::Pose before = life.pose();
    std::vector<Life::Pose> points;
    int still = 0, stops = 0;
    constexpr float Open = feel::UpperAlert + 0.03f;
    for (int i = 0; i < pictures; ++i) {
        life.update(Refresh, true, shaken);
        const Life::Pose now = life.pose();
        assert(life.fighting());
        // No light of its own in a fight: what there was goes out, after a moment if it was just coming.
        assert(now.glow <= before.glow || i < 6);
        if (i * Refresh > 0.5f) assert(now.glow == 0.0f);
        if (result.began < 0 && !(now.look == before.look)) result.began = i;
        if (result.open < 0 && now.upper <= Open && now.glare < 0.05f) result.open = i;
        if (result.open >= 0) assert(now.upper <= Open && now.glare < 0.05f);  // Open for the whole fight: no blink.
        assert(now.upper <= before.upper + 1e-4f || now.upper <= Open);         // Whatever the lids did, they only open.
        if (i * Refresh > feel::WhiteIn + 0.1f) assert(now.white == 1.0f);      // And it is a whole eye, blink or not.
        if (now.look == before.look && result.began >= 0) {
            if (++still == 1) {
                // Locked on a point: never the one before.
                // Another direction, not only another distance.
                assert(points.empty() || std::fabs(std::remainder(way(now) - way(points.back()), 6.2831853f)) > 0.5f);
                points.push_back(now);
                result.reached += far(now);
                ++stops;
            }
            result.locked += Refresh;
        } else {
            still = 0;
        }
        before = now;
    }
    assert(result.began >= 0 && result.began * Refresh <= 0.1f && result.open >= 0 && result.open * Refresh <= 0.15f);
    result.points = stops;
    result.locked /= std::max(stops, 1);
    result.reached /= std::max(stops, 1);

    // The end: last jumps, the middle, the lids narrow slowly, the glare, a blink, and it rests on you, more awake.
    // In the glare the eye glows, and that goes out slowly when the glare is over.
    enum { Jumps, Middle, Narrow, Glare, Shut, Open_, Calm } stage = Jumps;
    int narrowing = 0;
    float glow = 0.0f;
    for (int i = 0; i < 700 && stage != Calm; ++i) {
        life.update(Refresh, true, 0.0f);
        const Life::Pose now = life.pose();
        assert(now.glow <= feel::GlareGlow + 1e-4f && (stage >= Narrow || now.glow < 0.05f));
        // It comes with the glare, and goes when the blink begins that ends it: once.
        if (stage < Glare) assert(now.glow >= before.glow);
        if (stage > Glare || now.glow < glow) assert(now.glow <= before.glow);
        glow = std::max(glow, now.glow);
        if (stage == Jumps && far(now) == 0.0f) stage = Middle;
        if (stage == Middle) assert(far(now) == 0.0f && now.upper < 0.5f);
        if (stage == Middle && now.glare > 0.05f) stage = Narrow;
        if (stage == Narrow) assert(now.glare >= before.glare - 1e-5f && far(now) == 0.0f), ++narrowing;
        if (stage == Narrow && now.glare > 0.98f) stage = Glare;
        if (stage == Glare && now.upper > feel::UpperRest + 0.1f) stage = Shut;
        if (stage == Glare) assert(now.glare > 0.98f && far(now) == 0.0f);
        if (stage == Shut && now.upper == 1.0f) stage = Open_;
        if (stage == Open_) assert(now.glare == 0.0f || now.upper == 1.0f);  // The glare ends behind the lids.
        if (stage == Open_ && now.upper < feel::UpperAlert + 0.005f) stage = Calm;
        before = now;
    }
    assert(stage == Calm && !life.fighting() && narrowing * Refresh > 0.3f && glow > 0.95f * feel::GlareGlow);
    const Life::Pose after = life.pose();
    assert(after.white == 1.0f && after.glare == 0.0f && far(after) < feel::TinyJump * 1.5f);
    assert(std::fabs(after.lower - feel::LowerAlert) < 0.02f);
    return result;
}

void fights()
{
    // In the calm rest, at two strengths: harder shaking makes the stops shorter and the jumps longer.
    Life weak, hard;
    for (int i = 0; i < 60; ++i) weak.update(Refresh, true), hard.update(Refresh, true);
    const Fight little = fight(weak, 0.2f, 600), much = fight(hard, 1.0f, 600);
    std::printf("fight: begins after %d pictures; weak %d points, %.2f s and %.2f radii each; hard %d points, %.2f s and %.2f\n",
                much.began, little.points, little.locked, little.reached, much.points, much.locked, much.reached);
    assert(much.locked < 0.6f * little.locked && much.reached > 1.3f * little.reached);

    // In every picture of the first blink and of what follows it, and of the glare of an earlier fight.
    int moments = 0;
    for (int at = 100; at < 900; ++at) {
        Life life;
        for (int i = 0; i < at; ++i) life.update(Refresh, true);
        if (life.quiet()) continue;
        fight(life, 0.7f, 90);
        ++moments;
    }
    for (int at = 0; at < 300; at += 3) {
        Life life;
        for (int i = 0; i < 60; ++i) life.update(Refresh, true, 0.5f);
        for (int i = 0; i < at; ++i) life.update(Refresh, true);
        fight(life, 0.7f, 90);
        ++moments;
    }
    std::printf("%d fights that begin in the middle of something\n", moments);
    assert(moments > 400);
}

// A key or a finger at every moment, calm or in a fight or at its end: everything goes back at once, evenly, and
// after three pictures the lids are open and the look is in the middle. The white goes out a little later. Then only
// the whole round pattern is left.
void input_wins()
{
    int cases = 0;
    for (int at = 0; at < 2400; at += 1) {
        Life life;
        const auto shaken = [](int i) { return i > 900 && i < 1100 ? 0.6f : 0.0f; };
        for (int i = 0; i < at; ++i) life.update(Refresh, true, shaken(i));
        const Life::Pose from = life.pose();
        if (life.quiet()) continue;
        ++cases;
        Life::Pose before = from;
        for (int i = 1; i <= Quick + 1; ++i) {
            life.update(Refresh, false, shaken(at + i));
            const Life::Pose now = life.pose();
            // No jump: the look and the white take at most their even share in each picture, and nothing grows. The
            // lids hold back at first, so that the white goes out where it stands: they have opened less than the
            // white has gone out, and their last step is the largest, less than twice the even share.
            const float share = Refresh / feel::QuickEnd + 0.001f;
            assert(now.upper <= before.upper && before.upper - now.upper <= from.upper * 2.0f * share + 1e-6f);
            assert(now.lower <= before.lower && before.lower - now.lower <= from.lower * 2.0f * share + 1e-6f);
            assert(now.glare <= before.glare && before.glare - now.glare <= from.glare * 2.0f * share + 1e-6f);
            assert(now.glow <= before.glow && before.glow - now.glow <= from.glow * share + 1e-6f);
            assert(far(now) <= far(before) + 1e-6f && far(before) - far(now) <= far(from) * share + 1e-5f);
            assert(now.white <= before.white && before.white - now.white <= from.white * share + 1e-6f);
            assert(now.upper * from.white >= from.upper * now.white - 1e-6f && now.lower * from.white >= from.lower * now.white - 1e-6f);
            if (i >= Quick) assert(now == Pattern && life.quiet());
            assert(life.pose().turn == 0.0f);  // A pattern that turned by itself stops where it is.
            before = now;
        }
        // And the next rest begins anew, with the pattern alone.
        for (int i = 0; i < int(feel::FirstFrom / Refresh) - 2; ++i) {
            life.update(Refresh, true);
            assert(life.quiet());
        }
    }
    std::printf("%d moments of a key or a finger\n", cases);
    assert(cases > 1500);
}

// What a cast was like.
struct Cast {
    float upper = 1.0f, lower = 1.0f;  // The lids of the stare, just before the power shows,
    float narrow = 0.0f;               // and how far they were narrowed to the glare at most.
    float began   = 0.0f;  // Seconds from its first picture until something shows it,
    float lasted  = 0.0f;  // that the pattern turns,
    float fastest = 0.0f;  // radians per second at most,
    float turned  = 0.0f;  // and the whole angle.
    float split   = 0.0f;  // The most that the pattern was seen twice, in radians.
    float tight   = 0.0f;  // The most that the pattern was drawn together,
    float near    = 0.0f;  // and that the ball came nearer.
    float glow    = 0.0f;  // The most that the eye glowed.
    float negative = 0.0f;  // Seconds for which some of the picture was its negative, at the end,
    float blood    = 0.0f;  // or for which the eye bled.
    bool blinked  = false;  // Before the stare,
    bool aside    = false;  // or the look went aside first.
    bool tired    = false;  // Afterwards the lids sank below their rest,
    int blinks    = 0;      // and so many blinks ended it.
    int first     = 0;      // What showed the power first, as in shows().
    // What showed it: 1 the turn, 2 the afterimage, 4 the glow, 8 the push of the rings, and their sums.
    enum { Turned = 1, Parted = 2, Glowed = 4, Pushed = 8 };
    int shows() const
    {
        return (turned != 0.0f ? Turned : 0) + (split > 0.0f ? Parted : 0) + (glow > 0.0f ? Glowed : 0) +
               (tight > feel::StareTight * 1.05f ? Pushed : 0);
    }
};

// The power, asked for now. The eye is on you, with its lids further open, as they were or narrowed. Then its pattern
// turns by itself, exactly once around, one way and with one peak of its speed; or it is seen twice and goes together
// again; or the eye glows, once; or one of these after another, and never two at once. The rings of the last eyes
// draw together and are pushed out, and what turns in them turns with that; or they glow. Now and then the picture
// is its negative for a moment when all that is over, or an eye that has Amaterasu bleeds. While that goes on, and
// for feel::CastAgain after it, it is not taken again.
Cast cast(Life& life, const EyeDesign& eye)
{
    const bool turns = !eye.contours.empty();
    // It may use it by itself just then: as soon as it takes it, then.
    for (int i = 0, after = 0; !life.cast(); ++i) {
        after = life.casting() ? 0 : after + 1;
        assert(after < int(feel::CastAgain / Refresh) + 3 && i < 600);
        life.update(Refresh, true);
    }
    const bool rings = !eye.white;
    Cast result;
    int pictures = 0, first = -1, last = -1, shown = -1;
    float before = 0.0f, way = 0.0f, apart = 0.0f, light = 0.0f;
    bool fell = false, closing = false, wide = false, fading = false;
    int negative = 0;  // 1 while the picture is turned over, 2 after it.
    Zone ring{0.0f, 0.0f};
    int bleeding = 0;  // The same for the blood.
    Flow flow{0.0f, 0.0f};
    Life::Pose earlier = life.pose();
    const play::Amount& parts = effects::afterimage.tracks[0].keys[0].to;
    for (;;) {
        life.update(Refresh, true);
        const float step  = life.pose().turn;
        const float speed = std::fabs(step) / Refresh;
        // One way round, with one peak: it gets faster, and from then on only slower.
        if (step != 0.0f) {
            assert(turns && step * way >= 0.0f);
            way   = step;
            first = first < 0 ? pictures : first, last = pictures;
        }
        fell = fell || speed < before - 1e-3f;
        if (fell) assert(speed <= before + 1e-3f);
        before         = speed;
        result.fastest = std::max(result.fastest, speed);
        result.turned += step;
        const Life::Pose pose = life.pose();
        // Seen twice: apart fast, and together again without parting anew. Never while the pattern turns fast.
        assert(pose.split >= 0.0f && pose.split <= parts.times * parts.of.to && (turns && !rings ? true : pose.split == 0.0f));
        closing = closing || pose.split < apart - 1e-5f;
        if (closing) assert(pose.split <= apart + 1e-5f);
        if (pose.split > 0.05f) assert(speed < 2.5f);
        apart        = pose.split;
        result.split = std::max(result.split, pose.split);
        // It glows: the light comes fast and goes slowly, once. While there is much of it nothing else shows the
        // power.
        assert(pose.glow >= 0.0f && pose.glow <= 1.0f);
        fading = fading || pose.glow < light - 1e-5f;
        if (fading) assert(pose.glow <= light + 1e-5f);
        if (pose.glow > 0.15f) assert(speed < 0.5f && pose.split < 0.03f && pose.tight < feel::StareTight * 1.05f);
        light       = pose.glow;
        result.glow = std::max(result.glow, pose.glow);
        // Its negative closes the power, once: the picture turns over from the middle outwards, and comes back from
        // the middle. Nothing else shows the power then, the eye is on you, and it does not blink. It never closes
        // a use of the power in which the eye glowed. And not sooner than a second after the cast began: so no two
        // of them are less than a second apart.
        if (const Zone zone = pose.negative; zone.to > zone.from) {
            assert(negative != 2 && zone.from >= ring.from && zone.to >= ring.to && zone.to <= 1.0f);
            assert(speed < 0.5f && pose.split < 0.03f && result.glow == 0.0f && far(pose) == 0.0f && pose.upper < 0.9f);
            assert(pictures * Refresh > 1.0f);
            negative = 1, ring = zone;
            result.negative += Refresh;
        } else if (negative == 1) {
            negative = 2;
        }
        // Or blood closes it, once, in an eye that has Amaterasu: it runs down, and then it runs off, and nothing of
        // it ever goes back. The eye is on you all the time and does not blink, and nothing else shows the power.
        if (const Flow blood = pose.blood; blood.to > blood.from) {
            assert(Blood().fits(eye) && bleeding != 2 && negative == 0 && blood.from >= flow.from && blood.to >= flow.to);
            assert(blood.from >= 0.0f && blood.to <= 1.0f && (blood.from == 0.0f || pictures * Refresh > effects::blood.moves.held.from));
            assert(speed < 0.5f && pose.split < 0.03f && result.glow == 0.0f && far(pose) == 0.0f && pose.upper < 0.9f);
            bleeding = 1, flow = blood;
            result.blood += Refresh;
        } else if (bleeding == 1) {
            bleeding = 2;
        }
        if (!life.casting()) break;
        assert(!life.cast() && life.awake() && !life.fighting() && pose.glare <= feel::NarrowWeak + 1e-3f);
        result.narrow = std::max(result.narrow, pose.glare);
        // What came before the stare.
        wide = wide || pose.near > 0.5f * feel::StareNear;
        if (!wide && pose.upper == 1.0f) result.blinked = true;
        if (!wide && pictures > 0 && far(pose) > 0.2f && far(pose) > far(earlier)) result.aside = true;
        if (wide && pictures * Refresh > 0.5f) assert(far(pose) == 0.0f);  // On you, all the time.
        // The lids of the stare: as they stand when the power begins to show.
        result.tight = std::max(result.tight, pose.tight), result.near = std::max(result.near, pose.near);
        if (result.first == 0) result.first = result.shows() & Cast::Pushed ? int(Cast::Pushed) : result.shows();
        if (result.first != 0 && shown < 0) shown = pictures, result.upper = earlier.upper, result.lower = earlier.lower;
        earlier = pose;
        assert(++pictures < 900);
    }
    result.began = shown * Refresh;
    if (first >= 0) result.lasted = (last - first + 1) * Refresh;
    assert(result.turned == 0.0f || std::fabs(std::fabs(result.turned) - std::fabs(TurnAngle)) < 1e-4f);
    assert(life.pose().split == 0.0f && life.pose().glow == 0.0f && negative != 1 && bleeding != 1);
    assert(result.glow == 0.0f || (result.glow >= effects::glow.tracks[0].keys[0].to.of.from * 0.98f && fading));
    assert(result.negative == 0.0f || (result.negative > 0.35f && result.negative < 0.6f));
    // It bleeds for as long as the blood takes to run down, to hang and to run off.
    if (result.blood != 0.0f) {
        assert(result.blood > effects::blood.moves.out + effects::blood.moves.held.from + effects::blood.moves.back - 0.1f);
        assert(result.blood < effects::blood.moves.out + effects::blood.moves.held.to + effects::blood.moves.back + 0.1f);
    }
    const Life::Pose end = life.pose();
    const int shows      = result.shows();
    assert(shows != 0 && result.first != 0 && (shows & result.first) == result.first);
    if (rings) {
        // Their rings draw together and are pushed out, and are back before it is over; what turns in them turns with
        // that, and never alone. Or they glow.
        assert(!(shows & Cast::Parted) && bool(shows & Cast::Turned) == (turns && (shows & Cast::Pushed)));
        if (shows & Cast::Pushed) {
            const float together = effects::ring_push.tracks[0].keys[0].to.times;
            const float out      = effects::ring_push.tracks[1].keys[0].to.times;
            assert(result.tight > 0.9f * together && result.near > 0.7f * out && result.near <= out);
        }
        assert(end.tight < feel::StareTight + 0.01f && end.near < feel::StareNear + 0.01f);
    } else {
        // The pattern of the others does only what it does in every stare, and one thing or two show the power.
        assert(result.tight < feel::StareTight * 1.01f && result.near < feel::StareNear * 1.01f);
        assert(turns || !(shows & (Cast::Turned | Cast::Parted)));
    }
    assert(shown >= 0 && result.began >= feel::CastHoldFrom * feel::StillHold - Refresh);
    // Not again at once.
    for (int i = 1; i < int(feel::CastAgain / Refresh); ++i) {
        assert(!life.cast());
        life.update(Refresh, true);
    }
    life.update(Refresh, true), life.update(Refresh, true);
    return result;
}

// Left alone after it, the lids come back slowly, and mostly a blink ends it: then it rests on you as ever, until it
// looks at something else. Tired lids have sunk below their rest by now, and only a blink brings them up again.
void settle(Life& life, Cast& result)
{
    result.tired = life.pose().upper > feel::UpperRest + 0.04f;
    bool shut    = false;
    int calm     = 0;
    for (int i = 0; i < 600 && calm < 25; ++i) {
        life.update(Refresh, true);
        const Life::Pose pose = life.pose();
        if (life.casting() || far(pose) > 0.1f) return;  // Its life goes on.
        assert(life.pose().turn == 0.0f && pose.split == 0.0f && pose.glow == 0.0f);
        if (pose.upper == 1.0f && !shut) ++result.blinks;
        shut = pose.upper == 1.0f;
        // A second blink would follow the first at once.
        const bool rest = std::fabs(pose.upper - feel::UpperRest) < 0.005f && std::fabs(pose.lower - feel::LowerRest) < 0.005f &&
                          pose.glare < 0.01f;
        calm            = rest && (result.blinks > 0 || i * Refresh > 1.6f) ? calm + 1 : 0;
        assert(!result.tired || result.blinks > 0 || pose.upper > feel::UpperRest + 0.04f);
    }
    assert(calm > 0 && life.pose().near < 0.003f && life.pose().white == 1.0f);
}

void power()
{
    // The four kinds of eye, asked at many moments of their life: while only the pattern is there, in a blink, in a
    // glance. No two times are the same. Mostly the lids hardly move, or they narrow; now and then they open, anything
    // from a little to all the way that the kind of eye opens them. The kinds stay apart all the same: the stronger
    // the eye, the less its lids open at most and on the average, the less they narrow, and the more slowly its
    // pattern turns, every time. Only the weaker ones are ever tired afterwards.
    struct Kind {
        float open[2] = {1.0f, 0.0f}, narrow[2] = {1.0f, 0.0f}, fastest[2] = {100.0f, 0.0f}, lasted[2] = {100.0f, 0.0f};
        float began[2] = {100.0f, 0.0f}, opened = 0.0f;
        int count = 0, shows[16] = {}, forward = 0, backward = 0, blinked = 0, aside = 0, tired = 0, blinks[3] = {};
        int still = 0, narrowed = 0, closed = 0, bled = 0;
    };
    const auto range = [](float* of, float value) { of[0] = std::min(of[0], value), of[1] = std::max(of[1], value); };
    Kind kinds[4];
    int moments = 0;
    for (int level = 0; level < 4; ++level) {
        Kind& kind = kinds[level];
        for (int at = 0; at < 1500; at += 11) {
            Life life(1000 + at);
            const EyeDesign& eye = eye_of(uint8_t(level));
            life.be(eye);
            for (int i = 0; i < at; ++i) life.update(Refresh, true);
            Cast one = cast(life, eye);
            // And again at once: not the same thing shows it first twice in a row.
            if (at % 3 == 0) {
                const Cast two = cast(life, eye);
                assert(one.first != two.first);
                one = two;
            }
            settle(life, one);
            ++kind.count, ++moments;
            // How far the lids are open, of the way from their rest to wide open.
            const float open = (feel::UpperRest - one.upper) / (feel::UpperRest - feel::UpperWide);
            assert(std::fabs(open - (feel::LowerRest - one.lower) / (feel::LowerRest - feel::LowerWide)) < 0.02f);
            range(kind.open, open), range(kind.began, one.began);
            kind.opened += open;
            // Narrowed, they are not open too. A little may be left of the time before, if that was a moment ago:
            // less than the least that any eye narrows them, which is 0.14.
            if (one.narrow > 0.12f) ++kind.narrowed, range(kind.narrow, one.narrow), assert(open < 0.01f);
            else if (open <= feel::StillMost * feel::Powers[level].open + 0.005f) ++kind.still;
            if (one.turned != 0.0f) {
                range(kind.fastest, one.fastest), range(kind.lasted, one.lasted);
                ++(one.turned * TurnAngle > 0.0f ? kind.forward : kind.backward);
            }
            ++kind.shows[one.shows()];
            kind.blinked += one.blinked, kind.aside += one.aside, kind.tired += one.tired;
            kind.closed += one.negative > 0.0f, kind.bled += one.blood > 0.0f;
            ++kind.blinks[std::min(one.blinks, 2)];
        }
        const float most = feel::Powers[level].open;
        kind.opened /= kind.count;
        std::printf("the power of kind %d, %d times: the lids open %.0f..%.0f %% of the way, %.0f %% on the average; %d times they "
                    "hardly move, %d times they narrow, by %.2f..%.2f\n", level, kind.count, 100.0f * kind.open[0],
                    100.0f * kind.open[1], 100.0f * kind.opened, kind.still, kind.narrowed, kind.narrow[0], kind.narrow[1]);
        std::printf("    it shows after %.2f..%.2f s; the turn takes %.2f..%.2f s with %.1f..%.1f rad/s at most\n", kind.began[0],
                    kind.began[1], kind.lasted[0], kind.lasted[1], kind.fastest[0], kind.fastest[1]);
        // One thing shows it, or two.
        const int push = Cast::Pushed | (eye_of(uint8_t(level)).contours.empty() ? 0 : int(Cast::Turned));
        const int ways[3] = {level == int(kinds::Rinnegan) ? push : int(Cast::Turned),
                             level == int(kinds::Rinnegan) ? 0 : int(Cast::Parted), Cast::Glowed};
        int alone[3] = {}, two = 0, dark = 0;  // Dark: without a glow.
        for (int shows = 1; shows < 16; ++shows) {
            if (!(shows & Cast::Glowed)) dark += kind.shows[shows];
            bool one = false;
            for (int way = 0; way < 3; ++way)
                if (ways[way] != 0 && shows == ways[way]) alone[way] = kind.shows[shows], one = true;
            if (!one) two += kind.shows[shows];
        }
        std::printf("    %d turns or pushes, %d afterimages, %d glows, %d times two of them; %d turns against the clock, %d with "
                    "it; first a blink %d times, a look aside %d; tired %d times; no blink after it %d times, one %d, two %d; "
                    "the negative closed it %d times, blood %d times\n",
                    alone[0], alone[1], alone[2], two, kind.forward, kind.backward, kind.blinked, kind.aside, kind.tired,
                    kind.blinks[0], kind.blinks[1], kind.blinks[2], kind.closed, kind.bled);
        // It is never the same: every way of it comes up, and the times differ.
        assert(kind.began[1] - kind.began[0] > 0.4f && kind.blinked > 5 && kind.aside > 5);
        assert(2 * kind.forward > 3 * kind.backward && kind.backward > 3 && kind.blinks[1] > 10);
        assert(alone[0] > 20 && alone[2] > 20 && two > 5 && alone[0] + alone[1] + alone[2] + two == kind.count);
        assert(level == int(kinds::Rinnegan) ? alone[1] == 0 : alone[1] > 20);
        // Only now and then, of the times without a glow. And blood only in an eye that has Amaterasu, of the times
        // that the negative leaves to it.
        assert(dark > 40 && kind.closed > dark / (3 * effects::negative.closes_of) && kind.closed < 2 * dark / effects::negative.closes_of);
        if (Blood().fits(eye_of(uint8_t(level)))) assert(kind.bled > dark / (3 * effects::blood.closes_of) && kind.bled < 2 * dark / effects::blood.closes_of);
        else assert(kind.bled == 0);
        assert(kind.fastest[1] < 15.0f && kind.lasted[1] < 3.2f);
        // From hardly anything to all that the kind opens them, and open only now and then.
        const int opened = kind.count - kind.still - kind.narrowed;
        assert(kind.open[0] < 0.01f && kind.open[1] > 0.85f * most && kind.open[1] <= most + 0.005f);
        assert(kind.still > kind.count * 30 / 100 && kind.narrowed > kind.count * 22 / 100);
        assert(opened > kind.count * 10 / 100 && opened < kind.count * 30 / 100);
        assert(kind.narrow[1] <= feel::NarrowStrong + (feel::NarrowWeak - feel::NarrowStrong) * most + 1e-3f);
        if (level > 0) {
            const Kind& weaker = kinds[level - 1];
            assert(kind.opened < 0.8f * weaker.opened && kind.open[1] < 0.8f * weaker.open[1]);
            assert(kind.narrow[1] < weaker.narrow[1] && kind.narrow[0] < weaker.narrow[0]);
            assert(kind.fastest[1] < weaker.fastest[0] && kind.lasted[0] > weaker.lasted[1]);
        }
    }
    assert(kinds[0].open[1] > 0.85f && kinds[3].open[1] < 0.17f);
    assert(kinds[0].tired > 30 && kinds[0].tired < kinds[0].count && kinds[1].tired > 30 && kinds[2].tired == 0 && kinds[3].tired == 0);
    assert(kinds[0].blinks[2] > 3 && kinds[2].blinks[0] > 10);
    // Nothing but rings: no turn, and nothing is seen twice. The push and the glow take turns.
    Life ringed;
    ringed.be(eye_of(kinds::Rinnegan, false));
    Cast rings{};
    for (int i = 0, last = 0; i < 6; ++i) {
        const Cast now = cast(ringed, eye_of(kinds::Rinnegan, false));
        assert(now.first != last && !(now.shows() & (Cast::Turned | Cast::Parted)));
        last = now.first;
        if (now.shows() & Cast::Pushed) rings = now;
    }
    settle(ringed, rings);
    std::printf("the power of rings: drawn together by %.3f, then pushed out by %.3f; %d casts in all\n", rings.tight, rings.near,
                moments);

    // Asked while a key or a finger is at work, it waits for the rest. In a fight it is not taken at all.
    {
        Life life;
        for (int i = 0; i < 20; ++i) life.update(Refresh, false);
        assert(life.cast());
        for (int i = 0; i < 20; ++i) life.update(Refresh, false), assert(life.quiet() && !life.casting());
        life.update(Refresh, true);
        assert(life.casting());
        Life fighter;
        for (int i = 0; i < 30; ++i) fighter.update(Refresh, true, 0.8f);
        assert(fighter.fighting() && !fighter.cast());
    }
    // The watch is shaken while the power shows: the fight begins at once. A pattern that turns still comes to rest
    // a whole turn further on, one that is seen twice is soon one again, and a glow is soon out. A key or a finger
    // stops a turn where it is, and all of it is gone in a moment.
    int turning = 0, parted = 0, glowing = 0;
    for (int seed = 1; seed <= 40; ++seed) {
        for (const bool key : {false, true}) {
            Life life(seed);
            assert(life.cast());
            float turned = 0.0f;
            for (int i = 0; i < 400 && std::fabs(turned) < 1.0f && life.pose().split < 0.15f && life.pose().glow < 0.5f; ++i) {
                life.update(Refresh, true), turned += life.pose().turn;
            }
            const bool turns = std::fabs(turned) >= 1.0f, glows = life.pose().glow >= 0.5f;
            assert(turns || glows || life.pose().split >= 0.15f);
            ++(turns ? turning : glows ? glowing : parted);
            for (int i = 0; i < 200; ++i) {
                life.update(Refresh, !key, 0.8f);
                turned += life.pose().turn;
                assert(key ? life.pose().turn == 0.0f : life.fighting());
                if (i >= (key ? Quick : 40)) assert(life.pose().split == 0.0f && life.pose().glow == 0.0f);
            }
            if (turns)
                assert(key ? std::fabs(turned) < 2.5f : std::fabs(std::fabs(turned) - std::fabs(TurnAngle)) < 1e-4f);
        }
    }
    assert(turning > 10 && parted > 10 && glowing > 10);
    // And the negative, cut short while the whole picture is turned over: it comes back from the middle, at once.
    for (const bool key : {false, true}) {
        Life life(3);
        assert(life.cast(life.effects().named("negative")));
        for (int i = 0; i < 400 && life.pose().negative.to < 1.0f; ++i) life.update(Refresh, true);
        Zone before = life.pose().negative;
        assert(before.from == 0.0f && before.to == 1.0f);
        for (int i = 1; i <= 8; ++i) {
            life.update(Refresh, !key, 0.8f);
            const Zone now = life.pose().negative;
            if (i >= (key ? Quick : 5)) assert(now == (Zone{0.0f, 0.0f}));
            else if (now.to > now.from) assert(now.from > before.from && now.to == 1.0f), before = now;
        }
    }
    // And the blood, cut short while it runs down or while all of it hangs. A key or a finger: it has run off within
    // the moment of the quick end, the end after the head, and nothing jumps back. A fight: it runs off as it does
    // by itself, while the eye fights already.
    for (const bool key : {false, true}) {
        for (const float until : {0.5f, 1.0f}) {
            Life life(3);
            life.be(designs()[eye_named("宇智波鼬")]);
            assert(life.cast(life.effects().named("blood")));
            for (int i = 0; i < 400 && life.pose().blood.to < until; ++i) life.update(Refresh, true);
            Flow before = life.pose().blood;
            assert(before.from == 0.0f && before.to >= until);
            int left = 0;
            for (int i = 1; i <= 100; ++i) {
                life.update(Refresh, !key, 0.8f);
                const Flow now = life.pose().blood;
                assert(key || life.fighting());
                if (now.to <= now.from) continue;
                assert(now.from > before.from && now.to >= before.to && now.to <= 1.0f);
                before = now, left = i;
            }
            assert(key ? left < Quick : left * Refresh > 0.4f && left * Refresh < effects::blood.moves.back + 0.05f);
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------

constexpr float Middle     = ScreenSize / 2.0f;
constexpr float IrisRadius = Middle * feel::Size;

// Light in a circle around the middle.
Picture light(float radius)
{
    Picture picture(ScreenSize * ScreenSize, 0);
    for (int y = 0; y < ScreenSize; ++y)
        for (int x = 0; x < ScreenSize; ++x)
            if (std::hypot(x + 0.5f - Middle, y + 0.5f - Middle) < radius) picture[y * ScreenSize + x] = 0xFFFF;
    return picture;
}

// In strips and halves as the watch draws: light is put between the lids only, in the columns that they name for each
// row, and they take away what they hide of it.
Picture cut(const Lids& lids, const Picture& from)
{
    Picture picture(ScreenSize * ScreenSize, 0);
    std::vector<uint16_t> pixels(ScreenSize * EyeRaster::HalfRows);
    for (int top = 0; top < ScreenSize; top += EyeRaster::HalfRows) {
        const int left = EyeRaster::border(top / EyeRaster::StripRows), width = ScreenSize - 2 * left;
        const int rows = std::min(EyeRaster::HalfRows, ScreenSize - top);
        if (lids.covers(top, rows)) continue;
        std::fill(pixels.begin(), pixels.end(), 0);
        for (int row = 0; row < rows; ++row) {
            const int a = std::max(lids.from(top + row), left), b = std::min(lids.to(top + row), left + width);
            if (a < b) std::copy_n(&from[(top + row) * ScreenSize + a], b - a, &pixels[row * width + a - left]);
        }
        lids.draw(top, rows, left, width, pixels.data());
        for (int row = 0; row < rows; ++row) std::copy_n(&pixels[row * width], width, &picture[(top + row) * ScreenSize + left]);
    }
    return picture;
}

void lids()
{
    const Picture all = light(Middle), iris = light(IrisRadius), night(ScreenSize * ScreenSize, 0);
    Lids lids;
    const auto at = [&](float u) { return lids.at(int(Middle + u * IrisRadius)); };
    // Wide open, the resting iris is whole, with no shadow on it: nothing gives the eye away.
    lids.set({});
    assert(cut(lids, iris) == iris && lids.wide());
    const auto open = at(0.0f);
    // At rest the eye is half exposed, as in the picture it is measured from: the upper lid hides the upper third of
    // the iris, the lower one cuts a little off its bottom, and the eye is a low slit.
    lids.set({feel::UpperRest, feel::LowerRest});
    const auto rest = at(0.0f);
    const float top = (rest.upper / float(Lids::Sub) - Middle) / IrisRadius, bottom = (rest.lower / float(Lids::Sub) - Middle) / IrisRadius;
    std::printf("at rest the lids stand at %.2f and %.2f radii from the middle of the iris\n", top, bottom);
    assert(top > -0.45f && top < -0.33f && bottom > 0.70f && bottom < 0.82f && !lids.wide());
    // Both corners are on the round screen, a few pixels from its edge, and the outer one is the higher.
    const Outline& o = feel::Shape;
    for (const auto& [x, y] : {std::pair{o.inner_x, o.inner_y}, std::pair{o.outer_x, o.outer_y}}) {
        const float from_edge = Middle - std::hypot(x, y) * IrisRadius;
        assert(from_edge > 3.0f && from_edge < 12.0f);
    }
    assert(o.outer_y < o.inner_y - 0.5f);
    // Shut, no light is left, whatever the lower lid does. The upper lid does nearly all of the way, and the line on
    // which they meet is higher at the outer end.
    for (const float lower : {0.0f, feel::LowerRest, 1.0f}) {
        lids.set({1.0f, lower});
        assert(cut(lids, all) == night);
    }
    const auto shut = at(0.0f);
    assert(shut.upper - open.upper > 3 * (open.lower - shut.lower));
    assert(shut.upper > (Middle + 0.5f * IrisRadius) * Lids::Sub && at(1.9f).upper < at(-1.9f).upper);
    // The glare is lower still: its upper lid is nearly a straight slanted line that rises towards the outer side,
    // just above the pupil where it crosses the iris.
    lids.set({feel::UpperRest, feel::LowerRest, 1.0f});
    const float rise = float(at(-0.8f).upper - at(0.8f).upper) / Lids::Sub / (1.6f * IrisRadius);
    const float over = (at(0.0f).upper / float(Lids::Sub) - Middle) / IrisRadius;
    const float low  = float(at(0.0f).lower - at(0.0f).upper) / Lids::Sub / IrisRadius;
    std::printf("the glare: the upper lid rises by %.2f, crosses the iris %.2f radii above its middle, and the opening is %.2f radii high\n",
                rise, -over, low);
    assert(rise > 0.15f && rise < 0.30f && over > -0.3f && over < -0.1f && low > 0.6f && low < bottom - top - 0.2f);

    // What the shadow leaves of full light: the same in every pixel of it.
    lids.set({feel::UpperRest, feel::LowerRest});
    const uint16_t shaded = cut(lids, all)[int(Middle - 0.32f * IrisRadius) * ScreenSize + int(Middle)];
    std::printf("the shadow of the upper lid leaves %.0f %% of the light\n", 100.0f * brightness(shaded) / brightness(0xFFFF));
    assert(brightness(shaded) > 0.65f * brightness(0xFFFF) && brightness(shaded) < 0.85f * brightness(0xFFFF));
    float deepest = 0.0f;  // Of the shadow at rest, in pixels, and how deep it is near the corners.
    for (float u = feel::Shape.inner_x; u < feel::Shape.outer_x; u += 0.05f) deepest = std::max(deepest, (at(u).shade - at(u).upper) / 64.0f);
    const float inner = (at(feel::Shape.inner_x + 0.15f).shade - at(feel::Shape.inner_x + 0.15f).upper) / 64.0f;
    const float outer = (at(feel::Shape.outer_x - 0.15f).shade - at(feel::Shape.outer_x - 0.15f).upper) / 64.0f;
    std::printf("the shadow is %.1f pixels deep at most, and %.1f and %.1f near the corners\n", deepest, inner, outer);
    assert(deepest > 0.12f * IrisRadius && deepest < 0.3f * IrisRadius && inner < 0.5f * deepest && outer < 0.5f * deepest);

    // With a face, too, each pixel is as the lids say. A smile gives the lids another shape, and moves their corners:
    // what is asked below of an arc is asked of the lids without one.
    int faces = 0;
    for (const float upper : {feel::UpperRest, 0.7f, 0.95f}) {
        for (const auto& [smile, slant] : {std::pair{0.33f, 0.0f},
                                           {0.5f, 0.0f},
                                           {0.9f, 0.0f},
                                           {1.0f, 0.0f},
                                           {0.0f, -1.0f},
                                           {0.0f, 1.0f},
                                           {1.0f, 0.5f}}) {
            lids.set({upper, feel::LowerRest, 0.0f, 0.0f, smile, slant});
            const Picture seen = cut(lids, all);
            for (int y = 0; y < ScreenSize; ++y) {
                for (int x = 1; x < ScreenSize - 1; ++x) {
                    const uint16_t pixel = seen[y * ScreenSize + x], full = all[y * ScreenSize + x];
                    const auto e = lids.at(x), a = lids.at(x - 1), b = lids.at(x + 1);
                    const float soft =
                        1.5f + std::fabs(b.upper - a.upper) / 128.0f + std::fabs(b.lower - a.lower) / 128.0f;
                    const float inside = std::min(y + 0.5f - e.upper / 64.0f, e.lower / 64.0f - y - 0.5f);
                    const float lit    = y + 0.5f - e.shade / 64.0f;
                    if (inside < -soft && pixel != 0) ++faces;
                    if (inside > soft && lit > soft && pixel != full) ++faces;
                    if (inside > soft && lit < -soft && full != 0 && pixel != shaded) ++faces;
                    if (pixel != 0 && (x < lids.from(y) || x >= lids.to(y))) ++faces;
                }
            }
        }
    }
    std::printf("lids with a face: %d pixels are not as they say\n", faces);
    assert(faces == 0);

    int off = 0, poses = 0;
    float tightest = 1e9f;  // The radius of the tightest turn of a lid, in pixels.
    for (const float upper : {0.0f, feel::UpperRest, 0.3f, 0.7f, 0.95f}) {
        for (const float lower : {0.0f, feel::LowerRest, 0.8f}) {
            for (const float glare : {0.0f, 0.5f, 1.0f}) {
                for (const float down : {-0.3f, 0.0f, 0.35f}) {
                    lids.set({upper, lower, glare, down});
                    ++poses;
                    const Picture seen = cut(lids, all);
                    for (int y = 0; y < ScreenSize; ++y) {
                        const bool covered = lids.covers(y / EyeRaster::HalfRows * EyeRaster::HalfRows, EyeRaster::HalfRows);
                        for (int x = 1; x < ScreenSize - 1; ++x) {
                            const uint16_t pixel = seen[y * ScreenSize + x], full = all[y * ScreenSize + x];
                            if (covered) assert(pixel == 0);
                            // Light where the lids leave it, none where they are, and an edge of a pixel between.
                            // Under the upper lid lies its shadow: one flat darker tone down to its own edge, which
                            // is a pixel wide too, and all of the light below that.
                            const auto e = lids.at(x), a = lids.at(x - 1), b = lids.at(x + 1);
                            const float soft   = 1.5f + std::fabs(b.upper - a.upper) / 128.0f + std::fabs(b.lower - a.lower) / 128.0f;
                            const float below  = y + 0.5f - e.upper / 64.0f, above = e.lower / 64.0f - y - 0.5f;
                            const float inside = std::min(below, above);
                            const float lit    = y + 0.5f - e.shade / 64.0f;  // Below the edge of the shadow.
                            if (inside < -soft && pixel != 0) ++off;
                            if (inside > soft && lit > soft && pixel != full) ++off;
                            if (inside > soft && lit < -soft && full != 0 && pixel != shaded) ++off;
                            if (inside > soft && full != 0 && brightness(pixel) < brightness(shaded)) ++off;
                            // The shadow is a sickle between the lid and an arc of its own: never above the lid.
                            if (e.shade < e.upper) ++off;
                            // And the fill of the eye is told every pixel that has light.
                            if (pixel != 0 && (x < lids.from(y) || x >= lids.to(y))) ++off;
                        }
                    }
                    // The opening gets narrower towards both corners and ends there: never a straight shutter.
                    const auto height = [&](float u) { return (at(u).lower - at(u).upper) / 64.0f; };
                    assert(height(feel::Shape.inner_x - 0.03f) <= 0.0f && height(feel::Shape.outer_x + 0.03f) <= 0.0f);
                    if (upper < 0.9f) assert(height(feel::Shape.inner_x + 0.3f) < height(-0.9f) + 1.0f);
                    if (upper < 0.9f) assert(height(feel::Shape.outer_x - 0.3f) < height(0.7f) + 1.0f);
                    // Each lid is one arc from corner to corner: it bends one way only. No wave, and no corner: it
                    // turns nowhere more tightly than a circle of a good part of the iris would.
                    for (const bool upper_lid : {true, false}) {
                        int way = 0;
                        const auto row = [&](int x) { return (upper_lid ? lids.at(x).upper : lids.at(x).lower) / 64.0f; };
                        constexpr int Span = 12;
                        const int from = int(Middle + feel::Shape.inner_x * IrisRadius) + Span + 2;
                        const int to   = int(Middle + feel::Shape.outer_x * IrisRadius) - Span - 2;
                        for (int x = from; x < to; ++x) {
                            const float before = row(x) - row(x - Span), after = row(x + Span) - row(x);
                            const float turned = std::atan2(after, float(Span)) - std::atan2(before, float(Span));
                            const float length = 0.5f * (std::hypot(before, float(Span)) + std::hypot(after, float(Span)));
                            tightest           = std::min(tightest, length / std::max(std::fabs(turned), 1e-6f));
                            if (std::fabs(after - before) < 0.4f) continue;  // Straight: a third of a pixel over 24.
                            const int now = after > before ? 1 : -1;
                            assert(way == 0 || now == way);
                            way = now;
                        }
                    }
                }
            }
        }
    }
    std::printf("%d poses of the lids: %d pixels are not as the lids say, and the tightest turn of a lid has a radius of %.2f radii of the iris\n",
                poses, off, tightest / IrisRadius);
    assert(off == 0 && tightest > 0.25f * IrisRadius);
}

// A pose that leaves every edge where it stands, to the step of a pixel, leaves the lids as they are, and what is made
// from them. With any pose they are the lids that a new pair has with it.
void standing()
{
    const Picture all = light(Middle);
    Dice dice(11);
    Lids kept;
    Lids::Pose pose{feel::UpperRest, feel::LowerRest};
    int from = 0, to = ScreenSize;
    int stood = 0, moved = 0, drawn = 0;
    for (int i = 0; i < 4000; ++i) {
        // Steps of every size, from far less than a step of a pixel to a part of a blink: one lid, both, the glare
        // or the look. Now and then other columns, as before the first blink, or only another first or last one.
        const float size = std::pow(10.0f, dice.between(-8.0f, -1.0f));
        const float step = dice.next() % 2 != 0 ? size : -size;
        const uint32_t which = dice.next() % 5;
        if (which == 0 || which == 4) pose.upper = std::clamp(pose.upper + step, 0.0f, 1.0f);
        if (which == 1 || which == 4) pose.lower = std::clamp(pose.lower + step, 0.0f, 1.0f);
        if (which == 2) pose.glare = std::clamp(pose.glare + step, 0.0f, 1.0f);
        if (which == 3) pose.down = std::clamp(pose.down + step, -0.4f, 0.4f);
        if (dice.next() % 100 == 0) {
            from = dice.next() % 2 != 0 ? EyeRaster::irisFrom() : 0,
            to   = dice.next() % 2 != 0 ? EyeRaster::irisTo() : ScreenSize;
        }
        const uint32_t before = kept.made();
        kept.set(pose, from, to);
        (kept.made() != before ? moved : stood)++;
        Lids fresh;
        fresh.set(pose, from, to);
        assert(kept.first() == fresh.first() && kept.last() == fresh.last() && kept.wide() == fresh.wide());
        assert(kept.left() == fresh.left() && kept.right() == fresh.right());
        for (int x = from; x < to; ++x) {
            const Lids::Edges one = kept.at(x), other = fresh.at(x);
            assert(one.upper == other.upper && one.lower == other.lower && one.shade == other.shade);
            assert(kept.across(x).upper == fresh.across(x).upper && kept.across(x).lower == fresh.across(x).lower);
        }
        for (int y = kept.first(); y < kept.last(); ++y) assert(kept.from(y) == fresh.from(y) && kept.to(y) == fresh.to(y));
        // What they take away from a screen full of light, for some of them.
        if (i % 40 == 0) assert(cut(kept, all) == cut(fresh, all)), ++drawn;
    }
    std::printf("lids with %d poses: %d left them where they stood, %d moved them, and they were those of a new pair; %d drawn\n",
                stood + moved, stood, moved, drawn);
    assert(stood > 400 && moved > 400);
}

// The ball: where a point of the iris is seen, and what is seen at a place, are the same thing both ways. At rest it
// is the flat pattern, exactly.
void ball()
{
    Eyeball ball;
    ball.set({});
    float worst = 0.0f;
    for (float u = -2.4f; u <= 2.4f; u += 0.1f) {
        for (float v = -1.2f; v <= 1.2f; v += 0.1f) {
            const auto place = ball.project(u, v);
            assert(std::fabs(place.x - u) < 1e-4f && std::fabs(place.y - v) < 1e-4f);
            assert(std::fabs(ball.seen(u, v) - (u * u + v * v)) < 1e-4f * (1.0f + u * u + v * v));
        }
    }
    const Eyeball::Pose poses[] = {{0.5f, 0.0f},        {-0.85f, 0.0f},      {0.6f, 0.3f},
                                   {0.0f, -0.26f},      {0.0f, 0.0f, 0.03f}, {0.3f, 0.1f, 0.025f, 0.045f},
                                   {0.0f, 0.0f, 0.0f, 0.0f, 0.03f}, {-0.4f, 0.2f, 0.0f, -0.05f, 0.02f}};
    for (const Eyeball::Pose& pose : poses) {
        ball.set(pose);
        // The middle of the rim is seen where the eye looks.
        const auto middle = ball.project(0.0f, 0.0f);
        const float far = std::hypot(pose.x, pose.y);
        if (pose.press == 0.0f && pose.near == 0.0f && far > 0.0f) {
            // The bowl: its middle lies deeper, and is seen a little behind the look.
            const float along = (middle.x * pose.x + middle.y * pose.y) / far;
            assert(std::fabs(along - far * (1.0f - feel::BallBowl / feel::BallDeep)) < 1e-3f);
        }
        for (float u = -2.0f; u <= 2.0f; u += 0.05f) {
            for (float v = -1.2f; v <= 1.2f; v += 0.05f) {
                const auto place   = ball.project(u, v);
                const float square = u * u + v * v;
                worst = std::max(worst, std::fabs(ball.seen(place.x, place.y) - square) / (1.0f + square));
            }
        }
        // The iris is narrower along the look than across it, and the more so the further it looks.
        if (far > 0.0f && pose.press == 0.0f && pose.tight == 0.0f) {
            const float nx = pose.x / far, ny = pose.y / far;
            const auto front = ball.project(nx, ny), back = ball.project(-nx, -ny);
            const auto left = ball.project(-ny, nx), right = ball.project(ny, -nx);
            const float along = std::hypot(front.x - back.x, front.y - back.y), across = std::hypot(left.x - right.x, left.y - right.y);
            assert(std::fabs(across - 2.0f * (1.0f + pose.near)) < 1e-3f && along < across);
            assert(std::fabs(along / across - std::sqrt(1.0f - far * far / (feel::BallDeep * feel::BallDeep))) < 1e-3f);
        }
    }
    std::printf("the ball: there and back differs by at most %.5f\n", worst);
    assert(worst < 2e-4f);
}

// Where an eye looks: every point of the resting pattern is seen where the ball shows it, with every eye.
void looks()
{
    struct Case {
        int eye;
        float worst = 0.0f;
    };
    std::vector<Case> cases;
    for (int eye = 0; eye < int(designs().size()); ++eye) cases.push_back({eye});
    each_case(cases, [](Case& one) {
        PosedEye eye(one.eye);
        Picture still, seen;
        eye.draw({}, still, false);
        const std::vector<Eyeball::Pose> poses = {{0.85f, 0.0f},  {0.42f, 0.16f}, {0.0f, 0.3f},  {-0.5f, 0.2f}, {-0.85f, 0.0f},
                                                  {-0.4f, -0.15f}, {0.0f, -0.26f}, {0.6f, -0.2f}, {0.0f, 0.0f, 0.025f, 0.045f},
                                                  {0.3f, 0.1f, 0.0f, 0.0f, 0.03f}};
        for (const Eyeball::Pose& pose : poses) {
            eye.draw({.look = {pose.x, pose.y}, .press = pose.press, .near = pose.near, .tight = pose.tight}, seen, false);
            Eyeball ball;
            ball.set(pose);
            double sum = 0.0, light = 0.0;
            for (int y = 0; y < ScreenSize; ++y) {
                for (int x = 0; x < ScreenSize; ++x) {
                    const float u = (x + 0.5f - Middle) / IrisRadius, v = (y + 0.5f - Middle) / IrisRadius;
                    if (u * u + v * v > 0.9f * 0.9f) continue;  // Without the dark rim.
                    // Between the four pixels of the picture, where the ball shows this point.
                    const auto place = ball.project(u, v);
                    const float sx = Middle + place.x * IrisRadius - 0.5f, sy = Middle + place.y * IrisRadius - 0.5f;
                    const int px = int(std::floor(sx)), py = int(std::floor(sy));
                    float found = 0.0f;
                    for (int k = 0; k < 4; ++k) {
                        const int qx = px + (k & 1), qy = py + (k >> 1);
                        if (qx < 0 || qy < 0 || qx >= ScreenSize || qy >= ScreenSize) continue;
                        found += brightness(seen[qy * ScreenSize + qx]) * (k & 1 ? sx - px : px + 1 - sx) * (k >> 1 ? sy - py : py + 1 - sy);
                    }
                    const float expected = brightness(still[y * ScreenSize + x]);
                    sum += std::fabs(found - expected), light += expected;
                }
            }
            one.worst = std::max(one.worst, float(sum / light));
        }
        // Back in the middle it is the same picture again.
        eye.draw({}, seen, false);
        assert(seen == still);
    });
    float worst = 0.0f;
    for (const Case& one : cases) worst = std::max(worst, one.worst);
    std::printf("where the eye looks, the picture differs by at most %.1f %% of its light\n", 100.0f * worst);
    assert(worst < 0.07f);
}

// The rows of the picture follow the ball: the place in the pattern that a pixel gets is the one that the ball shows
// there, to a part of a pixel. Only in the very middle of the pupil, where all is one colour, it may be further off.
void curves()
{
    PosedEye eye(0);
    Picture picture;
    float worst = 0.0f, worst_inside = 0.0f;
    for (const Eyeball::Pose& pose : {Eyeball::Pose{0.85f, 0.0f}, {-0.85f, 0.0f}, {0.0f, -0.5f}, {0.0f, 0.48f}, {0.6f, -0.35f},
                                      {-0.6f, 0.34f}, {0.3f, 0.1f}, {0.03f, -0.01f}, {0.0f, 0.0f, 0.025f, 0.045f},
                                      {0.4f, 0.1f, 0.0f, 0.0f, 0.03f}, {0.001f, 0.0f}}) {
        eye.draw({.look = {pose.x, pose.y}, .press = pose.press, .near = pose.near, .tight = pose.tight}, picture, false);
        Eyeball ball;
        ball.set(pose);
        for (int y = 0; y < ScreenSize; ++y) {
            for (int x = 0; x < ScreenSize; ++x) {
                const float exact = ball.seen((x + 0.5f - Middle) / IrisRadius, (y + 0.5f - Middle) / IrisRadius);
                if (exact > 1.5f * 1.5f) continue;
                // Both as a distance from the middle of the pattern, in pixels.
                const float has = std::sqrt(std::max(eye.raster->seenAt(x, y), 0.0f)), is = std::sqrt(exact) * IrisRadius;
                const float off = std::fabs(has - is);
                if (is > 0.12f * IrisRadius) worst = std::max(worst, off);
                else worst_inside = std::max(worst_inside, off);
            }
        }
    }
    std::printf("the rows follow the ball to %.2f pixels, and to %.2f in the middle of the pupil\n", worst, worst_inside);
    assert(worst < 1.5f && worst_inside < 6.0f);
}

// The colours of the ball are those of the tables, at the place in the pattern that the row has for each pixel. A
// row asks whole blocks of pixels in one go, between the lids, where it may begin and end in the middle of a block:
// every pixel gets what it would get alone. Without shapes before the pattern, and before the lids draw anything.
void colours()
{
    constexpr int Near = Iris::NearRadius * Iris::NearRadius;
    // The row counts on from block to block, and seenAt() jumps to its pixel: they differ by less than this part of a
    // squared pixel, which shows where one place of the tables ends and the next begins.
    constexpr float Hair = 0.125f;
    int near = 0, far = 0, cut = 0;
    for (const char* const name : {"宇智波鼬", "长门 · 斑"}) {
        EyeDesign design = designs()[eye_named(name)];
        design.contours  = {};
        PosedEye eye(design);
        eye.bare = true;
        Picture picture;
        for (const Eyeball::Pose& pose : {Eyeball::Pose{0.85f, 0.0f}, {-0.85f, 0.0f}, {0.0f, -0.5f}, {0.0f, 0.48f},
                                          {0.6f, -0.35f}, {-0.6f, 0.34f}, {0.3f, 0.1f}, {0.03f, -0.01f}}) {
            eye.draw({.look = {pose.x, pose.y}, .upper = feel::UpperRest, .lower = feel::LowerRest, .white = 1.0f}, picture);
            Eyeball ball;
            ball.set(pose);
            for (int y = 0; y < ScreenSize; ++y) {
                const int from = eye.lids->from(y), to = eye.lids->to(y);
                bool last = false;  // The pixel before this one was looked at.
                for (int x = from; x <= to; ++x) {
                    // Well inside the rim, where seenAt() tells what the row counts with.
                    const float exact = ball.seen((x + 0.5f - Middle) / IrisRadius, (y + 0.5f - Middle) / IrisRadius);
                    const bool inside = x < to && exact < 0.9f * 0.9f;
                    cut += last && x == to;  // The lid ends the row in the middle of the iris.
                    last = inside;
                    if (!inside) continue;
                    const float seen  = eye.raster->seenAt(x, y);
                    const auto colour = [&](float square) {
                        const int distance = std::max(int(std::floor(square)), 0);
                        return eye.iris->base(y, x)[distance < Near ? distance >> Iris::NearShift
                                                                    : (distance >> Iris::FarShift) + Iris::FarOffset];
                    };
                    const uint16_t has = picture[y * ScreenSize + x];
                    if (has != colour(seen - Hair) && has != colour(seen + Hair)) {
                        std::printf("%s, look %.2f %.2f: the pixel %d, %d has not the colour of its place\n", name, pose.x,
                                    pose.y, x, y);
                        std::exit(1);
                    }
                    ++(seen < Near ? near : far);
                }
            }
        }
    }
    std::printf("the colours of %d pixels near the middle and %d further out are those of their places; "
                "%d rows end at a lid\n", near, far, cut);
    assert(near > 100000 && far > 50000 && cut > 100);
}

struct Colour {
    int r, g, b;
};
Colour colour(const Picture& picture, float u, float v)
{
    const int c = __builtin_bswap16(picture[int(Middle + v * IrisRadius) * ScreenSize + int(Middle + u * IrisRadius)]);
    return {(c >> 11) * 255 / 31, (c >> 5 & 63) * 255 / 63, (c & 31) * 255 / 31};
}

// The eye as a whole: light in the opening between the lids and nowhere else. A white that is one even tone, and
// rings instead of it with the last eyes.
void whole()
{
    constexpr Life::Pose Rest{.upper = feel::UpperRest, .lower = feel::LowerRest, .white = 1.0f};
    Picture picture, round;
    {
        PosedEye eye(eye_named("宇智波鼬"));
        // Before the white comes up, the lids only cut the round pattern.
        Life::Pose blink = Rest;
        blink.white      = 0.0f, blink.upper = 0.5f;
        eye.draw(blink, picture);
        for (int y = 0; y < ScreenSize; ++y)
            for (int x = 0; x < ScreenSize; ++x)
                if (std::hypot(x + 0.5f - Middle, y + 0.5f - Middle) > IrisRadius + 1.0f) assert(picture[y * ScreenSize + x] == 0);

        for (const Life::Look look : {Life::Look{0.0f, 0.0f}, Life::Look{0.7f, -0.05f}, Life::Look{-0.8f, 0.1f}}) {
            Life::Pose pose = Rest;
            pose.look = look, pose.follow = look.y;
            eye.draw(pose, picture);
            int lit = 0, beside = 0;
            for (int y = 0; y < ScreenSize; ++y) {
                for (int x = 1; x < ScreenSize - 1; ++x) {
                    const auto e = eye.lids->at(x);
                    const float inside = std::min(y + 0.5f - e.upper / 64.0f, e.lower / 64.0f - y - 0.5f);
                    const bool light   = picture[y * ScreenSize + x] != 0;
                    if (inside < -2.5f) assert(!light);  // Night outside the lids.
                    lit += light;
                    // All around the iris there is white, wherever the lids leave room.
                    const float d = std::hypot((x + 0.5f - Middle) / IrisRadius - look.x, (y + 0.5f - Middle) / IrisRadius - look.y);
                    if (inside > 3.0f && d > 1.1f && d < 1.4f) assert(light), ++beside;
                }
            }
            std::printf("looking %.1f: %d pixels lit, %d of them just beside the iris\n", look.x, lit, beside);
            assert(lit > 18000 && beside > 800);
        }
        // The white is painted like a cel: one cool tone everywhere, right up to the lids and to the corners, with no
        // pattern of thresholds in it and nothing of the red of the iris. So the outline of the eye is read from
        // corner to corner, in every look. In the shadow of the upper lid it is one darker tone, and no third.
        for (const Life::Look look : {Life::Look{0.0f, 0.0f}, Life::Look{0.85f, 0.0f}, Life::Look{-0.85f, 0.0f}, Life::Look{0.3f, -0.5f}}) {
            Life::Pose pose = Rest;
            pose.look = look, pose.follow = look.y;
            eye.draw(pose, picture);
            Eyeball ball;
            ball.set({look.x, look.y});
            int whites = 0, shades = 0, others = 0;
            uint16_t white = 0, shade = 0;
            for (int y = 0; y < ScreenSize; ++y) {
                for (int x = 1; x < ScreenSize - 1; ++x) {
                    const auto e = eye.lids->at(x), a = eye.lids->at(x - 1), b = eye.lids->at(x + 1);
                    const float soft   = 1.5f + std::fabs(b.upper - a.upper) / 128.0f + std::fabs(b.lower - a.lower) / 128.0f;
                    const float inside = std::min(y + 0.5f - e.upper / 64.0f, e.lower / 64.0f - y - 0.5f);
                    const float lit    = y + 0.5f - e.shade / 64.0f;  // Below the edge of the shadow.
                    if (inside <= soft || std::fabs(lit) <= soft) continue;
                    // Beyond the rim of the iris and its edge of a pixel.
                    const float far = std::sqrt(ball.seen((x + 0.5f - Middle) / IrisRadius, (y + 0.5f - Middle) / IrisRadius)) * IrisRadius;
                    if (far < IrisRadius + 2.5f) continue;
                    const uint16_t pixel = picture[y * ScreenSize + x];
                    uint16_t& tone       = lit > 0.0f ? white : shade;
                    if (tone == 0) tone = pixel;
                    ++(pixel != tone ? others : lit > 0.0f ? whites : shades);
                }
            }
            if (look.x == 0.0f) {
                const Colour tone = colour(picture, -2.0f, 0.42f);
                std::printf("the white is %d %d %d, in %d pixels at rest, and darker in %d more\n", tone.r, tone.g, tone.b, whites, shades);
                assert(tone.b >= tone.r && tone.r > 120 && tone.r < 215 && std::abs(tone.r - tone.g) < 15 && whites > 5000);
            }
            assert(others == 0 && whites > 2000 && shades > 500 && brightness(shade) < brightness(white) && shade != 0);
        }
        // Around the iris is one clean black line, a few pixels wide, between the red and the white: the same all
        // the way round, as far as the lids leave it.
        eye.draw(Rest, picture);
        int widest = 0, narrowest = ScreenSize, places = 0;
        for (float turn = 0.0f; turn < 6.28f; turn += 0.1f) {
            int black = 0;
            bool red = false, white = false, clean = true;
            for (float d = 0.88f; d < 1.15f; d += 0.25f / IrisRadius) {
                const Colour c = colour(picture, d * std::cos(turn), d * std::sin(turn));
                if (c.r > 100 && c.g < 60) red = true, clean = clean && black == 0;
                else if (c.g > 100) white = true;
                else if (c.r < 20 && c.g < 20) clean = clean && !white, ++black;
            }
            // Not where a lid or a black shape of the pattern is.
            if (!red || !white || !clean) continue;
            ++places;
            widest = std::max(widest, black), narrowest = std::min(narrowest, black);
        }
        std::printf("the black line around the iris is %.1f to %.1f pixels wide, at %d places\n", narrowest / 4.0f, widest / 4.0f, places);
        assert(places >= 8 && narrowest >= 12 && widest <= 24 && widest - narrowest <= 6);
        const Colour red = colour(picture, 0.55f, 0.55f);
        assert(red.r > 150 && red.g < 60);
    }
    {
        // The Rinnegan: no white. Its colour and its rings go on beyond the rim, from corner to corner, and they
        // turn with the ball.
        PosedEye eye(eye_named("长门 · 斑"));
        eye.draw({}, round, false);
        eye.draw(Rest, picture);
        const auto rings = [&](const Picture& from, float y, float look) {
            int count = 0;
            bool dark = false;
            for (float u = -1.8f; u <= 1.85f; u += 0.004f) {
                const Colour c = colour(from, u + look, y);
                const bool now = c.b < 80;
                if (now && !dark && std::fabs(u) > 1.02f && std::fabs(u) < 1.75f) ++count;
                dark = now;
            }
            return count;
        };
        const int beyond = rings(picture, 0.3f, 0.0f);
        std::printf("the Rinnegan as a whole eye: %d rings beyond the rim, at both sides together\n", beyond);
        assert(rings(round, 0.3f, 0.0f) <= 2 && beyond >= 4);
        const Colour violet = colour(picture, 1.3f, 0.35f);
        assert(violet.b > violet.r && violet.r > violet.g && violet.b > 110);
    }
}

// The whole screen: calm it blinks and becomes a whole eye, shaken it fights, and a finger ends both.
void screen()
{
    EyeScreen screen(3);
    Picture picture;
    uint32_t now = 1000;
    const auto next = [&](bool finger = false) {
        screen.touch(finger, 233, 60, now += 17);
        draw(screen, picture);
    };
    const auto light = [&] {
        double sum = 0.0;
        for (const uint16_t pixel : picture) sum += brightness(pixel);
        return sum;
    };
    // Light outside the iris, at its left and right.
    const auto white = [&] {
        double sum = 0.0;
        for (int y = 200; y < 266; ++y)
            for (int x = 0; x < ScreenSize; ++x)
                if (std::abs(x - ScreenSize / 2) > IrisRadius + 30) sum += brightness(picture[y * ScreenSize + x]);
        return sum;
    };
    // Light anywhere beyond the rim of the round pattern.
    const auto beyond = [&] {
        double sum = 0.0;
        for (int y = 0; y < ScreenSize; ++y)
            for (int x = 0; x < ScreenSize; ++x)
                if (std::hypot(x + 0.5f - Middle, y + 0.5f - Middle) > IrisRadius + 2.0f) sum += brightness(picture[y * ScreenSize + x]);
        return sum;
    };
    for (int i = 0; i < 100; ++i) next();
    assert(screen.idle() && white() == 0.0);
    const double pattern = light();
    double least = pattern;
    for (int i = 0; i < 400; ++i) next(), least = std::min(least, light());
    assert(least == 0.0);  // The first blink.
    assert(screen.life().awake() && white() > 0.0 && light() > 1.3 * pattern);  // A whole eye.
    screen.shake(0.8f);
    for (int i = 0; i < 100; ++i) next();
    assert(screen.life().fighting() && light() > 0.6 * pattern);
    // The finger, as soon as it slides: it is a hand on the eye, and soon only the pattern is there, whole and round.
    // The first two pictures of it might still be a tap.
    const auto slide = [&](int pictures) {
        for (int i = 0; i < pictures; ++i) {
            screen.touch(true, 233 + 8 * i, 60, now += 17);
            draw(screen, picture);
        }
    };
    slide(Quick + 4);
    assert(!screen.life().fighting() && screen.life().quiet() && white() == 0.0 && light() > 0.75 * pattern);
    screen.shake(0.0f);
    for (int i = 0; i < 200; ++i) next();
    assert(screen.idle() && screen.life().quiet());
    // A tap asks for the power. The eye that was only a pattern is a whole eye at once, and stares; then its pattern
    // turns by itself, once around, or is seen twice and goes together again, and lies as it lay; or the eye glows,
    // and is lighter for it than it ever is without. Not the same twice in a row. More taps in that time do nothing.
    const auto tap = [&] {
        for (int i = 0; i < 4; ++i) next(true);
    };
    const float lay = screen.figure().turned();
    constexpr float Whole = 6.2831853f;
    bool turns = false, parts = false, glows = false;
    for (int cast = 0; cast < 4; ++cast) {
        tap();
        for (int i = 0; i < 8; ++i) next();
        assert(screen.life().casting() && screen.life().awake());
        float turned = 0.0f, last = screen.figure().turned(), fastest = 0.0f, apart = 0.0f, glow = 0.0f;
        double plain = 0.0, lit = 0.0;  // The light of the picture without a glow, and with one.
        int pictures = 0, twice = 0;
        while (screen.life().casting()) {
            if (pictures % 20 < 4) next(true);
            else next();
            assert(screen.idle() && !screen.figure().changing());
            turned += std::remainder(screen.figure().turned() - last, Whole);
            last    = screen.figure().turned();
            fastest = std::max(fastest, std::fabs(screen.speed()));
            apart   = std::max(apart, screen.life().pose().split);
            // (Not the light of a negative: that is another matter.)
            if (screen.life().pose().negative.to > 0.0f) {
            } else if (screen.life().pose().glow == 0.0f) {
                plain = std::max(plain, light());
            } else {
                lit = std::max(lit, light());
            }
            // The halo of the brightest picture, around the lids: the screen draws what belongs to the pose.
            if (screen.life().pose().glow > glow && screen.life().pose().glow > 0.7f) {
                PosedEye posed(screen.current());
                Picture alone;
                posed.draw(screen.life().pose(), alone);
                long halo = 0;
                for (int x = 0; x < ScreenSize; ++x) {
                    const Lids::Edges edges = posed.lids->at(x);
                    for (int y = 0; y < ScreenSize; ++y) {
                        if ((y + 3) * Lids::Sub > edges.upper && (y - 2) * Lids::Sub < edges.lower) continue;
                        assert(picture[y * ScreenSize + x] == alone[y * ScreenSize + x]);
                        halo += alone[y * ScreenSize + x] != 0;
                    }
                }
                assert(halo > 10000);
            }
            glow = std::max(glow, screen.life().pose().glow);
            // Seen twice, the pattern is drawn twice, and only then when it lies still.
            if (screen.life().pose().split > 0.0f && screen.speed() == 0.0f) assert(screen.copies() == 2), ++twice;
            else if (screen.speed() == 0.0f) assert(screen.copies() == 1);
            // A whole eye, before anything turns. Its lids may just be shut, in the blink that ended the last time.
            if (pictures == 0) assert((white() > 0.0 || screen.life().pose().upper > 0.9f) && screen.speed() == 0.0f);
            assert(++pictures < 600);
        }
        std::printf("a tap: the pattern turns by %.4f and is seen twice for %d pictures, %.2f rad apart at most; it glows by "
                    "%.2f; %.2f s, %.1f rad/s at most\n", turned, twice, apart, glow, pictures * Refresh, fastest);
        assert((std::fabs(turned) < 1e-3f || std::fabs(std::fabs(turned) - Whole) < 1e-3f) && white() > 0.0);
        assert(std::fabs(std::remainder(screen.figure().turned() - lay, Whole)) < 1e-3f);
        assert(turned != 0.0f ? fastest > 3.0f : twice > 20 || glow > 0.7f);
        if (glow > 0.7f) assert(lit > 1.05 * plain);
        turns = turns || turned != 0.0f, parts = parts || twice > 0, glows = glows || glow > 0.0f;
        for (int i = 0; i < int(feel::CastAgain / Refresh) + 8; ++i) next();
        assert(!screen.life().casting());
    }
    assert(int(turns) + int(parts) + int(glows) >= 2);
    // Asked for its negative alone. While the whole picture is turned over the screen shows what the pose says, also
    // in the night around the lids: that is a grey now. Afterwards the night is black again.
    // The panel keeps what it was sent, and gets only the strips that the night asks for. It shows the picture all
    // the time. The whole screen is sent twice: when the night has turned grey, and when it is black again. In
    // between that grey is on the panel, and only the eye is sent.
    {
        assert(screen.cast(screen.life().effects().named("negative")));
        const int night = (ScreenSize / 2) * ScreenSize + 4;
        Panel panel;
        int whole = 0, all = 0, most = 0;
        for (int i = 0; i < 600 && (i < 8 || screen.life().casting()); ++i) {
            screen.touch(false, 233, 60, now += 17);
            panel.show(screen, picture);
            assert(panel.wrong(picture).empty());
            all += i > 0 && panel.sent == EyeRaster::Strips;  // The first picture finds a panel that shows anything.
            const Life::Pose pose = screen.life().pose();
            if (pose.negative.from != 0.0f || pose.negative.to != 1.0f) continue;
            if (whole++ != 0) {
                most = std::max(most, panel.sent);
                continue;
            }
            PosedEye posed(screen.current());
            Picture alone;
            posed.draw(pose, alone);
            long grey = 0;
            for (int x = 0; x < ScreenSize; ++x) {
                const Lids::Edges edges = posed.lids->at(x);
                for (int y = 0; y < ScreenSize; ++y) {
                    if ((y + 3) * Lids::Sub > edges.upper && (y - 2) * Lids::Sub < edges.lower) continue;
                    assert(picture[y * ScreenSize + x] == alone[y * ScreenSize + x]);
                    grey += alone[y * ScreenSize + x] != 0;
                }
            }
            assert(grey > 100000 && picture[night] != 0);
        }
        std::printf("the negative on the screen: the whole picture for %d pictures, which send %d strips at most\n", whole,
                    most);
        assert(whole > 8 && !screen.life().casting() && picture[night] == 0);
        assert(all == 2 && most > 0 && most <= EyeRaster::Strips * 2 / 3 && panel.seams == 0);
        // The panel in the pictures after it, and in all that follow here: nothing of the grey is left on it.
        const auto shown = [&](bool finger, int x) {
            screen.touch(finger, x, 60, now += 17);
            panel.show(screen, picture);
            assert(panel.wrong(picture).empty());
        };
        for (int i = 0; i < int(feel::CastAgain / Refresh) + 8; ++i) shown(false, 233), assert(picture[night] == 0);
        // A finger slides while the whole picture is turned over. The picture comes back in the pictures of the
        // quick end, the panel shows each of them, and then only the pattern is there, in a black night.
        assert(screen.cast(screen.life().effects().named("negative")));
        for (int i = 0; i < 200 && screen.life().pose().negative != Zone{0.0f, 1.0f}; ++i) shown(false, 233);
        for (int i = 0; i < 4; ++i) shown(false, 233);
        assert((screen.life().pose().negative == Zone{0.0f, 1.0f}) && picture[night] != 0);
        int back = 0;
        for (int i = 0; i < Quick + 4; ++i) {
            shown(true, 233 + 8 * i);
            back += picture[night] != 0;
        }
        std::printf("a finger on the negative: the night is grey for %d pictures more\n", back);
        assert(back <= 2 + Quick && screen.life().quiet() && !screen.life().casting() && picture[night] == 0);
        for (int i = 0; i < 200; ++i) shown(false, 233), assert(picture[night] == 0);
        assert(screen.idle() && panel.seams == 0);
    }
    // A finger that slides while the pattern turns by itself, or is seen twice: the same, and the pattern is one, and
    // goes with the finger.
    for (int cast = 0; cast < 2; ++cast) {
        tap();
        for (int i = 0; i < 8; ++i) next();
        assert(screen.life().casting());
        for (int i = 0; i < 120 && screen.speed() == 0.0f && screen.life().pose().split < 0.1f &&
                        screen.life().pose().glow < 0.3f; ++i) {
            next();
        }
        assert(screen.speed() != 0.0f || screen.copies() == 2 || screen.life().pose().glow >= 0.3f);
        slide(Quick + 4);
        assert(screen.life().quiet() && !screen.life().casting() && white() == 0.0 && !screen.idle());
        assert(screen.life().pose().split == 0.0f && beyond() == 0.0);
        for (int i = 0; i < 200; ++i) next();
        assert(screen.idle() && screen.speed() == 0.0f && screen.copies() == 1);
    }
    // And a finger that only rests on the eye. As long as it may be a tap, nothing ends; then it is a hand.
    tap();
    for (int i = 0; i < 8; ++i) next();
    assert(screen.life().casting());
    constexpr int Tap = Turntable::TapMs / 17;
    for (int i = 0; i < Tap - 1; ++i) next(true), assert(screen.idle() && screen.life().casting());
    for (int i = 0; i < Quick + 3; ++i) next(true);
    assert(screen.life().quiet() && white() == 0.0 && !screen.idle());
    for (int i = 0; i < 100; ++i) next();
    assert(screen.idle());
    // And a key in the middle of a fight.
    screen.shake(1.0f);
    for (int i = 0; i < 100; ++i) next();
    assert(screen.life().fighting() && white() > 0.0);
    screen.step(1);
    for (int i = 0; i < Quick + 2; ++i) next();
    assert(screen.life().quiet() && screen.figure().changing() && white() == 0.0);
    // A key while it is a whole eye, calm: the change turns fast at once. The white goes out at once, with less light
    // than it had in every picture, and as soon as only the pattern is left it is drawn from the table of the fast
    // spin, which is the only way that is quick enough.
    screen.shake(0.0f);
    for (int i = 0; i < 900; ++i) next();
    // Not in the middle of a blink: a lid that opens again shows more of the white while that goes out.
    for (int i = 0; i < 200 && screen.life().pose().upper > feel::UpperBored + 0.02f; ++i) next();
    assert(screen.life().awake() && !screen.life().fighting() && white() > 0.0);
    screen.step(1);
    const double lit = white();
    for (int i = 1; i <= Quick; ++i) {
        next();
        assert(white() < 0.85 * lit);
    }
    // Then it is night around the pattern at once, in every pixel: nothing of the white is left in the tables.
    assert(screen.life().quiet() && beyond() == 0.0);
    int tabled = 0;
    for (int i = 0; i < 4; ++i) {
        next();
        if (screen.speed() != 0.0f && screen.copies() == 0) ++tabled;
        assert(beyond() == 0.0);
    }
    assert(tabled >= 3 && screen.life().quiet());
}

}  // namespace

int main()
{
    std::printf("memory: the life %zu bytes, the lids %zu bytes, the iris %zu bytes, the screen without its parts %zu bytes\n",
                sizeof(Life), sizeof(Lids), sizeof(Iris), sizeof(EyeScreen));
    // The life may grow, but not without a word. An effect that is played from its description keeps what the dice
    // gave each of its keys: some 230 bytes, in the slow memory of the watch, where the life lies with its screen.
    assert(sizeof(Life) <= 1750 && sizeof(Lids) <= 8700);
    same_again();
    only_at_rest();
    calm();
    fights();
    input_wins();
    power();
    lids();
    standing();
    ball();
    looks();
    curves();
    colours();
    whole();
    screen();
    std::puts("ok");
}
