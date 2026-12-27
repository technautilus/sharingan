/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "../../choice.h"
#include "eye_design.h"
#include "eye_order.h"
#include <cstdint>
#include <string_view>

// The words of a pack. A pack lists the kinds that its eyes are of, from the least to the greatest (EYES_KINDS), and the
// tags that an eye may carry (EYES_TAGS). The engine knows none of these words. For it a kind is a number, its place in
// the list, and a tag is a bit.
//
// The words are read here as letters when the code is compiled, and never on the watch. An effect or a change may ask
// for a word that the pack of the build does not list: that is no fault, and no eye answers to it.

namespace eyes {

inline constexpr std::string_view KindWords = EYES_TEXT(EYES_KINDS), TagWords = EYES_TEXT(EYES_TAGS);

inline constexpr uint8_t NoKind = 0xff;    // Of an eye without a kind, and of a word that the pack does not list.
inline constexpr uint16_t NoTag = 0x8000;  // The bit of a word that the pack does not list. No eye ever carries it.
inline constexpr int MostKinds = NoKind, MostTags = 15;

// The number of a kind in such a list, and the bit of a tag.
constexpr uint8_t kind_in(std::string_view list, std::string_view word)
{
    const int place = place_in(list, word);
    return place < 0 ? NoKind : uint8_t(place);
}
constexpr uint16_t tag_in(std::string_view list, std::string_view word)
{
    const int place = place_in(list, word);
    return place < 0 ? NoTag : uint16_t(1 << place);
}
// What an eye carries that is drawn with these tags. Those that the pack does not list are left out: with the bit of an
// unlisted word an eye would answer to every other unlisted word.
constexpr uint16_t tags_in(std::string_view list, std::string_view words)
{
    uint16_t all = 0;
    for (int i = 0; i < names_in(words); ++i) all |= tag_in(list, name_in(words, i));
    return all & ~NoTag;
}

// Whether a list is one: no word stands in it twice, and none is empty.
constexpr bool sound_words(std::string_view list, int most)
{
    for (int i = 0; i < names_in(list); ++i)
        if (name_in(list, i).empty() || place_in(list, name_in(list, i)) != i) return false;
    return names_in(list) <= most;
}
static_assert(sound_words(KindWords, MostKinds), "EYES_KINDS names a kind twice, or has an empty place");
static_assert(sound_words(TagWords, MostTags), "EYES_TAGS names a tag twice, has an empty place, or has more than 15 tags");

// The same for the pack of the build. An effect or a change asks for kind_of("wild") and tag_of("glows"), or for several tags
// at once with tag_of("glows", "sings"). An eye carries tags_of("glows, sings").
consteval uint8_t kind_of(std::string_view word)
{
    return kind_in(KindWords, word);
}
template <typename... More>
consteval uint16_t tag_of(std::string_view word, More... more)
{
    return uint16_t((tag_in(TagWords, word) | ... | tag_in(TagWords, more)));
}
consteval uint16_t tags_of(std::string_view words)
{
    return tags_in(TagWords, words);
}

// Whether an eye is of this kind. A kind that the pack does not list is that of no eye, not even of one without a kind.
constexpr bool is_kind(const EyeDesign& eye, uint8_t kind)
{
    return kind != NoKind && eye.kind == kind;
}
// Whether an eye carries all of these tags.
constexpr bool has_tags(const EyeDesign& eye, uint16_t tags)
{
    return (eye.tags & tags) == tags;
}

}  // namespace eyes
