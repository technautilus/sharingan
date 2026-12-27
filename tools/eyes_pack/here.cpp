/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The eyes of the programs on this computer, the previews and the tests: read from the file of the pack of the build, as
// the watch reads them. It is read when a program first asks for an eye, which may be before its main() begins.
#include "apps/app_eyes/characters/characters.h"
#include "apps/app_eyes/pack_file.h"
#include "apps/app_eyes/styles/styles.h"
#include <cstdlib>
#include <string>
#include <vector>

namespace eyes {

namespace {

pack::Table read_here()
{
    static std::vector<pack::Eye> room;  // Of a type that lies as the table must.
    static_assert(alignof(pack::Eye) == pack::RoomAlign);
    pack::Table table;
    char why[300];
    const auto place = [](std::size_t size) {
        room.resize(size / sizeof(pack::Eye) + 1);
        return reinterpret_cast<std::byte*>(room.data());
    };
#ifdef EYES_FILE_BY_NAME
    const bool taken = pack::take_any(pack_bytes(), place, table, why, sizeof why);  // Of a program that is given one.
#else
    const bool taken = pack::take(pack_bytes(), place, table, why, sizeof why);
#endif
    if (!taken) {
        std::fprintf(stderr, "The eyes of this build cannot be shown: %s.\nIn the file pack.bin of the pack. Is it up to "
                             "date? python3 tools/eyes/write_packs.py writes it.\n", why);
        std::exit(1);
    }
    return table;
}

const pack::Table& here()
{
    static const pack::Table table = read_here();
    return table;
}

}  // namespace

std::span<const EyeDesign> designs()
{
    return here().eyes();
}
// In a build that takes its styles and its characters from the file, too: for the tests.
#ifdef EYES_STYLES_LIVE
const Style& styles::given(const EyeDesign& eye)
{
    const Style* const its = here().look(eye);
    return its ? *its : built(eye);
}
const Style& styles::given_pack()
{
    const auto looks = here().looks();
    return looks.empty() ? All[0] : looks[0];
}
#endif
#ifdef EYES_CHARACTERS_LIVE
const Habits& characters::given(const EyeDesign& eye)
{
    const auto* const its = here().character(eye);
    return its ? its->habits : built(eye);
}
// The file has names, and an effect is asked for by its place in this build: so they are looked up once.
static std::vector<Shares> looked_up(std::span<const Listed> pack::Character::* list)
{
    std::vector<Shares> made;
    for (const auto& one : here().characters()) made.push_back(play::shares_given(one.*list));
    return made;
}
const Shares& characters::given_shares(const EyeDesign& eye)
{
    static const std::vector<Shares> all = looked_up(&eyes::pack::Character::effects);
    const auto* const its = here().character(eye);
    return its ? all[std::size_t(its - here().characters().data())] : built_shares(eye);
}
const Shares& characters::given_moves(const EyeDesign& eye)
{
    static const std::vector<Shares> all = looked_up(&eyes::pack::Character::gestures);
    const auto* const its                = here().character(eye);
    return its ? all[std::size_t(its - here().characters().data())] : built_moves(eye);
}
const Places& characters::given_ways(const EyeDesign& eye)
{
    static const std::vector<Places> all = [] {
        std::vector<Places> made;
        for (const auto& one : here().characters())
            made.push_back(places_in<Places>(one.changes, EYES_TEXT(EYES_CHANGES)));
        return made;
    }();
    const auto* const its = here().character(eye);
    return its ? all[std::size_t(its - here().characters().data())] : built_ways(eye);
}
#endif

const char* design_file(int index)
{
    static const std::vector<std::string> names = [] {
        std::vector<std::string> all;
        for (int i = 0; i < names_in(Order); ++i) all.emplace_back(name_in(Order, i));
        return all;
    }();
    return names[std::size_t(index)].c_str();
}

}  // namespace eyes
