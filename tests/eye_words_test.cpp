/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The words of a pack (engine/model/words.h): a kind is its place in the list, a tag is a bit, and a word that the pack
// does not list is no fault and has no eye. The test is built three times: with the words of the watch as it comes, with
// others, and for a pack that has none.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "apps/app_eyes/engine/kinds/change.h"
#include "apps/app_eyes/engine/kinds/habits.h"
#include "apps/app_eyes/engine/model/words.h"
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdio>

using namespace eyes;

namespace {

constexpr EyeDesign eye(uint8_t kind, uint16_t tags = 0)
{
    return {"one", kind, true, tags, {}, {}, {}, {}, {}, 0.0f, 0.0f, 0.0f};
}

// The three members lie where nothing else has to move for them: the table of a watch is as large as without them.
static_assert(offsetof(EyeDesign, kind) == sizeof(const char*) && offsetof(EyeDesign, tags) == sizeof(const char*) + 2);
static_assert(offsetof(EyeDesign, contours) - sizeof(const char*) <= sizeof(void*));

constexpr std::string_view Three = "calm, wild,  tired";
static_assert(kind_in(Three, "calm") == 0 && kind_in(Three, "wild") == 1 && kind_in(Three, "tired") == 2);
static_assert(tag_in(Three, "calm") == 1 && tag_in(Three, "wild") == 2 && tag_in(Three, "tired") == 4);
// A part of a word is another word, and so is one in other letters.
static_assert(kind_in(Three, "wil") == NoKind && kind_in(Three, "Wild") == NoKind && kind_in(Three, "") == NoKind);
static_assert(kind_in("", "calm") == NoKind && tag_in("", "calm") == NoTag && tags_in("", "calm") == 0);

// What an eye carries never has the bit of an unlisted word, however many it is drawn with.
static_assert(tags_in(Three, "tired, calm") == 5 && tags_in(Three, "") == 0);
static_assert(tags_in(Three, "tired, glows, sings") == 4 && tags_in(Three, "glows") == 0);
// The fifteenth tag still has a bit of its own.
constexpr std::string_view Most = "a, b, c, d, e, f, g, h, i, j, k, l, m, n, o";
static_assert(tag_in(Most, "o") == 0x4000 && tag_in(Most, "o") != NoTag && tag_in(Most, "p") == NoTag);
static_assert(sound_words(Most, MostTags) && !sound_words("a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p", MostTags));
static_assert(sound_words("", MostTags) && !sound_words("a, b, a", MostTags) && !sound_words("a, , b", MostTags));

// A file has a space between two words, and a build a comma. Beyond the last place that has a number there is none.
constexpr std::string_view Spaces = "calm wild tired";
static_assert(words_in(Three) == 3 && words_in(Spaces) == 3 && words_in("") == 0 && words_in(Most) == 15);
static_assert(word_in(Three, 2) == "tired" && word_in(Spaces, 1) == "wild" && word_in(Spaces, 3).empty());
static_assert(kind_in(Spaces, "tired") == 2 && tag_in(Spaces, "tired") == 4 && kind_in(Spaces, "") == NoKind);
static_assert(kind_in(Spaces, "calm wild") == NoKind && tags_in(Spaces, "tired calm") == 5);
static_assert(tag_in("a b c d e f g h i j k l m n o p", "p") == NoTag);

// What an effect or a change asks for: all of its tags, and nothing asked is nothing. A word that is not there leaves its mark
// beside those that are.
static_assert(asked_in(Three, "") == 0 && asked_in(Three, "wild, tired") == 6 && asked_in(Three, "wild, sings") == (2 | NoTag));
static_assert(asked_in({Three, Spaces}, {.kind = "wild"}).kind == 1 && asked_in({Three, Spaces}, {.kind = "wild"}).tags == 0);
static_assert(asked_in({Three, Spaces}, {.tags = "calm"}).kind == NoKind && asked_in({Three, Spaces}, {.tags = "calm"}).tags == 1);
constexpr uint16_t tag_of(std::string_view words)
{
    return asked_in(TagWords, words);
}

// No eye answers to an unlisted word: neither one that has nothing, nor one that has everything there is.
static_assert(!is_kind(eye(0), kind_of("unheard_of")) && !is_kind(eye(NoKind), kind_of("unheard_of")));
static_assert(!has_tags(eye(0), tag_of("unheard_of")) && !has_tags(eye(0, 0x7fff), tag_of("unheard_of")));
static_assert(!has_tags(eye(0, tags_of("unheard_of")), tag_of("unheard_of")));
static_assert(is_kind(eye(1), 1) && !is_kind(eye(1), 0) && !is_kind(eye(NoKind), 0));
// All of the tags that are asked for, and nothing asked is every eye.
static_assert(has_tags(eye(0, 5), 5) && has_tags(eye(0, 5), 4) && !has_tags(eye(0, 5), 6) && has_tags(eye(0), 0));

#if defined(WORDS_FEW)
static_assert(kind_of("calm") == 0 && kind_of("wild") == 1 && kind_of("tomoe") == NoKind);
static_assert(tag_of("glows") == 1 && tag_of("bleeds") == NoTag && tags_of("bleeds, glows") == 1);
#elif defined(WORDS_NONE)
static_assert(names_in(KindWords) == 0 && names_in(TagWords) == 0);
static_assert(kind_of("tomoe") == NoKind && tag_of("bleeds") == NoTag && tags_of("bleeds") == 0);
#else
static_assert(kind_of("tomoe") == 0 && kind_of("rinnegan") == 3 && kind_of("calm") == NoKind);
static_assert(tag_of("bleeds") == 1 && tag_of("kamui") == 2 && tags_of("kamui, glows") == 2);
static_assert(tag_of("bleeds, kamui") == 3 && !has_tags(eye(0, 0x7fff), tag_of("bleeds, glows")));
#endif

// Each kind pays what its line says. A kind beyond the table pays as the last one, and so does an eye without a kind.
void prices()
{
    Habits habits;
    for (int i = 0; i < characters::Kinds; ++i) habits.powers[i].pace = float(i + 1);
    for (int kind = 0; kind <= NoKind; ++kind)
        assert(habits.power(uint8_t(kind)).pace == float(kind < characters::Kinds ? kind + 1 : characters::Kinds));
}

// The way from a lesser kind to a greater one is forward, and between two of a kind the list of the eyes decides. That
// holds without any kinds too.
void order()
{
    const std::array all{eye(1), eye(0), eye(1), eye(NoKind), eye(NoKind)};
    assert(upward(all[1], all[0]) == Way::Forward && upward(all[0], all[1]) == Way::Backward);
    assert(upward(all[0], all[2]) == Way::Forward && upward(all[2], all[0]) == Way::Backward);
    assert(upward(all[3], all[4]) == Way::Forward && upward(all[4], all[3]) == Way::Backward);
    assert(upward(all[2], all[3]) == Way::Forward);
}

}  // namespace

int main()
{
    prices();
    order();
    std::printf("kinds: %.*s; tags: %.*s\n", int(KindWords.size()), KindWords.data(), int(TagWords.size()), TagWords.data());
}
