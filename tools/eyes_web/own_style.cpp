/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "own_eyes.h"
#include "own_style.h"
// The rules of a style and the eye in a given pose are those of the tests.
#include "../../tests/eye_pictures.h"
#include "../../tests/eye_style_rules.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string_view>
#include <utility>

namespace eyes::own {

namespace {

// What the table leaves to the list that it is made from: the name of a number in a file, and how the value has what the
// file says. The outline has neither: its nine fields are one line of a file.
struct Said {
    int number;
    const char* name;
    float (*read)(float);
};
constexpr Said Outlined{0, "", [](float as_written) { return as_written; }};
constexpr Said InFiles[] = {
#define EYES_ONE(number, type, name, Name, own, read, unit, least, greatest, text)                                     \
    {number, #Name, [](float as_written) -> float { return read(as_written); }},
    EYES_STYLE_NUMBERS(EYES_ONE)
#undef EYES_ONE
};
const Said& said_of(const StyleField& field)
{
    for (const Said& one : InFiles)
        if (one.number == field.number) return one;
    return Outlined;
}

// How small and how large a field can be. A single eye can be smaller than the pattern of its pack, and not larger: so the
// size of the iris has a range of its own in each pack (size_of() in engine/kinds/style.h).
std::pair<float, float> range(const StyleField& field)
{
    const float pack = pack_style().iris_size;
    if (field.place == offsetof(Style, iris_size)) return {styles::OwnSizeLeast * pack, pack};
    return {field.least, field.greatest};
}

// The faces of the lids (faced() in engine/kinds/outline.h) have no controls on the page. One that a style gives stays
// as it is. Any other one follows the lids at rest: for the page it is all 0.
bool of_a_face(const StyleField& field)
{
    return field.place >= offsetof(Style, shape) + offsetof(Outline, smile_lower) &&
           field.place < offsetof(Style, shape) + sizeof(Outline);
}

// An outline with only those of its faces that were not made from its lids at rest.
Outline given(Outline outline)
{
    Outline bare       = outline;
    const auto nothing = [](auto&... part) { ((part = {}), ...); };
    nothing(bare.smile_lower, bare.smile_shut, bare.worried_upper, bare.angry_upper, bare.smile_corners, bare.worried_corners);
    const Outline made = faced(bare);
    const auto drop    = [&](auto... parts) {
        ((std::memcmp(&(outline.*parts), &(made.*parts), sizeof(made.*parts)) == 0 ? void(outline.*parts = {})
                                                                                   : void()),
         ...);
    };
    drop(&Outline::smile_lower, &Outline::smile_shut, &Outline::worried_upper, &Outline::angry_upper,
         &Outline::smile_corners, &Outline::worried_corners);
    return outline;
}

// The shortest number that gives this value when it is read.
std::string written(const Said& said, float value)
{
    char text[32];
    for (int digits = 1; digits <= 9; ++digits) {
        std::snprintf(text, sizeof text, "%.*g", digits, double(value) / double(said.read(1.0f)));
        if (said.read(std::strtof(text, nullptr)) == value) break;
    }
    return text;
}
std::array<float, 3> values(const Style& style, const StyleField& field)
{
    std::array<float, 3> all{};
    const auto* at = reinterpret_cast<const unsigned char*>(&style) + field.place;
    if (field.bytes())
        std::copy_n(at, field.numbers(), all.begin());
    else
        std::memcpy(all.data(), at, field.numbers() * sizeof(float));
    return all;
}

}  // namespace

std::string fields()
{
    constexpr const char *Types[] = {"number", "flag", "colour", "point", "arc", "count"},
                         *Units[] = {"none", "iris", "screen", "part", "times", "colour", "seconds"};
    std::string all;
    for (const StyleField& field : StyleFields) {
        const Said& said     = said_of(field);
        const auto quoted    = [](std::string_view text) { return "\"" + std::string(text) + "\""; };
        const float one      = said.read(1.0f);
        const auto in_a_file = [&](float value) {
            char text[32];
            std::snprintf(text, sizeof text, "%.6g", double(value) / double(one));
            return std::string(text);
        };
        all += (all.empty() ? "" : ",\n") + ("{\"number\": " + std::to_string(field.number)) +
               ", \"name\": " + quoted(field.name) + ", \"file\": " + quoted(said.name) +
               ", \"type\": " + quoted(Types[int(field.type)]) +
               ", \"unit\": " + quoted(one != 1.0f ? "pixels" : Units[int(field.unit)]) +
               ", \"least\": " + in_a_file(range(field).first) + ", \"greatest\": " + in_a_file(range(field).second) +
               ", \"pull\": [" + in_a_file(PullLeast) + ", " + in_a_file(PullMost) +
               "], \"face\": " + (of_a_face(field) ? "true" : "false") + ", \"text\": " + quoted(field.text) + "}";
    }
    return "[" + all + "]";
}

std::string numbers(const Style& style)
{
    Style asked = style;
    asked.shape = given(style.shape);
    std::string all;
    for (const StyleField& field : StyleFields) {
        const auto value = values(asked, field);
        const Said& said = said_of(field);
        std::string text;
        if (field.type == StyleField::Type::Flag) {
            text = value[0] != 0.0f ? "true" : "false";
        } else if (field.type == StyleField::Type::Colour) {
            char hex[16];
            std::snprintf(hex, sizeof hex, "\"#%02x%02x%02x\"", unsigned(value[0]), unsigned(value[1]), unsigned(value[2]));
            text = hex;
        } else {
            for (int i = 0; i < field.numbers(); ++i) text += (i ? ", " : "") + written(said, value[i]);
            if (field.numbers() > 1) text = "[" + text + "]";
        }
        all += (all.empty() ? "\"" : ", \"") + std::string(field.name) + "\": " + text;
    }
    return "{" + all + "}";
}

void write(Style& style, int number, const std::array<float, 3>& as_written)
{
    for (const StyleField& field : StyleFields) {
        if (field.number != number) continue;
        // What is made from the lids is made anew behind it.
        const bool outline = field.place < offsetof(Style, shape) + sizeof(Outline);
        if (outline) style.shape = given(style.shape);
        auto* to = reinterpret_cast<unsigned char*>(&style) + field.place;
        for (int i = 0; i < field.numbers(); ++i) {
            const float value = said_of(field).read(as_written[i]);
            if (field.type == StyleField::Type::Flag)
                to[i] = value != 0.0f;
            else if (field.bytes())
                to[i] = uint8_t(std::clamp(value, 0.0f, 255.0f));
            else
                std::memcpy(to + i * sizeof(float), &value, sizeof(float));
        }
        if (outline) style.shape = faced(style.shape);
    }
}

std::string wrong(const Style& style, bool all, const Style& pack)
{
    std::string first;
    const auto need = [&](bool kept, const std::string& words) {
        if (!kept && first.empty()) first = words;
    };
    style_in_ranges(style, need);
    if (!all || !first.empty()) return first;
    need(styles::pack_size_fits(pack), "IrisSize is " + said(pack.iris_size) + ". The style of a pack may have " +
                                           said(styles::PackSizeLeast) + " to " + said(styles::PackSizeMost) + ".");
    const auto size   = styles::size_of(pack, style);
    need(size != styles::SizeOf::Larger, "IrisSize is " + said(style.iris_size) + ", and the style of the pack has " +
                                             said(pack.iris_size) + ". A single eye can be smaller than its pack, not larger.");
    need(size != styles::SizeOf::Small, "IrisSize is " + said(style.iris_size) + ". A single eye can be as small as " +
                                            said(styles::OwnSizeLeast * pack.iris_size) + " in this pack, not smaller.");
    need(size != styles::SizeOf::NoWhite, "without WholeEye an eye cannot have an IrisSize of its own.");
    need(styles::halo_fits(pack.iris_size, style), "HaloReach is " + said(style.halo_reach) +
                                                       ". In this pack it can be " +
                                                       said(styles::HaloMost / pack.iris_size - 1.0f) + " at most.");
    need(styles::blood_fits(style),
         "two streaks of blood stand too near to each other: they need " + said(styles::BloodApart) +
             " radii between them. Fewer BloodStreaks, thinner ones, or BloodLeft and BloodRight further apart.");
    need(styles::ends_fit(style), "with Round the line has no tips: make TipIn, TipOut and TipOutDrop 0.");
    // The rules count in the pixels of the screen: so they are asked at the size of that pack, which is not shown yet.
    const AsPack size_of_pack(pack);
    if (first.empty()) style_well_shaped(style, need);
    return first;
}

Style drawable(Style style)
{
    const Style& pack = pack_style();
    const auto size   = styles::size_of(pack, style);
    if (size == styles::SizeOf::Small) style.iris_size = styles::OwnSizeLeast * pack.iris_size;
    if (size == styles::SizeOf::Larger || size == styles::SizeOf::NoWhite) style.iris_size = pack.iris_size;
    return style;
}

void posed(int eye, int arc, std::vector<uint16_t>& picture)
{
    const Style& style = styles::of(designs()[eye]);
    std::string_view name;
    for (const StyleField& field : StyleFields)
        if (field.number == arc) name = field.name;
    // At the number of its rest a lid lies on its arc of rest, and there the glare moves it to that of the glare.
    Life::Pose pose{.upper = style.upper_rest, .lower = style.lower_rest, .white = 1.0f};
    if (name.starts_with("wide")) pose.upper = pose.lower = 0.0f;
    if (name.starts_with("glare")) pose.glare = 1.0f;
    if (name.starts_with("shut")) pose.upper = 1.0f;
    heighten(pose, 1.0f);  // With all of its white an eye has all of its height.
    PosedEye(eye).draw(pose, picture);
}

}  // namespace eyes::own
