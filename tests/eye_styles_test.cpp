/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The styles of single eyes (styles/styles.h). Built for the watch as it comes, which has one style; for a pack
// whose eyes have a second style with the numbers of the first; and for one whose eyes have three styles
// (tests/packs, tools/eyes_preview/CMakeLists.txt). What must hold:
//
//   - The table of the fields of a style holds against the value: every byte of it is one field, and no other.
//   - Every style of the build is complete and in its ranges, and a file that says four things changes four.
//   - Each eye is drawn with its own style: its lids, its white, and its line around the iris. Lids that put on
//     another style are made anew.
//   - A key takes one eye to the next in every moment of a fight, a glare, a blink and a stare: no lid is ever drawn
//     with the numbers of the other eye, and the old pose only fades until the lids are gone.
//
//     eye_styles_test films
//     eye_styles_test films 1 3
//
// prints one line for each eye: a number for its pictures, and one for its life. With a second style of the same
// numbers they are those of the watch with one style: the test eye_styles_same compares the two. The second line is
// for the eye at place 1 and every third one from there, and their films end before a key brings the next eye: an eye
// of a pack with three styles is the eye of a pack whose only style is its own. The tests eye_styles_alike_* compare
// those.
#include "eye_pictures.h"
#include "eye_poses.h"
#include "eye_style_ranges.h"
#include <cinttypes>
#include <cmath>
#include <cstring>
#include <numeric>
#include <set>
#include <type_traits>

using namespace eyes;

namespace {

constexpr float Pi = 3.14159265f;
// The pictures of the test that steps: the eye is open after about 75 of them. The watch is shaken from one picture
// to another, which is a fight as soon as the eye is open, and a glare and a blink follow it; then a tap asks for
// the power, which is a stare. A key comes in every picture of a blink, which is short, in the first pictures of a
// fight, which is short if an eye opens slowly, and in every seventh of the rest: the test is to stay a short one.
constexpr int KeysApart = 7;
constexpr int KeysFight = 45, KeysWon = 130, KeysTap = 350, KeysLong = 500;
constexpr int FilmLong  = 330;  // Pictures of the film of an eye.

// The iris and the lids of a screen.
struct Parts {
    const Iris* iris = nullptr;
    const Lids* lids = nullptr;
};
Parts parts_of(const EyeScreen& screen)
{
    Parts parts;
    screen.parts([&](const char*, auto* part) {
        using Part = std::remove_cv_t<std::remove_pointer_t<decltype(part)>>;
        if constexpr (std::is_same_v<Part, Iris>) parts.iris = part;
        if constexpr (std::is_same_v<Part, Lids>) parts.lids = part;
    });
    need(parts.iris && parts.lids, "the screen names its iris and its lids among its parts");
    return parts;
}

const Style& style_of(int eye)
{
    return styles::of(designs()[eye]);
}

// A screen as the app runs it: the panel reports its finger before every picture, also when there is none.
struct Shown {
    EyeScreen screen;
    uint32_t now = 0;

