/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_api.h"
#include "engine.h"
#include "own_character.h"
#include "own_eyes.h"
#include "own_style.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <memory>
#include <numbers>
#include <string>
#include <vector>

namespace {

using namespace eyes;

constexpr int Pixels = ScreenSize * ScreenSize;

// Puts the strips of a screen together, as the panel of the watch does.
void draw(EyeScreen& screen, std::vector<uint16_t>& picture)
{
    static std::vector<uint16_t> strip(ScreenSize * EyeRaster::StripRows);
    picture.assign(Pixels, 0);
    for (int number = 0; number < EyeRaster::Strips; ++number) {
        const int left = EyeScreen::border(number), width = ScreenSize - 2 * left, top = number * EyeRaster::StripRows;
        for (int half = 0; half < EyeScreen::Halves; ++half) screen.draw(number, half, strip.data());
        for (int row = 0; row < std::min(EyeRaster::StripRows, ScreenSize - top); ++row)
            std::copy_n(&strip[row * width], width, &picture[(top + row) * ScreenSize + left]);
    }
}

void pose(EyeScreen& screen, float seconds)
{
    screen.update(seconds);
    for (int half = 0; half < EyeScreen::Halves; ++half) screen.prepare(half);
    screen.finish();
}

// The first picture of an eye: it turns in from the one before it in the table. For an eye of the pack that is one of the
// pack, and in a pack with one eye the same eye, as on the watch.
void open(EyeScreen& screen, float seconds)
{
    own::only_pack(screen.current() < own::pack_size());
    own::meet(screen.current(), screen.current());
    pose(screen, seconds);
    own::only_pack(false);
}

const uint8_t* rgba(const std::vector<uint16_t>& picture)
{
    static std::vector<uint8_t> colours(Pixels * 4);
    uint8_t* to = colours.data();
    for (const uint16_t pixel : picture) {
        const unsigned c = __builtin_bswap16(pixel), r = c >> 11, g = c >> 5 & 63, b = c & 31;
        *to++ = uint8_t(r << 3 | r >> 2), *to++ = uint8_t(g << 2 | g >> 4), *to++ = uint8_t(b << 3 | b >> 2);
        *to++ = 255;
    }
    return colours.data();
}

/**
 * @brief A hand that shakes the watch: what the sensor of the watch would say, and what the app makes of it.
 */
class Hand {
public:
    void shake(float force)
    {
        _force = force;
    }
    void feel(const Shaking::Motion& motion)
    {
        _felt = motion;
    }
    // How hard the watch is shaken, as the app asks for every picture: in use, it does not count.
    float strength(float seconds, bool in_use)
    {
        constexpr float Strokes = 4.0f;  // So many times to and fro in a second.
        _time = _force > 0.0f ? _time + seconds : 0.0f;
        Shaking::Motion motion = _felt;
        if (_force > 0.0f)
            motion = {{_force * std::sin(2.0f * std::numbers::pi_v<float> * Strokes * _time), 0.0f, 1.0f}, {}};
        _sensor.update(seconds, motion, in_use);
        return _strength = _sensor.strength();
    }
    float strength() const
    {
        return _strength;
    }

private:
    Shaking _sensor;
    Shaking::Motion _felt{{0.0f, 0.0f, 1.0f}, {}};  // At rest there is the weight alone.
    float _force = 0.0f, _time = 0.0f, _strength = 0.0f;
};

std::unique_ptr<EyeScreen> screen;
std::vector<uint16_t> picture(Pixels);
Hand hand;
bool touched = false;
bool opens   = false;  // Its first picture is still to come.

}  // namespace

int eye_size()
{
    return ScreenSize;
}
float eye_iris()
{
    return pattern_size();
}
int eye_count()
{
    return own::pack_size();
}
int eye_first()
{
    return own::pack_first();
}
const char* eye_name(int eye)
{
    return design_file(eye);
}

