/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// The log of the watch for a test on the computer: it keeps what was said last, without its tag. The values are only kept
// if they are texts.
#pragma once
#include <string>
#include <type_traits>

inline std::string chip_said;
inline std::string chip_all_said;  // Every line since the test has emptied it.
inline int chip_errors = 0;

namespace mclog {

template <typename... Values>
void tagInfo(const char*, const char* form, const Values&... values)
{
    chip_said = form;
    ([&] { if constexpr (std::is_convertible_v<Values, const char*>) chip_said += std::string(" ") + values; }(), ...);
    chip_all_said += chip_said + "\n";
}
template <typename... Values>
void tagError(const char* tag, const char* form, const Values&... values)
{
    tagInfo(tag, form, values...);
    ++chip_errors;
}

}  // namespace mclog
