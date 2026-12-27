/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// A pack is taken from a file (take_words.h): what the effects and the changes ask for is looked up in its words, and
// the numbers of the build count no more. The test is built twice: with the lists of the watch as it comes, and with the
// same words in an order that makes no sense. It takes one file after the other, and asks who is for which eye, against the
// words with which each eye was drawn. That the lives and the pictures are the same too is told by the films of
// eye_styles_test: the tests eye_taken_same_*.
#undef NDEBUG  // The checks stay in, whatever the build is.
#include "eye_pictures.h"
#include "taken.h"
#include <cstdio>
#include <map>

using namespace eyes;
using changes::Roster;

namespace {

// The words of an eye as the build has them, from its table.
std::string kind_word(int eye)
{
    const uint8_t kind = designs()[eye].kind;
    return kind == NoKind ? "" : std::string(word_in(KindWords, kind));
}
bool drawn_with(int eye, std::string_view tag)
{
    return has_tags(designs()[eye], tag_in(TagWords, tag));
}

const Change* pick(const std::vector<EyeDesign>& eyes, int from, int to)
{
    return &Roster::pick(eyes[from], eyes[to]).change;
}

// Who asks for a word gets the eyes of that word, if the file has it, and none if not.
void takes(const WordLists& lists)
{
    take_words(lists);
    const std::vector<EyeDesign> eyes = as_in_a_file(designs(), lists);
    const auto has = [](std::string_view list, std::string_view word) { return kind_in(list, word) != NoKind; };
    const bool tomoe = has(lists.kinds, "tomoe"), mangekyo = has(lists.kinds, "mangekyo"), kamui = has(lists.tags, "kamui");
    const Blood blood;
    int bled = 0, told = 0;
    std::map<const Change*, int> taken;
    for (int from = 0; from < int(eyes.size()); ++from) {
        const bool bleeds = has(lists.tags, "bleeds") && drawn_with(from, "bleeds");
        need(blood.fits(eyes[from]) == bleeds, std::string("blood asks for the word of the file, for ") + design_file(from));
        bled += bleeds;
        for (int to = 0; to < int(eyes.size()); ++to) {
            if (from == to) continue;
            const auto is = [&](const char* word) { return int(kind_word(from) == word) + int(kind_word(to) == word); };
            // As the changes of this build stand in their list: the first that is for the two eyes.
            const Change* const change = pick(eyes, from, to);
            const Change* expected     = nullptr;
            if (!eyes[from].white || !eyes[to].white) expected = &changes::Ripples::How;
            else if (tomoe && is("tomoe") == 2) expected = &changes::Tomoe::How;
            else if (tomoe && is("tomoe") == 1) expected = &changes::Awakening::How;
            else if (contains(eyes[from], eyes[to]) || contains(eyes[to], eyes[from])) expected = &changes::Eternal::How;
            else if (kamui && (drawn_with(from, "kamui") || drawn_with(to, "kamui"))) expected = &changes::Kamui::How;
            else if (!(mangekyo && is("mangekyo") == 2) || change != &changes::Snap::How) expected = &changes::Rings::How;
            need(expected == nullptr || change == expected,
                 std::string("the change asks for the words of the file, from ") + design_file(from) + " to " + design_file(to));
            // The lesser kind is the one that stands before the other in the file.
            const uint8_t a = kind_in(lists.kinds, kind_word(from)), b = kind_in(lists.kinds, kind_word(to));
            if (a != b && change == &changes::Awakening::How)
                need(Roster::pick(eyes[from], eyes[to]).backward == (b < a), "and it runs from the lesser kind of the file"), ++told;
            ++taken[change];
        }
    }
    need((bled > 0) == has(lists.tags, "bleeds") && (taken[&changes::Tomoe::How] > 0) == tomoe &&
             (taken[&changes::Awakening::How] > 0) == tomoe && (told > 0) == tomoe && (taken[&changes::Kamui::How] > 0) == kamui &&
             (taken[&changes::Snap::How] > 0) == mangekyo,
         "this test sees each of those that ask for a word");
    need(words_taken().kinds == lists.kinds && words_taken().tags == lists.tags, "whoever asks is told the words of the file");
    std::printf("%.*s; %.*s: %d eyes bleed, %d pairs of eyes with kamui, %d with a snap\n", int(lists.kinds.size()),
                lists.kinds.data(), int(lists.tags.size()), lists.tags.data(), bled, taken[&changes::Kamui::How],
                taken[&changes::Snap::How]);
}

}  // namespace

int main()
{
    // Before a file is taken the numbers are those of the build.
    need(Blood::numbers() == asked_in(TagWords, "bleeds") && words_taken().kinds == KindWords, "at first the words are those of the build");
    takes(BuildWords);
    takes({"tomoe mangekyo eternal rinnegan", "bleeds kamui"});
    // Tags in another order, and one more. Kinds with another one before them, and without one of them.
    takes({"tomoe mangekyo eternal rinnegan", "kamui sings bleeds"});
    takes({"calm tomoe mangekyo eternal rinnegan", "kamui"});
    takes({"mangekyo eternal rinnegan", "bleeds"});
    takes({"rinnegan eternal mangekyo tomoe", "sings glows kamui bleeds"});
    // None of the words, and no words at all: nobody who asks for one gets an eye.
    takes({"calm wild", "sings"});
    takes({"", ""});
    // And back: nothing is left of the files before.
    takes(BuildWords);
    std::puts("ok");
}