void eye_open(int eye, uint32_t seed)
{
    screen  = std::make_unique<EyeScreen>(eye, seed);
    hand    = {};
    touched = false;
    opens   = true;
}
void eye_close()
{
    screen = nullptr;
}
int eye_current()
{
    return screen->current();
}
void eye_step(int eyes)
{
    const int count = own::pack_size();
    if (eyes != 0) eye_go(((screen->current() + eyes) % count + count) % count, eyes);
}
void eye_go(int eye, int direction)
{
    // The table goes on behind the pack: round its end only the way there differs, and not what is shown. To the same
    // eye it is once around, as the key of a watch with one eye shows its change too.
    const int count = int(designs().size()), way = ((eye - screen->current()) % count + count) % count;
    own::meet(screen->current(), eye);
    screen->step(direction > 0 ? (way != 0 ? way : count) : way - count);
}
int eye_formed()
{
    return screen->figure().formed();
}
void eye_touch(int down, int x, int y, uint32_t now)
{
    touched = down != 0;
    screen->touch(touched, x, y, now);
}
void eye_shake(float force)
{
    hand.shake(force);
}
void eye_feel(float x, float y, float z, float turn_x, float turn_y, float turn_z)
{
    hand.feel({{x, y, z}, {turn_x, turn_y, turn_z}});
}
float eye_shaken()
{
    return hand.strength();
}

int eye_on_finger()
{
    const Habits& habits = characters::of(designs()[screen->current()]);
    if (habits.turns) return 0;
    const Does does = habits[On::Finger];
    return does == Does::Look ? 1 : does == Does::Push ? 2 : 3;
}
int eye_could_turn()
{
    return own::could_turn(screen->current());
}

int eye_fights()
{
    return screen->life().answering();
}

void eye_draw(float seconds)
{
    screen->shake(hand.strength(seconds, touched || !screen->still()));
    opens ? open(*screen, seconds) : pose(*screen, seconds);
    opens = false;
    draw(*screen, picture);
}
const uint16_t* eye_picture()
{
    return picture.data();
}
const uint8_t* eye_rgba()
{
    return rgba(picture);
}

const uint8_t* eye_still(int eye)
{
    // It has come to rest long before it blinks.
    const auto other = std::make_unique<EyeScreen>(eye);
    open(*other, EyeScreen::LongestStep);
    for (int i = 1; i < 100 && !other->idle(); ++i) pose(*other, EyeScreen::LongestStep);
    static std::vector<uint16_t> still;
    draw(*other, still);
    return rgba(still);
}

int shelf_size()
{
    return own::shelf_size();
}
const char* shelf_name(int drawing)
{
    return own::shelf_file(drawing);
}
int shelf_pieces(int drawing)
{
    return own::pieces(drawing);
}
int shelf_outlines(int drawing, int piece)
{
    return int(own::piece(drawing, piece).size());
}
int shelf_known(int drawing, int piece)
{
    const Contour& mine = own::piece(drawing, piece)[0];
    for (int i = 0; i <= drawing; ++i) {
        for (int k = 0; k < (i < drawing ? own::pieces(i) : piece); ++k) {
            const Contour& other = own::piece(i, k)[0];
            // A file has its own copy of an outline that a drawing has too.
            if (other.radius == mine.radius && other.angle == mine.angle &&
                std::equal(mine.points, mine.points + 2 * PointsEach, other.points))
                return 1;
        }
    }
    return 0;
}

float shelf_angle(int drawing, int piece)
{
    return own::piece(drawing, piece)[0].angle;
}

namespace {

std::string number(double value)
{
    char text[32];
    std::snprintf(text, sizeof text, "%.4g", value);
    return text;
}
std::string hex(Rgb colour)
{
    char text[16];
    std::snprintf(text, sizeof text, "\"#%02x%02x%02x\"", colour.r, colour.g, colour.b);
    return text;
}
// Puts something for each part of a list between commas.
template <typename List, typename Text>
std::string listed(const List& list, Text text)
{
    std::string all;
    for (const auto& one : list) all += (all.empty() ? "" : ", ") + text(one);
    return "[" + all + "]";
}

}  // namespace

