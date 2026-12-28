/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Whatever file the reader takes, the eye lives with it. The dice change real packs: the numbers of the characters and
// of the looks, all within their ranges, and then any word of the file. What is not refused is shown, while a hand
// taps, holds, shakes and presses the keys all at once. The compiler watches the memory and every sum, and the test
// asks that
//
//   - every picture comes to its end: an eye once laid out steps of no time for ever,
//   - every number of the pose is one,
//   - no strip is torn, where every picture is drawn, and
//   - an eye with shapes shows them, however jagged they are.
//
//     pack_lived_test <pack.bin> ...
#include "../main/apps/app_eyes/engine/pack/reader.h"
#include "../main/apps/app_eyes/engine/pack/writer.h"
#include "../main/apps/app_eyes/pack_file.h"
#include "eye_pictures.h"
#include <cmath>
#include <csignal>
#include <cstring>
#include <fstream>
#include <iterator>
#include <unistd.h>

namespace {
eyes::pack::Table table;  // The file that is shown.
std::vector<eyes::Shares> shares, moves;
std::vector<eyes::Places> ways;

std::size_t character_of(const eyes::EyeDesign& eye)
{
    return std::size_t(table.character(eye) - table.characters().data());
}
}  // namespace

namespace eyes {
std::span<const EyeDesign> designs()
{
    return table.eyes();
}
const char* design_file(int)
{
    return "";
}
const Style& styles::given(const EyeDesign& eye)
{
    return *table.look(eye);
}
const Style& styles::given_pack()
{
    return table.looks()[0];
}
const Habits& characters::given(const EyeDesign& eye)
{
    return table.character(eye)->habits;
}
const Shares& characters::given_shares(const EyeDesign& eye)
{
    return shares[character_of(eye)];
}
const Shares& characters::given_moves(const EyeDesign& eye)
{
    return moves[character_of(eye)];
}
const Places& characters::given_ways(const EyeDesign& eye)
{
    return ways[character_of(eye)];
}
}  // namespace eyes

using namespace eyes;
using pack::Eye, pack::Field, pack::Pack, pack::Type;

namespace {

// Which file and which throw it is, for whoever has to look for it: also when a picture never ends.
char doing[200] = "";
void hangs(int)
{
    static constexpr char Says[] = "Not kept: every picture comes to its end: ";
    static_cast<void>(!write(1, Says, sizeof Says - 1));
    static_cast<void>(!write(1, doing, std::strlen(doing)));
    static_cast<void>(!write(1, "\n", 1));
    _exit(1);
}
constexpr unsigned Patience = 20;  // Seconds for a picture that needs some milliseconds: other work may be going on.

struct Bytes {
    std::vector<uint32_t> words;  // So they lie at a multiple of 4.
    std::size_t size = 0;

    explicit Bytes(std::span<const uint8_t> from) : words((from.size() + 3) / 4), size(from.size())
    {
        std::memcpy(words.data(), from.data(), from.size());
    }
    uint8_t* data()
    {
        return reinterpret_cast<uint8_t*>(words.data());
    }
    std::span<const uint8_t> all() const
    {
        return {reinterpret_cast<const uint8_t*>(words.data()), size};
    }
};

struct Whole {
    Bytes bytes;
    std::vector<Eye> room;
    Pack<Eye> pack;

    explicit Whole(const std::string& path) : bytes(read_file(path))
    {
        std::size_t needs = 0;
        need(!pack::check<Eye>(bytes.all(), &needs), path + " is sound");
        room.resize(needs / sizeof(Eye) + 1);
        need(!pack::read<Eye>(bytes.all(), {reinterpret_cast<std::byte*>(room.data()), needs}, pack),
             path + " is read");
    }
    static std::vector<uint8_t> read_file(const std::string& path)
    {
        std::ifstream in(path, std::ios::binary);
        std::vector<uint8_t> all((std::istreambuf_iterator<char>(in)), {});
        need(!all.empty(), "there is a file " + path);
        return all;
    }
};

// Puts a file into the table, as the watch does. It stays there until the next one.
bool taken(std::span<const uint8_t> from)
{
    static std::optional<Bytes> lying;
    static std::vector<Eye> room;
    std::optional<Bytes> now(from);
    std::vector<Eye> place;
    char why[300];
    const auto make = [&](std::size_t size) {
        place.resize(size / sizeof(Eye) + 1);
        return reinterpret_cast<std::byte*>(place.data());
    };
    pack::Table made;
    if (!pack::take_any(now->all(), make, made, why, sizeof why)) return false;
    lying.swap(now), room.swap(place);
    table = made;
    shares.clear(), moves.clear(), ways.clear();
    for (const pack::Character& one : table.characters()) {
        shares.push_back(play::shares_given(one.effects));
        moves.push_back(play::shares_given(one.gestures));
        ways.push_back(places_in<Places>(one.changes, EYES_TEXT(EYES_CHANGES)));
    }
    return true;
}

struct Thrower {
    Dice dice;