    explicit Shown(int eye) : screen(eye) {}
    // A picture without drawing it: all that the screen works out before the first strip.
    void next(bool finger = false)
    {
        screen.touch(finger, 233, 233, now += 17);
        screen.update(Refresh);
        for (int half = 0; half < EyeScreen::Halves; ++half) screen.prepare(half);
        screen.finish();
    }
    void draw(Picture& picture)
    {
        screen.touch(false, 233, 233, now += 17);
        eyes::draw(screen, picture);
    }
};
constexpr int Tap = 4;  // Pictures with a finger that are a tap: it asks the eye for its power.

// A part as the engine has four of them, with nothing of its own.
struct Part {
    EYES_WEARS_A_STYLE
};

void table_holds()
{
    std::array<int, sizeof(Style)> fields{};
    std::set<std::string_view> names;
    int last = 0;
    for (const StyleField& field : StyleFields) {
        need(field.number > last, "the numbers of the fields of a style go up, and none is used twice");
        last = field.number;
        need(names.insert(field.name).second, std::string("one field of a style is called ") + field.name);
        need(field.place + field.size() <= int(sizeof(Style)), std::string(field.name) + " lies in the value");
        need(field.least <= field.greatest && field.text[0] != 0, std::string(field.name) + " has a range and a line of text");
        for (int byte = 0; byte < field.size(); ++byte) ++fields[field.place + byte];
    }
    // A colour is three bytes, and a flag is one. Up to the next four bytes there is a flag after them, or they are
    // empty, and then 0 in every style.
    for (const StyleField& field : StyleFields) {
        if (field.type != StyleField::Type::Colour && field.type != StyleField::Type::Flag) continue;
        for (int after = field.place + field.size(); after % 4 != 0 && fields[after] == 0; ++after) {
            ++fields[after];
            for (const Style& style : styles::All)
                need(reinterpret_cast<const char*>(&style)[after] == 0,
                     std::string("nothing lies behind ") + field.name);
        }
    }
    for (std::size_t byte = 0; byte < fields.size(); ++byte)
        need(fields[byte] == 1, "every byte of a style is one field of its table, and no other: byte " + std::to_string(byte) +
                                    " is " + std::to_string(fields[byte]));
    need(outside(Style{}).empty(), "the engine's own style is in the ranges of its table: " + outside(Style{}));
    // A build with one style has its numbers as constants: no part holds anything for them.
    if (styles::Beside == 0 && !styles::Live)
        need(std::is_empty_v<Part>, "with one style in the build a part holds nothing for it");
}

void styles_are_complete()
{
    need(int(styles::All.size()) == 1 + styles::Beside && styles::Eyes == int(designs().size()),
         "the build has the style of the pack and those that the pack names beside it, and knows that of every eye");
    for (const Style& style : styles::All) need(outside(style).empty(), "every style of the build is in its ranges: " + outside(style));
    for (int eye = 0; eye < styles::Eyes; ++eye)
        need(&styles::built(designs()[eye]) == &styles::All[styles::Worn_by.of[eye]] &&
                 (styles::Live || &style_of(eye) == &styles::built(designs()[eye])),
             "an eye has the style that the pack gives it");
    const EyeDesign stranger = designs().front();
    need(&styles::of(stranger) == &styles::All[0], "an eye that is not one of the pack has the style of the pack");
#ifdef EYES_STYLES_OF_THE_TEST
    // The three styles of tests/packs/three_styles: the second has other lids, and the third says four things only.
    need(styles::Beside == 2, "the pack of the test names two styles beside its own");
    const Style &pack = styles::All[0], &second = styles::All[1], &bright = styles::All[2];
    need(std::memcmp(&second.shape, &pack.shape, sizeof(Outline)) != 0 && second.look_up != pack.look_up,
         "the second style has its own lids, and looks as far as it says");
    const Style own{};
    need(std::memcmp(&pack.shape, &own.shape, sizeof(Outline)) != 0 && pack.look_up != own.look_up,
         "the style of the pack of the test is not the engine's own: what a style leaves out is seen to be the pack's");
    for (const StyleField& field : StyleFields) {
        const bool same = std::memcmp(reinterpret_cast<const char*>(&bright) + field.place,
                                      reinterpret_cast<const char*>(&pack) + field.place, field.size()) == 0;
        const std::string_view name = field.name;
        const bool said             = name == "white" || name == "rim_line" || name == "press_most" || name == "ball_deep";
        need(same != said, std::string("a style that says four things has those four, and all else of its pack: ") + field.name);
    }
    need(bright.white.r == 248 && bright.rim_line == 0.0f && bright.press_most == 0.060f && bright.ball_deep == 1.75f,
         "a style has what its file says");
#endif
}

// A pixel of the panel as the three numbers of a colour that the panel has.
Rgb colour(uint16_t swapped)
{
    const int c = __builtin_bswap16(swapped);
    return {uint8_t((c >> 11) << 3), uint8_t((c >> 5 & 63) << 2), uint8_t((c & 31) << 3)};
}

// Those of 192 points around the iris that lie in the opening of the lids, at this distance from its rim in pixels.
// Beyond the opening there may be a line along the lids and a skin, and at its edges a mix. There are so many points,
// as the lids of a narrow eye at rest leave little of the rim free.
std::vector<uint16_t> open_around(const Picture& picture, const Lids& lids, float from_rim)
{
    // An eye with a size of its own has its rim where its style says, and a tall iris is that much higher than wide:
    // the whole eye, with all of its white (engine/model/sized.h).
    const float radius = styles::iris_radius(lids.style()) + from_rim;
    const float high   = radius * (1.0f + styles::taller(lids.style()));
    std::vector<uint16_t> open;
    for (int i = 0; i < 192; ++i) {
        const float angle = 2.0f * Pi * float(i) / 192.0f;
        const int x = int(Radius + radius * std::cos(angle)), y = int(Radius + high * std::sin(angle));
        const Lids::Edges lid     = lids.at(x);
        const Lids::Across across = lids.across(x);
        const int up = SoftRows[std::max(across.upper, 1)], down = SoftRows[std::max(across.lower, 1)];
        if ((y - up) * Lids::Sub >= lid.upper && (y + 1 + down) * Lids::Sub <= lid.lower)
            open.push_back(picture[y * ScreenSize + x]);
    }
    return open;
}
int lit(const std::vector<uint16_t>& pixels)
{
    return int(std::count_if(pixels.begin(), pixels.end(), [](uint16_t pixel) { return brightness(pixel) > 0; }));
}

// Whether there is a white around the iris of an eye. Without one its rings go on to the corners.
bool has_white(int eye)
{
    return designs()[eye].white;
}

// Each eye, resting as a whole eye: it has the lids of its style, and in the picture its white and its line.
void each_eye_has_its_style()
{
    Picture picture(ScreenSize * ScreenSize);
    std::set<const Style*> seen;
    // One eye of each style is enough. An eye without a white comes last, for a style that no other eye has, and only its
    // lids are looked at.
    std::vector<int> order(designs().size());
    std::iota(order.begin(), order.end(), 0);
    std::stable_partition(order.begin(), order.end(), has_white);
    for (const int eye : order) {
        const Style& style = style_of(eye);
        if (!style.whole_eye || !seen.insert(&style).second) continue;
        Shown shown(eye);
        EyeScreen& screen = shown.screen;
        const Parts parts = parts_of(screen);
        // A fight lights the eye at once: no need to wait for its first blink.
        for (int i = 0; i < 80; ++i) shown.next();
        screen.shake(1.0f);
        for (int i = 0; i < 30; ++i) shown.next();
        screen.shake(0.0f);
        // Until it looks at you again with its lids at rest, and all of its white is there. An eye that looks about a
        // lot takes a while for that, and one that shaking does not move first waits for its blink. Some never hold their
        // look quite still: it is on you when it is less than half a pixel aside.
        const auto none = [](float part) { return std::fabs(part) < 0.001f; };
        constexpr int Longest = 3000;
        int waited            = 0;
        for (; waited < Longest; ++waited) {
            const Pose pose = screen.life().pose();
            if (pose.white >= 1.0f && std::hypot(pose.look.x, pose.look.y) * Radius < 0.5f && pose.upper < 0.5f &&
                none(pose.glare) && none(pose.glow) && none(pose.near))
                break;
            shown.next();
        }
        need(waited < Longest, "after a fight the eye looks at you again, as a whole eye");
        shown.draw(picture);
        const std::string name = design_file(eye);
        need(&screen.life().style() == &style && &parts.lids->style() == &style && &parts.iris->style() == &style,
             "the life, the lids and the iris of " + name + " wear its style");
        // The lids stand where lids of this style stand in this pose: another style has them elsewhere.
        const Pose pose = screen.life().pose();
        auto lids       = make_slow<Lids>();
        lids->wear(designs()[eye]);
        // And as large as the eye of this style is, which has all of its size here.
        Lids::Pose posed{pose.upper, pose.lower, pose.glare, pose.follow, pose.smile, pose.slant};
        enlarge(posed, styles::larger(style) * pose.sized);
        lids->set(posed);
        for (int x = 0; x < ScreenSize; x += 7) {
            need(lids->at(x).upper == parts.lids->at(x).upper && lids->at(x).lower == parts.lids->at(x).lower &&
                     lids->at(x).shade == parts.lids->at(x).shade,
                 "the lids of " + name + " stand where its style puts them");
        }
        if (!has_white(eye)) continue;
        // Beside the iris, between the lids, the white of the style. The shadow of the upper lid may lie on a part of
        // it: the lightest point is the white itself.
        const float line = style.rim_line * Radius;
        Rgb white{};
        const auto beside = open_around(picture, *parts.lids, 8.0f);
        for (const uint16_t pixel : beside) {
            const Rgb here = colour(pixel);
            if (here.r + here.g + here.b > white.r + white.g + white.b) white = here;
        }
        need(beside.size() >= 3, "between its lids " + name + " has a white beside its iris that this test can look at");
        need(white.r == style.white.r && white.g == style.white.g && white.b == style.white.b,
             name + " has the white of its style, and not " + std::to_string(white.r) + " " + std::to_string(white.g) + " " +
                 std::to_string(white.b));
        // The black line around the iris is as wide as the style says: in its middle all is dark that the lids leave
        // open. Without a line the iris is lit up to its rim.
        const auto rim = open_around(picture, *parts.lids, line == 0.0f ? -2.0f : -0.5f * line);
        // An eye that rests at a slit, open by less than half of its iris, shows only a little of it at both sides.
        const auto middle = parts.lids->at(ScreenSize / 2);
        const bool slit   = middle.lower - middle.upper < Radius * feel::Size * Lids::Sub;
        need(rim.size() >= (slit ? 4 : 12),
             "between its lids " + name + " has a rim of its iris that this test can look at");
        if (line >= 3.0f) need(lit(rim) == 0, name + " has the black line of its style around its iris");
        if (line == 0.0f) need(lit(rim) >= 8, name + " has no black line around its iris: its style has none");
    }
    // A build that is given its styles while it runs has other ones than those of its pack: they are as many as it is
    // given. A pack whose eyes all have a style of their own has one that nobody wears.
    const auto& worn  = styles::Worn_by.of;
    const bool nobody = styles::Beside > 0 && std::count(worn.begin(), worn.begin() + designs().size(), 0) == 0;
    const auto whole =
        std::count_if(styles::All.begin() + nobody, styles::All.end(), [](const Style& one) { return one.whole_eye; });
    need(styles::Live ? !seen.empty() : int(seen.size()) == int(whole),
         "every style of the pack that shows the whole eye has an eye that this test can look at");
}

// A key in the middle of everything that an eye does: in every picture of a fight, of the glare and the blink after
// it, and of a stare, the next eye comes, which has another style.
void lids_are_never_of_the_other_eye()
{
    const int count = int(designs().size());
    // From an eye to the next one, and back: the first pairs of neighbours that have two styles.
    struct Key {
        int from, by;
    };
    std::vector<Key> keys;
    for (int eye = 0; eye < count && keys.size() < 6; ++eye) {
        if (&style_of(eye) == &style_of((eye + 1) % count)) continue;
        keys.push_back({eye, 1});
        keys.push_back({(eye + 1) % count, -1});
    }
    if (styles::Beside == 0 && keys.empty()) return;  // Nothing to mix up.
    need(!keys.empty(), "the pack of this test has two eyes with two styles next to each other");
    // The stare comes a trace below 0 when it ends. Such a number fades if it comes back towards 0 from its own side.
    const auto fades = [](float now, float last) {
        return now >= std::fmin(last, 0.0f) - 1e-6f && now <= std::fmax(last, 0.0f) + 1e-6f;
    };
    // What the eye does, picture by picture: it opens, fights, wins with a glare and a blink, and stares.
    const auto live = [&](Shown& shown, int picture) {
        if (picture == KeysFight) shown.screen.shake(1.0f);
        if (picture == KeysWon) shown.screen.shake(0.0f);
        shown.next(picture >= KeysTap && picture < KeysTap + Tap);
    };
    // In which pictures an eye blinks, if no key comes. And of the eyes here, how many fight, glare and stare: these
    // are traits.
    std::vector<std::vector<bool>> blinking(count);
    std::vector<int> fight(count, KeysLong);  // The picture in which the fight of an eye begins.
    int eyes = 0, fighters = 0, glarers = 0, starers = 0;
    for (const Key& key : keys) {
        if (!blinking[key.from].empty()) continue;
        Shown shown(key.from);
        bool fought = false, glared = false, stared = false;
        for (int picture = 0; picture < KeysLong; ++picture) {
            blinking[key.from].push_back(shown.screen.life().pose().press > 0.0f);
            live(shown, picture);
            if (!fought && shown.screen.life().fighting()) fight[key.from] = picture + 1;
            fought |= shown.screen.life().fighting(), glared |= shown.screen.life().pose().glare > 0.5f;
            stared |= shown.screen.life().pose().near != 0.0f || shown.screen.life().pose().tight != 0.0f;
        }
        ++eyes, fighters += fought, glarers += glared, starers += stared;
    }
    int with_lids = 0, blinks = 0, glares = 0, stares = 0, fights = 0, pressed = 0, runs = 0;
    // The pairs of eyes take turns.
    for (int at = 0; at < KeysLong; ++at) {
        const Key key = keys[at % keys.size()];
        bool blink    = false;
        for (int near = std::max(at - 2, 0); near <= std::min(at + 2, KeysLong - 1); ++near) blink = blink || blinking[key.from][near];
        // As many pictures as there are pairs: each pair has its turn in one of them.
        const bool begins = at >= fight[key.from] && at < fight[key.from] + int(keys.size());
        if (!blink && !begins && at % KeysApart != 0) continue;
        const int to     = ((key.from + key.by) % count + count) % count;
        const Style &old = style_of(key.from), &young = style_of(to);
        Shown shown(key.from);
        EyeScreen& screen = shown.screen;
        const Parts parts = parts_of(screen);
        for (int picture = 0; picture < at; ++picture) live(shown, picture);
        const Pose before = screen.life().pose();
        const bool lidded = !screen.life().quiet();
        // The screen puts on what it wears with its first picture.
        need(
            at == 0 || (&parts.lids->style() == &old && &parts.iris->style() == &old && &screen.life().style() == &old),
            "before the key all is of the eye that is shown");
        ++runs, with_lids += lidded;
        // A stare is an iris that has come nearer, gone back, or drawn tight.
        stares += before.near != 0.0f || before.tight != 0.0f;
        blinks += before.press > 0.0f, glares += before.glare > 0.5f;
        fights += screen.life().fighting(), pressed += before.press > 0.0f && old.press_most != young.press_most;
        screen.shake(0.0f);
        screen.step(key.by);
        // The old pose fades, and nothing in it grows. Then comes a picture without lids, and from there on the lids
        // are those of the next eye.
        Pose last        = before;
        bool gone        = !lidded;
        const int within = int(feel::QuickEnd / Refresh) + 2;
        for (int picture = 0; picture < within + 12; ++picture) {
            shown.next();
            const Pose pose  = screen.life().pose();
            const bool quiet = screen.life().quiet();
            need(&screen.life().style() == &young, "the life has the style of its eye from the picture of the key on");
            if (!gone) {
                need(pose.upper <= last.upper + 1e-6f && pose.lower <= last.lower + 1e-6f && pose.white <= last.white + 1e-6f &&
                         pose.glare <= last.glare + 1e-6f && pose.press <= last.press + 1e-6f && fades(pose.near, last.near),
                     "after a key the pose of the last eye only fades, with its own numbers, until the lids are gone");
                need(quiet || &parts.lids->style() == &old, "lids that fade are those of the eye that they belong to");
                need(quiet || picture < within, "after a key the lids are gone within feel::QuickEnd");
                last = pose;
                gone = quiet;
            }
            if (gone) {
                need(&parts.iris->style() == &young && &parts.lids->style() == &young,
                     "from the first picture without lids on the drawing has the style of the eye that is shown");
            }
        }
        need(gone, "after a key there is a picture without lids");
    }
    // An eye may have a character that does not blink here: then no key can come in a blink.
    const bool blink = std::any_of(blinking.begin(), blinking.end(), [](const std::vector<bool>& one) {
        return std::find(one.begin(), one.end(), true) != one.end();
    });
    // Of what every eye here does, a good number; of what is the trait of some of them, one.
    const auto enough = [&](int keys_in, int with_it, int many) {
        return keys_in >= (with_it == eyes ? many : std::min(with_it, 1));
    };
    need(with_lids > runs / 2 && (blinks >= 6 || !blink) && enough(glares, glarers, 12) && enough(stares, starers, 5) &&
             enough(fights, fighters, 5),
         "the keys of this test come in a fight, a glare, a blink and a stare: " + std::to_string(fights) + " " +
             std::to_string(glares) + " " + std::to_string(blinks) + " " + std::to_string(stares) + " of " +
             std::to_string(runs));
#ifdef EYES_STYLES_OF_THE_TEST
    need(pressed >= 1, "a key of this test comes in a blink, between two eyes whose balls a shut lid presses differently");
#endif
    std::printf("eye_styles_test: %d keys, %d of them with lids, %d in a fight, %d in a glare, %d in a blink, %d in a stare\n", runs,
                with_lids, fights, glares, blinks, stares);
}

// Lids that stand in a pose, and then put on a style with another outline: they are made anew for the same pose, and
// stand where lids stand that never had another style.
void lids_are_made_anew()
{
    const int count = int(designs().size());
    for (int eye = 0; eye < count; ++eye) {
        const int other = (eye + 1) % count;
        if (std::memcmp(&style_of(eye).shape, &style_of(other).shape, sizeof(Outline)) == 0) continue;
        const Lids::Pose pose{style_of(other).upper_rest, style_of(other).lower_rest, 0.0f, 0.0f};
        auto lids = make_slow<Lids>(), fresh = make_slow<Lids>();
        lids->wear(designs()[eye]);
        lids->set(pose);
        lids->wear(designs()[other]);
        lids->set(pose);
        fresh->wear(designs()[other]);
        fresh->set(pose);
        bool moved = false;
        for (int x = 0; x < ScreenSize; x += 5) {
            need(lids->at(x).upper == fresh->at(x).upper && lids->at(x).lower == fresh->at(x).lower && lids->at(x).shade == fresh->at(x).shade,
                 "lids that put on another style are made anew, also for the pose in which they stand");
        }
        lids->wear(designs()[eye]);
        lids->set(pose);
        for (int x = 0; x < ScreenSize; x += 5) moved = moved || lids->at(x).upper != fresh->at(x).upper;
        need(moved, "two styles with two outlines have their lids in two places");
        return;
    }
}

// A number for many bytes: another one if a single bit differs.
struct Sum {
    uint64_t value = 1469598103934665603ull;
    void add(const void* bytes, std::size_t count)
    {
        const auto* from = static_cast<const unsigned char*>(bytes);
        for (std::size_t i = 0; i < count; ++i) value = (value ^ from[i]) * 1099511628211ull;
    }
    template <typename Number>
    void add(Number number)
    {
        add(&number, sizeof(number));
    }
};
void add(Sum& sum, const Pose& pose)
{
    for (const float number : {pose.look.x, pose.look.y, pose.upper, pose.lower, pose.glare, pose.follow, pose.white, float(pose.press),
                               pose.near, pose.tight, pose.split, pose.turn, pose.glow, pose.negative.from, pose.negative.to,
                               pose.blood.from, pose.blood.to})
        sum.add(number);
}

// The pictures and the life of eyes, as numbers: of the eye at the place first, and of every one so many places on.
// With a key the film of an eye ends as the next eye comes.
void films(int first, int every, bool key)
{
    Picture picture(ScreenSize * ScreenSize);
    for (int eye = first; eye < int(designs().size()); eye += every) {
        // The film: the eye opens, fights, glares and blinks. Every third picture is drawn.
        Shown shown(eye);
        Sum pictures;
        for (int i = 0; i < FilmLong; ++i) {
            if (i == 70) shown.screen.shake(1.0f);
            if (i == 110) shown.screen.shake(0.0f);
            if (key && i == FilmLong - 40) shown.screen.step(1);
            if (i % 3 == 0) {
                shown.draw(picture);
                pictures.add(picture.data(), picture.size() * sizeof(picture[0]));
            } else {
                shown.next();
            }
        }
        // A picture that the film has not: the eye looks into a corner under its lids before its white is there.
        // Then the lids are made only for the columns in which the ball shows the iris.
        PosedEye posed(eye);
        Pose aside;
        aside.look  = {style_of(eye).look_wide, 0.0f};
        aside.upper = style_of(eye).upper_rest, aside.lower = style_of(eye).lower_rest;
        posed.draw(aside, picture);
        pictures.add(picture.data(), picture.size() * sizeof(picture[0]));
        // The life alone, for two minutes: it rests, is shaken now and then, and is asked for its power.
        Life life;
        life.be(designs()[eye]);
        Sum lived;
        for (int i = 0; i < 7200; ++i) {
            if (i % 1500 == 900) life.cast();
            life.update(Refresh, true, i % 2000 >= 1700 && i % 2000 < 1790 ? 1.0f : 0.0f);
            add(lived, life.pose());
        }
        std::printf("%-18s pictures %016" PRIx64 "  life %016" PRIx64 "\n", design_file(eye), pictures.value, lived.value);
    }
}

// On a sheet of poses each eye has the lids of its own style, and looks no further than its style and its character let
// it: what a maker judges there is what the watch shows.
void poses_are_those_of_the_eye()
{
    for (int eye = 0; eye < int(designs().size()); ++eye) {
        const EyeDesign& design = designs()[eye];
        const Style& style      = styles::of(design);
        const std::string whose = std::string(", ") + design.name;
        const auto all          = poses_of(design);
        const auto shown        = [&](std::string_view what) {
            const auto it = std::find_if(all.begin(), all.end(), [&](const auto& pose) { return pose.first == what; });
            need(it != all.end(), "a sheet has the picture \"" + std::string(what) + "\"");
            return it->second;
        };
        const auto lids = [&](std::string_view what, float upper, float lower) {
            const Pose pose = shown(what);
            need(pose.upper == upper && pose.lower == lower, "the lids are those of its style: " + std::string(what) + whose);
        };
        lids("at rest", style.upper_rest, style.lower_rest);
        lids("alert", style.upper_alert, style.lower_alert);
        lids("bored", style.upper_bored, style.lower_bored);
        lids("the stare", style.upper_wide, style.lower_wide);
        const float side = style.look_wide * characters::of(design).side_to;
        for (const auto& [what, pose] : all) {
            const bool fights = std::string_view(what).starts_with("the fight");
            const float up = fights ? style.fight_up : style.look_up, down = fights ? style.fight_down : style.look_down;
            need(std::fabs(pose.look.x) <= (fights ? style.look_wide : side) && pose.look.y >= -up && pose.look.y <= down,
                 "it looks no further than its style and its character let it: " + std::string(what) + whose);
        }
        need(shown("the fight, far right").look.x == style.look_wide, "in a fight it looks as far as it goes" + whose);
    }
}

}  // namespace

int main(int count, char** arguments)
{
    if (count >= 2 && std::string_view(arguments[1]) == "films") {
        if (count == 4) {
            films(std::atoi(arguments[2]), std::max(std::atoi(arguments[3]), 1), false);
        } else {
            films(0, 1, true);
        }
        return 0;
    }
    table_holds();
    styles_are_complete();
    each_eye_has_its_style();
    poses_are_those_of_the_eye();
    lids_are_made_anew();
    lids_are_never_of_the_other_eye();
    std::printf("eye_styles_test: %d styles for %d eyes\n", 1 + styles::Beside, int(designs().size()));
    return 0;
}