const char* shelf_eye(int drawing)
{
    static std::string text;
    const EyeDesign& eye = own::shelf(drawing);
    const std::vector<Stop> three{{0.0f, eye.inner}, {0.55f, eye.middle}, {1.0f, eye.outer}};
    std::vector<Stop> stops(eye.stops.begin(), eye.stops.end());
    if (stops.empty()) stops = three;
    int piece = 0;
    struct Shape {
        int piece, times;
        bool pupil;  // It is the pupil, or its only hole is.
    };
    std::vector<Shape> shapes;
    for (const Contour& contour : eye.contours) {
        if (!contour.hole) shapes.push_back({piece++, contour.repeat, false});
        if (contour.pupil && contour.repeat == 1 && !shapes.empty()) shapes.back().pupil = true;
    }
    std::vector<int> tags;
    for (int i = 0; i < own_tags(); ++i)
        if (eye.tags >> i & 1) tags.push_back(i);
    text = std::string("{\"kind\": \"") + own_kind(eye.kind) + "\", \"white\": " + (eye.white ? "true" : "false") +
           ", \"tags\": " + listed(tags, [](int tag) { return std::string("\"") + own_tag(tag) + "\""; }) +
           ", \"colours\": " +
           listed(stops, [](const Stop& stop) { return "[" + number(stop.at) + ", " + hex(stop.colour) + "]"; }) +
           ", \"shapes\": " +
           listed(shapes,
                  [&](const auto& shape) {
                      return std::string("{\"from\": \"") + shelf_name(drawing) +
                             "\", \"piece\": " + std::to_string(shape.piece) +
                             ", \"times\": " + std::to_string(shape.times) + ", \"out\": 0, \"turn\": 0" +
                             (shape.pupil ? ", \"pupil\": true}" : "}");
                  }) +
           ", \"rings\": " +
           listed(eye.rings,
                  [](const Ring& ring) {
                      return "[" + number(ring.radius / Radius) + ", " + number(ring.width / Radius) + ", " +
                             number(ring.strength) + "]";
                  }) +
           ", \"pupil\": " + number(eye.pupil / Radius) + ", \"core\": [" + number(eye.core_in / Radius) + ", " +
           number(eye.core_out / Radius) + "], \"upright\": " + std::to_string(eye.upright) + "}";
    return text.c_str();
}

int own_most()
{
    return own::MostOutlines;
}
int own_kinds()
{
    return words_in(words_taken().kinds);
}
const char* own_kind(int kind)
{
    static std::string text;
    text = kind >= 0 && kind < own_kinds() ? word_in(words_taken().kinds, kind) : "";
    return text.c_str();
}
int own_tags()
{
    return words_in(words_taken().tags);
}
const char* own_tag(int tag)
{
    static std::string text;
    text = tag >= 0 && tag < own_tags() ? word_in(words_taken().tags, tag) : "";
    return text.c_str();
}

void own_begin(int kind, int white, int tags, float pupil, float core_in, float core_out)
{
    own::begin(kind >= 0 && kind < own_kinds() ? uint8_t(kind) : NoKind, white != 0, uint16_t(tags & ~NoTag), pupil, core_in,
               core_out);
}
void own_colour(float at, int red, int green, int blue)
{
    own::colour(at, {uint8_t(red), uint8_t(green), uint8_t(blue)});
}
float own_shape(int drawing, int piece, int times, float out, float turn, int pupil)
{
    return own::shape(drawing, piece, times, out, turn, pupil != 0);
}
void own_ring(float radius, float width, float strength)
{
    own::ring(radius, width, strength);
}
void own_stand(int upright)
{
    own::stand(upright);
}
void own_behave(int eye, int turns)
{
    own::behave_as(eye);
    if (turns == 0) own::stay();
}
void own_character(int guest)
{
    own::be_like(guest);
}
void own_habit(int number, double value)
{
    own::behave(number, value);
}
void own_answer(int on, int does)
{
    if (on < 0 || on >= EventCount || !possible(On(on), Does(does))) return;
    own::answer(On(on), Does(does));
}
void own_tap(int guest)
{
    own::tap_shows(guest);
}
const char* own_habits()
{
    static std::string text;
    const Habits its = own::behaviour();
    text             = "{\"numbers\": " + own::told_numbers(its) + ", \"does\": " + own::told_answers(its) + "}";
    return text.c_str();
}
const char* own_habits_wrong()
{
    const char* const wrong = own::behaviour_wrong();
    return wrong ? wrong : "";
}
const char* own_day()
{
    // As the test of a character counts it (tests/eye_character_test.cpp), without a picture.
    constexpr float Minutes = 10.0f, Shut = 0.97f;
    const int place = own::place_still();
    Life life(1);
    life.be(designs()[place]);
    const float wide = std::max(styles::of(designs()[place]).look_wide, 0.01f);
    int blinks = 0, asides = 0;
    bool shut = false, aside = false;
    for (int i = 0; i < int(Minutes * 60.0f / OnePicture); ++i) {
        life.update(OnePicture, true);
        const Pose pose = life.pose();
        const Look home{characters::of(designs()[place]).home_x * wide, 0.0f};
        const bool now = pose.upper >= Shut, off = std::fabs(pose.look.x - home.x) > 0.15f * wide;
        blinks += now && !shut, asides += off && !aside;
        shut = now, aside = off;
    }
    static std::string text;
    text = "{\"blinks\": " + std::to_string(blinks) + ", \"asides\": " + std::to_string(asides) + "}";
    return text.c_str();
}
void own_order(int place)
{
    own::order(place);
}
void own_change(int which, float pace, float turn, float bounce, float flare, float dark)
{
    own::change(which, {pace, turn, bounce, flare, dark});
}
const char* own_change_wrong()
{
    const char* const wrong = own::change_wrong();
    return wrong ? wrong : "";
}
float own_change_seconds()
{
    return own::change_seconds();
}
void own_change_now()
{
    own::change_now(screen->current());
}
void own_style(int field, float first, float second, float third)
{
    own::write(own::style(), field, {first, second, third});
}
const char* own_style_wrong(int all)
{
    static std::string text;
    text = all == 2 ? own::wrong(own::style(), true, own::style()) : own::wrong(own::style(), all != 0);
    return text.c_str();
}
int own_place()
{
    return own::place();
}
int own_aside()
{
    return own::place_still();
}
const uint8_t* own_still()
{
    return eye_still(own::place_still());
}
const uint8_t* own_posed(int arc)
{
    static std::vector<uint16_t> still;
    own::posed(own::place_still(), arc, still);
    return rgba(still);
}
const float* own_outlines(int eye)
{
    static std::vector<float> all;
    const auto contours = designs()[eye].contours;
    all                 = {float(contours.size())};
    for (const Contour& contour : contours) {
        for (const float value :
             {contour.radius, contour.angle, float(contour.repeat), float(contour.hole), float(contour.pupil)})
            all.push_back(value);
        all.insert(all.end(), contour.points, contour.points + 2 * PointsEach);
    }
    return all.data();
}