    int below(int most)
    {
        return int(dice.next() % uint32_t(most));
    }
    bool one_in(int many)
    {
        return below(many) == 0;
    }
};

// Some numbers of a value get others: the least, the greatest, or any between them.
void change(Thrower& thrower, const pack::Values& table, void* value, int many)
{
    for (; many > 0; --many) {
        const Field& field = table.fields[std::size_t(thrower.below(int(table.fields.size())))];
        if (field.count == 0 || field.within) continue;
        for (int i = 0; i < field.count; ++i) {
            // The third number of an arc has a range of its own: else most looks would only be refused.
            const bool pull     = field.type == Type::F32 && field.count == 3;
            const float least   = pull && i == 2 ? PullLeast : field.least,
                        most    = pull && i == 2 ? PullMost : field.greatest;
            const int how       = thrower.below(4);
            const float x       = how == 0 ? least : how == 1 ? most : thrower.dice.between(least, most);
            std::byte* const to = static_cast<std::byte*>(value) + field.place + std::size_t(i) * size_of(field.type);
            if (field.type == Type::F32) {
                std::memcpy(to, &x, 4);
            } else {
                const uint32_t whole = uint32_t(x);
                std::memcpy(to, &whole, size_of(field.type));
            }
        }
    }
}
// Some words of the file, mostly numbers that get several times what they were. Then it is sealed again.
void change(Thrower& thrower, std::vector<uint8_t>& bytes)
{
    for (int many = 1 + thrower.below(3); many > 0; --many) {
        uint8_t* const at =
            &bytes[pack::HeadBytes + 4 * std::size_t(thrower.below(int(bytes.size() - pack::HeadBytes) / 4))];
        float number;
        std::memcpy(&number, at, 4);
        if (std::isfinite(number) && std::fabs(number) > 1e-3f && std::fabs(number) < 1e4f) {
            static constexpr float Times[] = {0.0f, 0.1f, 0.5f, 2.0f, 5.0f, -1.0f, 20.0f};
            number *= Times[thrower.below(int(std::size(Times)))];
            std::memcpy(at, &number, 4);
        } else if (thrower.one_in(8)) {  // Mostly that is no pack any more.
            const int place = thrower.below(4);
            at[place]       = uint8_t(thrower.below(8));
        }
    }
    const uint32_t sum = pack::checksum(std::span<const uint8_t>(bytes).subspan(pack::HeadBytes));
    std::memcpy(&bytes[12], &sum, 4);
}

bool finite(const Pose& pose)
{
    for (const float number : {pose.look.x, pose.look.y, pose.upper, pose.lower, pose.glare, pose.bright, pose.follow,
                               pose.white, pose.near, pose.tight, pose.split, pose.turn, pose.glow, pose.negative.from,
                               pose.negative.to, pose.blood.from, pose.blood.to})
        if (!std::isfinite(number)) return false;
    return true;
}

// A life in a hurry. Drawn is every picture, or one of so many. The rarer the hand comes, the more the eye does by
// itself.
void live(Thrower& thrower, int pictures, int every, int rare)
{
    const int first     = thrower.below(int(designs().size()));
    const uint32_t seed = thrower.dice.next();
    const auto screen   = std::make_unique<EyeScreen>(first, seed);
    static Picture picture;
    Panel panel;
    uint32_t now = 1000;
    int x = 233, y = 233, down = 0, shaking = 0;
    float hard = 0.0f;
    for (int i = 0; i < pictures; ++i) {
        alarm(Patience);
        now += 17;
        if (thrower.one_in(90 * rare)) screen->step(thrower.one_in(2) ? 1 : -1);
        if (thrower.one_in(400 * rare)) screen->step(thrower.below(5) - 2);
        if (down == 0 && thrower.one_in(60 * rare)) {
            down = thrower.one_in(2) ? 1 + thrower.below(6) : 20 + thrower.below(120);
            x = 40 + thrower.below(390), y = 40 + thrower.below(390);
        } else if (down > 0) {
            --down;
            x += thrower.below(25) - 12, y += thrower.below(25) - 12;
        }
        screen->touch(down > 0, x, y, now);
        if (shaking == 0 && thrower.one_in(200 * rare))
            shaking = 10 + thrower.below(300), hard = thrower.dice.between(0.2f, 1.0f);
        else if (shaking > 0)
            --shaking;
        screen->shake(shaking > 0 ? hard : 0.0f);
        const float seconds = thrower.one_in(50) ? 3 * Refresh : Refresh;
        if (i % every == 0) {
            panel.show(*screen, picture, seconds);
            if (every == 1) need(panel.wrong(picture).empty(), std::string("no strip is torn: ") + doing);
        } else {
            screen->update(seconds);
            for (int half = 0; half < EyeRaster::Halves; ++half) screen->prepare(half);
            screen->finish();
        }
        need(finite(screen->life().pose()), std::string("every number of the pose is one: ") + doing);
    }
    alarm(0);
}

struct Sum {
    int shown = 0, refused = 0;
};
enum class What { Nothing, Characters, Looks, Bytes };

Sum files(const Whole& from, const char* name, What what, int count, int pictures, int every)
{
    Sum sum;
    for (int file = 0; file < count; ++file) {
        std::snprintf(doing, sizeof doing, "%s, way %d, file %d", name, int(what), file);
        Thrower thrower{Dice(20261228u + 1000u * uint32_t(what) + uint32_t(file))};
        std::vector<Style> looks(from.pack.looks.looks.begin(), from.pack.looks.looks.end());
        std::vector<pack::Character> characters(from.pack.characters.characters.begin(),
                                                from.pack.characters.characters.end());
        if (what == What::Characters)
            for (pack::Character& one : characters) {
                const int many = 1 + thrower.below(6);
                change(thrower, pack::ACharacter, &one, many);
            }
        if (what == What::Looks)
            for (Style& one : looks) {
                const int many = 1 + thrower.below(6);
                change(thrower, pack::ALook, &one, many);
            }
        Pack<Eye> mine             = from.pack;
        mine.looks.looks           = looks;
        mine.characters.characters = characters;
        std::vector<uint8_t> bytes = pack::write(mine);
        if (what == What::Bytes) change(thrower, bytes);
        if (!taken(bytes)) {
            ++sum.refused;
            continue;
        }
        ++sum.shown;
        const int rare = thrower.one_in(2) ? 1 : 12;
        live(thrower, pictures, every, rare);
    }
    return sum;
}

// Every outline goes up and down between its points, by more in each file. Whatever is taken has its edges.
Sum jagged(const Whole& from)
{
    Sum sum;
    for (int high = 5; high <= 230; high += 15) {
        std::vector<int16_t> points(from.pack.outlines.points.begin(), from.pack.outlines.points.end());
        for (std::size_t k = 0; k < points.size() / 2; ++k) {
            const int place   = int(k % PointsEach) - PointsEach / 2;
            points[2 * k]     = int16_t(16 * place);
            points[2 * k + 1] = int16_t((k % 2 ? 64 : -64) * high);
        }
        Pack<Eye> mine = from.pack;
        std::vector<Eye> eyes(mine.eyes.eyes.begin(), mine.eyes.eyes.end());
        std::vector<std::vector<Contour>> contours;
        for (Eye& eye : eyes) {
            contours.emplace_back(eye.design.contours.begin(), eye.design.contours.end());
            for (Contour& one : contours.back()) {
                one.points = points.data() + (one.points - from.pack.outlines.points.data());
                one.radius = 0.0f;
            }
            eye.design.contours = contours.back();
        }
        // Each eye alone, so that one does not have another refused.
        for (const Eye& eye : eyes) {
            if (eye.design.contours.empty()) continue;
            mine.outlines.points = points;
            mine.eyes.first      = 0;
            mine.eyes.eyes       = {&eye, 1};
            if (!taken(pack::write(mine))) {
                ++sum.refused;
                continue;
            }
            ++sum.shown;
            const auto screen = std::make_unique<EyeScreen>(0, 1u);
            // It opens with a turn, in which edges do not count.
            for (int i = 0; i < 60; ++i) {
                screen->update(Refresh);
                for (int half = 0; half < EyeRaster::Halves; ++half) screen->prepare(half);
                screen->finish();
            }
            need(screen->links() > 0, std::string("an eye with shapes shows them: ") + designs()[0].name +
                                          " with outlines " + std::to_string(high) + " high");
        }
    }
    return sum;
}

}  // namespace

int main(int count, char** arguments)
{
    std::signal(SIGALRM, hangs);
    need(count > 1, "it is given files");
    Sum all, edges;
    const auto add = [](Sum& to, Sum more) { to.shown += more.shown, to.refused += more.refused; };
    for (int which = 1; which < count; ++which) {
        const Whole whole(arguments[which]);
        const char* const name = arguments[which];
        // As it is, with every picture drawn; and then changed.
        const Sum sound = files(whole, name, What::Nothing, 2, 600, 1);
        need(sound.shown == 2, "a sound file is shown");
        add(all, sound);
        add(all, files(whole, name, What::Characters, 60, 1500, 50));
        add(all, files(whole, name, What::Looks, 60, 150, 6));
        add(all, files(whole, name, What::Bytes, 80, 240, 12));
        add(edges, jagged(whole));
    }
    std::printf("%d files are shown and %d refused, and of the jagged ones %d and %d\n", all.shown, all.refused,
                edges.shown, edges.refused);
    need(all.shown > 50 * (count - 1) && all.refused > 10 * (count - 1), "the dice make files of both kinds");
    need(edges.shown > 10 && edges.refused > 10, "and so do the jagged outlines");
}
