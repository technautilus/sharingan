/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "../../main/apps/app_eyes/engine/model/rhythm.h"
#include "../../main/apps/app_eyes/engine/play/track.h"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <string_view>
#include <utility>

using namespace eyes::play;

// The words of a description (engine/play/track.h) in the order of their numbers, from 0 on. A pack file says a
// word by its number, so what stands here never changes: a new word goes to the end of its list, there and here.
namespace {

// The name that the compiler has for a number, "Glow", or nothing if there is no such word: then it writes a cast.
template <auto Word>
constexpr std::string_view name()
{
    std::string_view text = __PRETTY_FUNCTION__;
    text                  = text.substr(text.find("Word = ") + 7);
    text                  = text.substr(0, text.find_first_of(";]"));
    return text[0] == '(' ? std::string_view() : text.substr(text.rfind(':') + 1);
}
static_assert(name<Channel::Glow>() == "Glow" && name<Channel(0xff)>().empty());

template <typename Word, std::size_t... Numbers>
std::string words(std::index_sequence<Numbers...>)
{
    std::string all;
    const auto add = [&](std::size_t number, std::string_view word) {
        if (!word.empty()) all += (all.empty() ? "" : " ") + std::to_string(number) + ":" + std::string(word);
    };
    (add(Numbers, name<Word(Numbers)>()), ...);
    return all;
}

template <typename Word>
void keeps(const char* list, const char* kept)
{
    const std::string has = words<Word>(std::make_index_sequence<256>());
    if (has == kept) return;
    std::printf(
        "Not kept: the numbers of %s are\n  %s\nand must be\n  %s\nand what is new comes after these, here too.\n",
        list, has.c_str(), kept);
    std::exit(1);
}

}  // namespace

int main()
{
    keeps<Channel>("Channel",
                   "0:Split 1:Glow 2:Near 3:Tight 4:Turn 5:Upper 6:Lower 7:LookX 8:LookY 9:Smile 10:Slant 11:Dim "
                   "12:Dark 13:Pupil");
    keeps<Mix>("Mix", "0:Add 1:Most 2:Step");
    keeps<Per>("Per", "0:Second 1:Pace 2:Key");
    keeps<Cut>("Cut", "0:Rest 1:Finish");
    keeps<Curve>("Curve", "0:Spring 1:Settle");
    keeps<Character>("Character", "0:None 1:StareNear 2:StareTight 3:SettlePace");
    keeps<Motion>("Motion", "0:None 1:Burst 2:Flow");
    // A new word of the lists above makes this one more, there and here: the head of a file says it, and so an engine
    // without that word refuses the file.
    static_assert(Vocabulary == 2);
    // And which of them came with which number, for the head of a file.
    for (const Channel channel : Channels)
        if (words_of(channel) != (channel == Channel::Pupil ? 2u : 1u)) return std::puts("a word has another vocabulary"), 1;
    // The file says this word too, but it is none of a description.
    keeps<eyes::At30>("At30", "0:Never 1:Heavy 2:Always");
    std::puts("ok");
}