int own_stands(int eye)
{
    return designs()[eye].upright;
}

const char* style_fields()
{
    static const std::string text = own::fields();
    return text.c_str();
}
const char* style_numbers(int eye)
{
    static std::string text;
    text = own::numbers(eye == -2 ? Style{} : eye < 0 ? own::pack_style() : styles::of(designs()[eye]));
    return text.c_str();
}
const char* style_files()
{
    return EYES_TEXT(EYES_STYLE_FILES);
}
const char* character_files()
{
    return EYES_TEXT(EYES_CHARACTER_FILES);
}

const char* pack_style()
{
    return EYES_TEXT(EYES_STYLE);
}
const char* pack_character()
{
    return EYES_TEXT(EYES_CHARACTER);
}
int pack_turns()
{
    return characters::All[0].turns != 0;
}
const char* pack_effects(int eye)
{
    static std::string text;
    text.clear();
    constexpr std::string_view Names = EYES_TEXT(EYES_EFFECTS);
    const Effects effects;
    for (int i = 0; i < Effects::Count; ++i) {
        // One that is not of the pack came with the character of the eye, and is called as its file is.
        if (!effects.shows(i, designs()[eye])) continue;
        text += (text.empty() ? "" : ", ") + std::string(i < Effects::Built ? name_in(Names, i) : effects[i].name());
    }
    return text.c_str();
}

const char* pack_powers()
{
    return EYES_TEXT(EYES_EFFECTS);
}
const char* pack_order()
{
    return EYES_TEXT(EYES_ORDER);
}
const char* character_told(int eye)
{
    static std::string text;
    text = own::told_character(eye);
    return text.c_str();
}
const char* character_fields()
{
    static const std::string text = own::character_fields();
    return text.c_str();
}
const char* character_events()
{
    static const std::string text = own::character_events();
    return text.c_str();
}

const char* change_list()
{
    static const std::string text = [] {
        std::string all;
        for (int i = 0; i < own::every_change(); ++i) {
            const OwnChange& one = own::change_of(i);
            const Change& how    = one.how;
            all += (i ? ", " : "") + ("{\"name\": \"" + std::string(one.name)) + "\", \"pace\": " + number(how.pace) +
                   ", \"turn\": " + number(how.turn * 180.0f / std::numbers::pi_v<float>) +
                   ", \"bounce\": " + number(how.bounce) + ", \"flare\": " + number(how.flare) +
                   ", \"dark\": " + number(how.dark) +
                   ", \"every\": " + (needs_of(how) == Needs::Nothing ? "true" : "false") + "}";
        }
        return "[" + all + "]";
    }();
    return text.c_str();
}
int change_can(int which, int eye, int other)
{
    return own::can_change(which, eye, other);
}
const char* change_met(int eye, int other)
{
    static std::string text;
    const own::Met met = own::met(eye, other);
    text               = "{\"name\": \"" + met.name + "\", \"whose\": " + std::to_string(int(met.whose)) + "}";
    return text.c_str();
}
const char* change_names(int eye)
{
    static std::string text;
    text = own::changes_of(eye);
    return text.c_str();
}
