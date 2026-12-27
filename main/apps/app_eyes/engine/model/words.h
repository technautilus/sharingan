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
// An effect or a change keeps the letters of a word that it asks for, in its description. Beside it lies the number that
// the word has in the pack that is shown, and only that is asked when an effect is chosen or a change is taken. At first
// it is the number in the pack of the build, worked out when the code is compiled. Whoever takes the eyes from a file has
// all of these numbers looked up anew, once for the file: take_words() in take_words.h. A word that the pack does not
// have is that of no eye.

namespace eyes {

inline constexpr std::string_view KindWords = EYES_TEXT(EYES_KINDS), TagWords = EYES_TEXT(EYES_TAGS);

inline constexpr uint8_t NoKind = 0xff;    // Of an eye without a kind, and of a word that the pack does not list.
inline constexpr uint16_t NoTag = 0x8000;  // The bit of a word that the pack does not list. No eye ever carries it.
inline constexpr int MostKinds = NoKind, MostTags = 15;

// The two lists of a pack: with a comma between two words, as a build writes them, or with a space, as a file does. The
// letters stay as long as the pack is shown.
struct WordLists {
    std::string_view kinds, tags;
};
inline constexpr WordLists BuildWords{KindWords, TagWords};

// Takes the first word off such a list. None is left: an empty one.
constexpr std::string_view cut_word(std::string_view& list)
{
    while (!list.empty() && (list.front() == ' ' || list.front() == ',')) list.remove_prefix(1);
    const std::string_view word = list.substr(0, list.find_first_of(" ,"));
    list.remove_prefix(word.size());
    return word;
}
constexpr int words_in(std::string_view list)
{
    int count = 0;
    while (!cut_word(list).empty()) ++count;
    return count;
}
// The word at a place of the list, from 0 on, or an empty one.
constexpr std::string_view word_in(std::string_view list, int place)
{
    for (; place > 0; --place) cut_word(list);
    return cut_word(list);
}

// The number of a kind in such a list, and the bit of a tag.
constexpr uint8_t kind_in(std::string_view list, std::string_view word)
{
    int place = 0;
    for (std::string_view one; !(one = cut_word(list)).empty() && place < MostKinds; ++place)
        if (one == word) return uint8_t(place);
    return NoKind;
}
constexpr uint16_t tag_in(std::string_view list, std::string_view word)
{
    int place = 0;
    for (std::string_view one; !(one = cut_word(list)).empty() && place < MostTags; ++place)
        if (one == word) return uint16_t(1 << place);
    return NoTag;
}
// What an eye carries that is drawn with these tags. Those that the pack does not list are left out: with the bit of an
// unlisted word an eye would answer to every other unlisted word.
constexpr uint16_t tags_in(std::string_view list, std::string_view words)
{
    uint16_t all = 0;
    for (std::string_view one; !(one = cut_word(words)).empty();) all |= tag_in(list, one);
    return all & ~NoTag;
}

// What a change asks for: an eye of this kind, or one that carries all of these tags ("glows, sings").
struct AskedWords {
    const char* kind = "";
    const char* tags = "";
};
// The same in the numbers of a pack. A word that it does not have is NoKind, or has NoTag among its bits.
struct Numbers {
    uint8_t kind  = NoKind;
    uint16_t tags = 0;
};
constexpr uint16_t asked_in(std::string_view list, std::string_view tags)
{
    uint16_t all = 0;
    for (std::string_view one; !(one = cut_word(tags)).empty();) all |= tag_in(list, one);
    return all;
}
constexpr Numbers asked_in(const WordLists& lists, const AskedWords& asked)
{
    return {kind_in(lists.kinds, asked.kind), asked_in(lists.tags, asked.tags)};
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

// The same for an eye that is compiled, in the words of the pack of the build: its table asks for these, and no effect and
// no change does. Their numbers would be those of the build, whatever pack is taken.
consteval uint8_t kind_of(std::string_view word)
{
    return kind_in(KindWords, word);
}
consteval uint16_t tags_of(std::string_view words)
{
    return tags_in(TagWords, words);
}

// Whether an eye is of this kind. A kind that the pack does not have is that of no eye, not even of one without a kind.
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
