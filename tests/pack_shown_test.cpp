/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What a front end does with a file (pack_file.h, engine/pack/table.h). One that it cannot show leaves the eyes as they
// were, and says why. And one that it takes can be drawn, whatever is in it: here with eyes that the dice make, as far
// from those of a drawing as the check lets them be. For memory: build it with -DSANITIZE=ON.
//
// The eyes of this program are its own table, and not the file of the build.
#include "apps/app_eyes/pack_file.h"
#include "eye_pictures.h"
#include "pack_tree.h"
#include <cmath>
#include <memory>

namespace {

eyes::pack::Table shown;

}  // namespace

namespace eyes {
std::span<const EyeDesign> designs()
{
    return shown.eyes();
}
const char* design_file(int)
{
    return "";
}
}  // namespace eyes

using namespace eyes;
using tree::Bytes;

namespace {

// A file in the memory, and the place for its table: as long as they are used.
struct Lying {
    std::vector<uint32_t> words;
    std::unique_ptr<pack::Eye[]> room;
    std::span<const uint8_t> bytes;
    char why[300] = "";

    explicit Lying(const Bytes& from) : words(from.size() / 4 + 1)
    {
        std::memcpy(words.data(), from.data(), from.size());
        bytes = {reinterpret_cast<const uint8_t*>(words.data()), from.size()};
    }
    bool taken(bool space = true, bool any = false)
    {
        const auto place = [&](std::size_t size) {
            room = std::make_unique<pack::Eye[]>(size / sizeof(pack::Eye) + 1);
            return space ? reinterpret_cast<std::byte*>(room.get()) : nullptr;
        };
        return any ? pack::take_any(bytes, place, shown, why, sizeof why)
                   : pack::take(bytes, place, shown, why, sizeof why);
    }
};

const Bytes& own()
{
    static const Bytes bytes(pack_bytes().begin(), pack_bytes().end());
    return bytes;
}

void refused()
{
    Lying good(own());
    need(good.taken() && int(designs().size()) == names_in(Order) && shown.first() == FirstEye, "the file of the build is shown");
    const WordLists words = words_taken();
    need(words.kinds == shown.words().kinds && words.kinds.data() == shown.words().kinds.data() &&
             words.tags == shown.words().tags,
         "the words are those of the file");
    const EyeDesign* const before = designs().data();
    const auto left = [&](const Bytes& bytes, const char* why, bool space = true) {
        Lying bad(bytes);
        need(!bad.taken(space), std::string("a file is not taken: ") + why);
        need(std::string_view(bad.why).find(why) != std::string_view::npos, std::string("it says ") + why + ", and not " + bad.why);
        need(designs().data() == before && int(designs().size()) == names_in(Order), "the eyes that were there are left");
        need(words_taken().kinds.data() == words.kinds.data() && words_taken().tags.data() == words.tags.data(),
             "and so are the words");
    };
    left({}, "a length is not what is there");
    left(Bytes(4096, 0xFF), "this is no pack");  // A place of the flash that nobody has written.
    Bytes broken = own();
    broken[broken.size() / 2] ^= 1;
    left(broken, "the checksum is another one");
    left(own(), "there is no room for it", false);
    tree::File file(own());
    file.at(5).at(2).values.pop_back();
    left(file.bytes(), "another pack");
    // And the eyes are still drawn from.
    Picture picture;
    const auto screen = std::make_unique<EyeScreen>(shown.first());
    for (int i = 0; i < 100; ++i) draw(*screen, picture);
    need(std::count_if(picture.begin(), picture.end(), [](uint16_t pixel) { return pixel != 0; }) > 1000, "the eye is seen");
}

// A file from before the character alone said whether a pattern turns: each eye has field 17 at 0, for one that its
// power may not turn. It opens, and what the character says counts.
void old_file()
{
    tree::File file(own());
    for (tree::Value& eye : file.at(5).at(2).values) eye.insert({17, tree::U8, 1, {0}, {}});
    need(file.bytes().size() > own().size(), "each eye has one field more");
    Lying old(file.bytes());
    need(old.taken(), "an old file opens: " + std::string(old.why));
    const Effects effects;
    const int turn = effects.named("turn");
    need(turn >= 0, "this test has an effect that turns the pattern");
    int turning = 0, still = 0;
    for (const EyeDesign& eye : designs()) {
        const bool turns = characters::of(eye).turns && effects[turn].fits(eye);
        need(effects.fits(turn, eye) == turns, std::string("its character says whether it turns: ") + eye.name);
        turning += turns, still += !characters::of(eye).turns;
    }
    need(turning > 0, "an eye with field 17 at 0 turns if its character says so");
    std::printf("an old file opens: %d of its eyes turn, and the characters of %d say that they do not\n", turning,
                still);
}

// A file with other words than the build, and with fewer eyes.
void other_words()
{
    const int blood = [] {
        const Effects effects;
        for (int i = 0; i < Effects::Count; ++i)
            if (std::string_view(effects[i].name()) == "blood") return i;
        return -1;
    }();
    need(blood >= 0, "this test has an effect that asks for a tag");
    const auto bleeding = [&] {
        const Effects effects;
        std::string names;
        for (const EyeDesign& eye : designs())
            if (effects[blood].fits(eye)) names += std::string(eye.name) + " ";
        return names;
    };
    Lying good(own());
    need(good.taken(), "the file of the build is shown");
    const std::string before = bleeding();
    need(!before.empty(), "some eyes of the build bleed");
    // The word of the tag is another one: nobody bleeds, whatever number it has.
    const auto text = [](std::string_view from) { return std::vector<uint8_t>(from.begin(), from.end()); };
    tree::File file(own());
    const auto change = [&](const char* from, const char* to) {
        int found = 0;
        for (tree::Value& eye : file.at(5).at(2).values)
            for (tree::Field& field : eye.fields)
                if (field.number == 4 && field.data == text(from)) field.data = text(to), ++found;
        // Its effects ask for words of the same list.
        for (tree::Value& effect : file.at(8).at(2).values)
            if (effect.at(4).data == text(from)) effect.at(4).data = text(to);
        return found;
    };
    file.at(3).at(2).data = text("sings kamui");
    need(change("bleeds", "sings") > 0, "the file has eyes with the tag");
    Lying strange(file.bytes());
    need(strange.taken(), std::string("a file with other words is taken: ") + strange.why);
    need(bleeding().empty(), "a tag that the build does not know is nobody's");
    // The word is the same, and has another number.
    file.at(3).at(2).data = text("sings kamui bleeds");
    change("sings", "bleeds");
    Lying moved(file.bytes());
    need(moved.taken() && bleeding() == before, "the same eyes bleed when the tag has another number");
    // Fewer eyes: only for whoever takes any number of them.
    file.at(5).at(2).values.resize(4), file.at(5).drop(1);
    Lying few(file.bytes());
    need(!few.taken() && std::string_view(few.why).find("it has 4 eyes, and not 27") != std::string_view::npos,
         few.why);
    need(few.taken(true, true) && designs().size() == 4 && shown.first() == 0,
         std::string("any number of eyes is taken: ") + few.why);
    Picture picture;
    const auto screen = std::make_unique<EyeScreen>(0);
    for (int i = 0; i < 60; ++i) {
        if (i % 12 == 11) screen->step(1);
        draw(*screen, picture);
    }
    need(std::count_if(picture.begin(), picture.end(), [](uint16_t pixel) { return pixel != 0; }) > 1000, "and drawn");
}

struct Dice {
    uint32_t state;
    uint32_t next(uint32_t below)
    {
        state ^= state << 13, state ^= state >> 17, state ^= state << 5;
        return state % below;
    }
    // Often one of the two ends, where most goes wrong.
    float from(float least, float greatest)
    {
        const uint32_t which = next(6);
        return which == 0 ? least : which == 1 ? greatest : least + (greatest - least) * float(next(10001)) / 10000.0f;
    }
};

tree::Field f32s(int number, std::initializer_list<float> values)
{
    tree::Field field{number, tree::F32, int(values.size()), Bytes(4 * values.size()), {}};
    std::size_t which = 0;
    for (const float value : values) field.f32(value, which++);
    return field;
}
tree::Field u8s(int number, std::vector<uint8_t> values)
{
    const int count = int(values.size());
    return {number, tree::U8, count, std::move(values), {}};
}

// How far the points of an outline lie from its own middle.
float reach_of(const Bytes& points, uint32_t outline)
{
    float most = 0.0f;
    for (std::size_t at = outline * 256; at < (outline + 1) * 256; at += 4) {
        const float x = int16_t(tree::number(points, at, 2)), y = int16_t(tree::number(points, at + 2, 2));
        most          = std::max(most, std::hypot(x, y) * PointUnit);
    }
    return most;
}

// A pack with the words, the outlines and the names of this one, and with other eyes. It is always sound.
Bytes other_eyes(uint32_t seed)
{
    Dice dice{seed};
    tree::File file(own());
    const auto colour = [&] { return uint8_t(dice.next(3) == 0 ? 255 : dice.next(256)); };
    const uint32_t outlines = tree::number(file.at(2).at(2).data, 0, 2);
    tree::Value& sizes = file.at(2);
    sizes.at(3).data = {36, 0}, sizes.at(4).data = {32, 0}, sizes.at(5).data = {32, 0}, sizes.at(6).data = {36, 0};
    const uint32_t kinds = uint32_t(names_in(KindWords));
    for (tree::Value& eye : file.at(5).at(2).values) {
        const uint32_t kind = dice.next(kinds + 1);
        eye.at(3).data = {uint8_t(kind == kinds ? 255 : kind), 0};
        // Not the lightest and the darkest here: the last steps of the iris lie a little beyond its rim, and there
        // Iris::show() goes on beyond the outer colour, by up to two steps of a byte. They are black on the screen.
        std::vector<uint8_t> three;
        for (int i = 0; i < 9; ++i) three.push_back(uint8_t(4 + dice.next(248)));
        eye.at(5) = u8s(5, three);
        auto &stops = eye.at(6).values, &contours = eye.at(7).values, &rings = eye.at(8).values;
        stops.clear(), contours.clear(), rings.clear();
        // One throw of the dice in a line: the order in which two in one expression are thrown is up to the compiler.
        uint32_t count = dice.next(3);
        count *= dice.next(16);
        if (count > 1)
            for (uint32_t i = 0; i < count; ++i)
                stops.push_back({{f32s(1, {float(i) / float(count - 1)}), u8s(2, {0, 0, 0})}});
        for (tree::Value& stop : stops)
            for (uint8_t& part : stop.at(2).data) part = colour();
        for (uint32_t left = dice.next(3) == 0 ? 36 : dice.next(37); left > 0;) {
            const uint32_t repeat  = dice.next(left) + 1;
            const uint32_t outline = dice.next(outlines);
            const float radius     = dice.from(0.0f, 269.0f - reach_of(file.at(4).at(1).data, outline));
            const float angle      = dice.from(-6.28f, 6.28f);
            const bool hole        = dice.next(4) == 0;
            left -= repeat;
            contours.push_back({{{1, tree::U16, 1, {uint8_t(outline), uint8_t(outline >> 8)}, {}}, f32s(2, {radius}),
                                 f32s(3, {angle}), u8s(4, {uint8_t(repeat)}), u8s(5, {uint8_t(hole)})}});
        }
        float radius = 0.0f;
        for (uint32_t i = dice.next(3) == 0 ? 32 : dice.next(8); i > 0; --i) {
            const float share = dice.from(0.0f, 0.2f);
            radius += 1.01f + share * dice.from(0.0f, 260.0f);
            const float width    = dice.from(0.0f, 270.0f);
            const float strength = dice.from(0.0f, 1.0f);
            if (radius <= 270.0f) rings.push_back({{f32s(1, {radius}), f32s(2, {width}), f32s(3, {strength})}});
        }
        const float pupil = dice.from(0.0f, 270.0f);
        eye.at(9)         = f32s(9, {dice.next(2) ? 0.0f : pupil});
        const float core  = dice.from(0.0f, 270.0f);
        const float until = dice.from(core, 270.0f);
        eye.at(10)        = f32s(10, {core, until});
        eye.at(16).data[0] = uint8_t(dice.next(13));
        dice.next(2);  // For a field that is gone: so the eyes after it stay as they were.
        eye.at(18).data[0] = uint8_t(dice.next(2));
    }
    return file.bytes();
}

void drawn(int packs)
{
    int pictures = 0;
    for (int i = 0; i < packs; ++i) {
        Lying lying(other_eyes(uint32_t(i) * 7919 + 1));
        need(lying.taken(), std::string("the dice keep the rules, and yet: ") + lying.why);
        const int count = int(designs().size());
        for (int eye = i % 3; eye < count; eye += 5) {
            const auto screen = std::make_unique<EyeScreen>(eye, uint32_t(i + eye + 1));
            Picture picture;
            // Long steps: what is looked at is that every state can be drawn. It opens, a key, a tap, a finger that
            // turns it, shaking, and two quick keys.
            for (int step = 0; step < 90; ++step, ++pictures) {
                if (step == 25) screen->step(1);
                if (step == 78) screen->step(-1), screen->step(-1);
                screen->shake(step > 65 ? 1.0f : 0.0f);
                const bool finger = (step >= 45 && step < 47) || (step >= 56 && step < 64);
                screen->touch(finger, 233 + (step >= 56 ? 25 * (step - 56) : 0), 300, uint32_t(step) * 50);
                draw(*screen, picture, 0.05f);
            }
            for (int y = 0; y < ScreenSize; ++y)
                for (int x = 0; x < ScreenSize; ++x)
                    need(picture[std::size_t(y * ScreenSize + x)] == 0 || std::hypot(x + 0.5f - Radius, y + 0.5f - Radius) <= Radius + 1.0f,
                         "nothing is lit outside the round screen");
        }
    }
    std::printf("%d packs of other eyes are taken and drawn, in %d pictures\n", packs, pictures);
}

}  // namespace

int main(int count, char** arguments)
{
    old_file();
    refused();
    other_words();
    drawn(count > 1 ? std::atoi(arguments[1]) : 24);
}
