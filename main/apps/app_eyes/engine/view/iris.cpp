/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "iris.h"
#include "fast_math.h"
#include "panel.h"
#include "../../choice.h"
#include "../model/sized.h"
#include EYES_FILE(../../effects, effects)
#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

namespace eyes {

namespace {

constexpr float RimTo     = 229.0f;  // The iris is black from here on.
constexpr float MiddleAt  = 0.55f;   // Of the radius: the brightest place.
constexpr float Spread    = 0.45f;  // Width of the front of new colours, in radii.

float smooth(float part)
{
    part = std::clamp(part, 0.0f, 1.0f);
    return part * part * (3.0f - 2.0f * part);
}

// How much of a pixel of the screen lies inside this radius.
float inside(float distance, float radius, float size = pattern_size())
{
    return std::clamp((radius - distance) * size + 0.5f, 0.0f, 1.0f);
}

// Whether an eye of the build has a white and no line around its iris: a switch of the build like Sized (sized.h).
constexpr bool has_no_line(const Style& style)
{
    return style.whole_eye && style.rim_line == 0.0f;
}
constexpr bool Unlined = styles::Live || std::any_of(styles::All.begin(), styles::All.end(), has_no_line);

// Without a line the iris goes over into the white in the last pixel of the screen before the white begins, at Edge.
// This much of a distance there is iris, 0..256. The white has the rest, so nothing dark lies between them.
[[maybe_unused]] uint16_t met(float distance, float edge, float each)
{
    return uint16_t(256.0f * std::clamp((edge - distance) * each, 0.0f, 1.0f));
}

// How much light a distance has where the eye is seen as a whole: all of it, up to the black line around the iris.
// The line is so wide, in parts of the radius of the screen.
uint16_t lined(float distance, float line)
{
    return uint16_t(256.0f * inside(distance, Radius - line * Radius / pattern_size()));
}

// The same around an eye with a size of its own, where a pixel of the pattern is so many pixels of the screen: the
// line is as wide on the screen as its style says, and its edge is a pixel of the screen.
[[maybe_unused]] uint16_t lined(float distance, float line, float each)
{
    return uint16_t(256.0f * std::clamp((Radius - line * Radius / each - distance) * each + 0.5f, 0.0f, 1.0f));
}

struct Light {
    float r, g, b;
};

template <typename Colour>
Light mix(const Colour& a, const Colour& b, float part)
{
    return {a.r + (b.r - a.r) * part, a.g + (b.g - a.g) * part, a.b + (b.b - a.b) * part};
}

Rgb round(const Light& light, float part)
{
    return {uint8_t(light.r * part + 0.5f), uint8_t(light.g * part + 0.5f), uint8_t(light.b * part + 0.5f)};
}

Rgb mixed(const Rgb& from, const Rgb& to, int part)
{
    return Rgb{uint8_t(from.r + ((int(to.r) - from.r) * part >> 8)), uint8_t(from.g + ((int(to.g) - from.g) * part >> 8)),
               uint8_t(from.b + ((int(to.b) - from.b) * part >> 8))};
}

// A colour that glows: so much of the way to a white as light as its strongest part, 0..256. Black stays black.
Rgb heated(const Rgb& colour, int part)
{
    const int most = std::max({colour.r, colour.g, colour.b});
    return Rgb{uint8_t(colour.r + ((most - colour.r) * part >> 8)), uint8_t(colour.g + ((most - colour.g) * part >> 8)),
               uint8_t(colour.b + ((most - colour.b) * part >> 8))};
}

// The rings of an eye go on beyond the last one, as far from each other as they are on the average. The tables ask
// for every step of theirs, and the watch is slow at dividing: so the distance is found once, with its inverse.
struct Onward {
    float gap = 0.0f, each = 0.0f;
#ifdef EYES_STYLES_LIVE
    // What the compiler knows of any other build is found once for a table, too: the size, and how far a pixel of the
    // screen reaches in the pattern. And a ring that lies behind is not asked any more: a table goes outward, as the
    // rings do. So many are behind.
    float size = pattern_size(), pixel = 1.0f / size;
    mutable std::size_t passed = 0;
#endif

    Onward() = default;  // None goes on.
    explicit Onward(const EyeDesign& design)
    {
        if (design.rings.size() < 2) return;
        gap  = (design.rings.back().radius - design.rings.front().radius) / float(design.rings.size() - 1);
        each = 1.0f / gap;
    }
    // Another table begins, further in.
    void begin() const
    {
#ifdef EYES_STYLES_LIVE
        passed = 0;
#endif
    }
};

// How much light the rings of an eye leave at a distance, and its pupil. With those that go on beyond the last one,
// if they are given. In a build that is given its size something is always given: one that has none to go on.
float ringed(const EyeDesign& design, float d, const Onward* onward)
{
    // A ring takes no light further from it than half of its width and half a pixel of the screen. The tables ask
    // every ring for every step of theirs, and nearly all of them are further away than that: twice as far, they
    // are not asked, and the answer is the same to the last bit.
#ifdef EYES_STYLES_LIVE
    const float Size = onward->size, Reach = onward->pixel;
#else
    static constexpr float Size = pattern_size(), Reach = 1.0f / pattern_size();
#endif
    float part = 1.0f;
    const auto ring = [&](float radius, const Ring& like) {
        if (std::fabs(d - radius) > like.width / 2 + Reach) return;
        const float cover = inside(d, radius + like.width / 2, Size) - inside(d, radius - like.width / 2, Size);
        part *= 1.0f - cover * like.strength;
    };
#ifdef EYES_STYLES_LIVE
    std::size_t& at = onward->passed;
    while (at < design.rings.size() && d - design.rings[at].radius > design.rings[at].width / 2 + Reach) ++at;
    for (const Ring& one : design.rings.subspan(at)) ring(one.radius, one);
#else
    for (const Ring& one : design.rings) ring(one.radius, one);
#endif
    if (onward && onward->gap > 0.0f) {
        // The nearest of them: no other one reaches this far.
        const Ring& last = design.rings.back();
        const int next   = int((d - last.radius) * onward->each + 0.5f);
        if (next >= 1) ring(last.radius + float(next) * onward->gap, last);
    }
    if (design.pupil > 0.0f) part *= 1.0f - inside(d, design.pupil, Size);
    return part;
}

}  // namespace

Iris::Iris()
{
    // The rim is dark whatever the colours do: it is not pressed together with them.
    for (int s = RimStep; s < Steps; ++s) {
        _rim[s - RimStep]  = uint16_t(256.0f * (1.0f - smooth((distance(s) - RimFrom) / (RimTo - RimFrom))));
        _line[s - RimStep] = lined(distance(s), _style->rim_line);
        if constexpr (Unlined) {
            if (has_no_line(*_style)) _line[s - RimStep] = met(distance(s), RimEdge, pattern_size());
        }
    }
    // The front is a black line. Behind it the waves get weaker, and the last one ends where the table does.
    for (int i = 0; i < EdgeSteps; ++i) _dark[i] = uint16_t(256 * (i + 1) / (EdgeSteps + 1));
    for (int i = 0; i < WaveSteps; ++i) {
        const float behind = float(i) / StepsEach;
        const float line   = std::exp(-behind * behind / (feel::FrontLine * feel::FrontLine));
        const float wave   = 0.5f - 0.5f * std::cos(behind * (2.0f * std::numbers::pi_v<float> / feel::WaveLength));
        const float fade   = std::exp(-behind / feel::WaveFade) * smooth(float(WaveSteps - i) / (WaveSteps / 4));
        const float dark   = std::max(line, feel::WaveDepth * wave * fade);
        _dark[EdgeSteps + i] = uint16_t(256.0f * dark);
    }
}

Rgb Iris::base(int s) const
{
    if (_progress >= 1.0f) return _to.base[s];
    if (_colours == Colours::Spread) return mixed(_from.base[s], _to.base[s], int(256.0f * arrived(s)));

    // Inside the front are the colours in their places: the new ones if it runs out, the old ones if it runs in.
    const Rgb* const inside  = (_inward ? _from : _to).base.data();
    const Rgb* const outside = (_inward ? _to : _from).base.data();
    const int behind         = _front - s;
    if (behind >= WaveSteps) return inside[s];
    static constexpr Rgb Black{0, 0, 0};
    if (behind >= 0) return mixed(inside[s], Black, _dark[EdgeSteps + behind] * _depth >> 8);
    // Beyond it, all the colours of the other eye lie between the front and the rim: each comes from a step that is
    // nearer to the middle.
    const int source  = std::min((-behind * _squeeze) >> 12, Steps - 1);
    const Rgb pressed = mixed(outside[source], _soft[source], _softness);
    return behind >= -EdgeSteps ? mixed(pressed, Black, _dark[EdgeSteps + behind] * _depth >> 8) : pressed;
}

Rgb Iris::swollen(int s, const Rgb& colour) const
{
    // The edge of the pupil is a pixel wide.
    const int light = 256 - _swell_part * std::min(_swell - s, StepsEach) / StepsEach;
    return {uint8_t(colour.r * light >> 8), uint8_t(colour.g * light >> 8), uint8_t(colour.b * light >> 8)};
}

Rgb Iris::darkened(int s, const Rgb& colour) const
{
    const int light = 256 - std::min(_night - s, DuskSteps) * (256 / DuskSteps);
    return {uint8_t(colour.r * light >> 8), uint8_t(colour.g * light >> 8), uint8_t(colour.b * light >> 8)};
}

Rgb Iris::core(int s) const
{
    const Rgb& from = _from.core[s];
    const Rgb& to   = _to.core[s];
    if (_progress >= 1.0f) return to;
    const int part = _colours == Colours::Spread ? int(256.0f * arrived(s)) : int(256.0f * _progress);
    return Rgb{uint8_t(from.r + ((int(to.r) - from.r) * part >> 8)), uint8_t(from.g + ((int(to.g) - from.g) * part >> 8)),
               uint8_t(from.b + ((int(to.b) - from.b) * part >> 8))};
}

float Iris::arrived(int step) const
{
    // Without a division: it would be a slow one for every step.
    return smooth((_progress * (1.0f + Spread) - distance(step) * (1.0f / Radius)) * (1.0f / Spread));
}

void Iris::show(const EyeDesign& design, Colours colours, bool inward)
{
    // What is on the screen now. From the rim inwards, as pressed colours are read from steps nearer to the middle.
    for (int s = Steps - 1; s >= 0; --s) _from.base[s] = s < _swell ? swollen(s, base(s)) : base(s);
    for (int s = 0; s < CoreSteps; ++s) _from.core[s] = core(s);
    _wide    = _swell > WideSwell || (_wide && _progress < 1.0f);
    _swell   = 0;  // It is in those colours now.
    ++_shown;
    _design  = &design;
    _colours = colours;
    _inward  = inward;
    set(0.0f, _light, _phase, _hurry);

    // Between two stops the colour goes evenly from the one to the other. The watch is slow at dividing: once for
    // each stop, and not for each step.
    std::size_t stop  = 0;
    float each        = 0.0f;
    const auto stepped = [&](float place) {
        const auto& stops = design.stops;
        while (stop < stops.size() && stops[stop].at <= place) {
            ++stop;
            if (stop < stops.size()) each = 1.0f / std::max(stops[stop].at - stops[stop - 1].at, 1e-4f);
        }
        const Stop& from = stops[stop == 0 ? 0 : stop - 1];
        return stop == 0 || stop == stops.size() ? mix(from.colour, from.colour, 0.0f)
                                                 : mix(from.colour, stops[stop].colour, (place - from.at) * each);
    };
    const Onward none;
    for (int s = 0; s < Steps; ++s) {
        const float d     = distance(s);
        const float place = d / Radius;
        const Light plain = mix(design.outer, design.middle, 0.5f);
        const float core  = design.core_out > 0.0f ? inside(d, design.core_out) - inside(d, design.core_in) : 0.0f;
        Light light       = !design.stops.empty() ? stepped(place)
                            : place < MiddleAt    ? mix(design.inner, design.middle, smooth(place / MiddleAt))
                                                  : mix(design.middle, design.outer, (place - MiddleAt) / (1.0f - MiddleAt));
        // The ring that stays red has its colour here too. Where two black shapes meet in it, no line can be seen.
        light = mix(light, plain, core);
        _to.base[s] = round(light, ringed(design, d, styles::Live ? &none : nullptr));

        if (s >= CoreSteps) continue;
        _to.core[s] = round(plain, core);
    }
    if (colours != Colours::Ripples) return;
    // What the front presses together, with every step as the mean of those around it.
    constexpr int Around   = int(feel::SoftWidth) * StepsEach;
    const auto& outside    = (inward ? _to : _from).base;
    int r = 0, g = 0, b = 0, count = 0;
    const auto add = [&](int s, int sign) {
        if (s < 0 || s >= Steps) return;
        r += sign * outside[s].r, g += sign * outside[s].g, b += sign * outside[s].b, count += sign;
    };
    for (int s = 0; s < Around; ++s) add(s, 1);
    for (int s = 0; s < Steps; ++s) {
        add(s + Around, 1);
        _soft[s] = {uint8_t(r / count), uint8_t(g / count), uint8_t(b / count)};
        add(s - Around, -1);
    }
}

void Iris::whole(float part)
{
    const int whole = int(256.0f * std::clamp(part, 0.0f, 1.0f));
    // The eye beyond the rim is that of the pattern that is shown when its light comes up.
    if (whole > 0 && _whole == 0 && _beyond_of != _design && _design) lookBeyond();
    _whole = _beyond_of ? whole : 0;
}

void Iris::lookBeyond()
{
    const EyeDesign& design = *_design;
    ++_shown;
    _beyond_of = _design;
    _ringed    = !design.white && design.rings.size() >= 2;
    // The white and the black line around the iris are those of the style that the iris wears now.
    // Around an eye with a size of its own both are made for that size: the pattern is drawn that much smaller when
    // the white is there. So many pixels of the screen is a pixel of the pattern then.
    const float each = styles::Sized ? pattern_size() * (1.0f + styles::larger(*_style)) : pattern_size();
    if (renewed())
        for (int s = RimStep; s < Steps; ++s) {
            if constexpr (styles::Sized)
                _line[s - RimStep] = lined(distance(s), _style->rim_line, each);
            else
                _line[s - RimStep] = lined(distance(s), _style->rim_line);
            if constexpr (Unlined) {
                if (has_no_line(*_style)) _line[s - RimStep] = met(distance(s), RimEdge, each);
            }
        }
    _outside   = _ringed ? design.middle : white();
    _glowing   = heated(design.middle, int(256.0f * styles::number_of<&Style::glow_heat>(*_style)));
    // Light on a white adds to it: each of red, green and blue goes as much of the way that is left to its most as
    // the light has of it. A white is so light that this alone would hardly show the colour of the halo: so it takes
    // some of that colour, too.
    const auto lit = [](int white, int light) { return uint8_t(white + (255 - white) * light / 255); };
    const Rgb lighter{lit(_outside.r, _glowing.r), lit(_outside.g, _glowing.g), lit(_outside.b, _glowing.b)};
    _aglow = mixed(lighter, _glowing, int(256.0f * styles::number_of<&Style::halo_tint>(*_style)));
    const Onward onward(design);
    for (int i = 0; i < int(_beyond.size()); ++i) {
        const float d = distance(Steps + i);
        // The white begins at the black line around the iris, with an edge of one pixel of the screen. Without a line it
        // has begun already, in the last pixel of the iris.
        float part = _ringed ? ringed(design, d, &onward) : std::min((d - Radius) * each, 1.0f);
        if constexpr (Unlined) {
            if (!_ringed && has_no_line(*_style)) part = 1.0f;
        }
        _beyond[i] = uint8_t(255.0f * part + 0.5f);
    }
    // An eye without a white is of one colour from the middle of the iris on, with its rings.
    const Light middle{float(design.middle.r), float(design.middle.g), float(design.middle.b)};
    onward.begin();
    for (int s = LiftStep; s < Steps; ++s) _lifted[s - LiftStep] = round(middle, ringed(design, distance(s), &onward));
}

void Iris::set(float progress, float light, float phase, bool hurry)
{
    _progress = progress;
    _light    = light;
    _phase    = phase;
    _hurry    = hurry && _swell <= WideSwell && !(_wide && progress < 1.0f);
    // The dark runs by many pixels in a picture, too.
    if constexpr (Effects::Dims) _hurry = _hurry && _night == 0;
    // Where the front of the ripples is. The colours beyond it are those of the whole eye, pressed together.
    constexpr int Reach = int(feel::Reach) * StepsEach;
    _front              = int(feel::front(progress, _inward) * StepsEach);
    _squeeze            = _front < Reach ? (Reach << 12) / (Reach - _front) : 0;
    _depth              = std::clamp((Reach - _front) * 256 / (int(feel::WaveEnd) * StepsEach), 0, 256);
    const float narrow  = _squeeze * (1.0f / 4096.0f);
    _softness = int(256.0f * std::clamp((narrow - feel::SoftFrom) / (feel::SoftFully - feel::SoftFrom), 0.0f, 1.0f));
}

// One half writes the two tables of the even rows, the other half those of the odd rows: each its inner part in
// one job and its outer part in another.
void Iris::make(int job)
{
    constexpr int FarCount  = Count - FarOffset;
    constexpr int FarBegin  = (NearRadius * NearRadius) >> FarShift;  // Nearer to the middle the fine table is used.
    const int half          = job % Halves;
    const bool second       = job >= Halves;
    // In a hurry a half writes one part only, in turns, and that is all the work of its first job.
    if (_hurry && second) {
        _wrote[job] = 0;
        return;
    }
    const int first         = half * 2;
    const uint32_t low = Thresholds[first], high = Thresholds[first + 1];

    // Each table is written from the middle outwards, up to the place where a step ends.
    struct Pair {
        uint16_t* even;
        uint16_t* odd;
        int at;
        void fill(int end, uint16_t a, uint16_t b)
        {
            for (; at < end; ++at) even[at] = a, odd[at] = b;
        }
    };
    Pair near{_base[first].data(), _base[first + 1].data(), 0};
    Pair far{near.even + FarOffset, near.odd + FarOffset, FarBegin};
    Pair core{_core[first].data(), _core[first + 1].data(), 0};

    // The inner part is all that the finer tables near the middle hold, and the outer part is the rest.
    const bool inner = _hurry ? _inner[half] : !second;
    const bool outer = _hurry ? !_inner[half] : second;
    if (!second) _inner[half] = !_inner[half];
    if (!inner) near.at = NearCount, core.at = CoreCount;
    // A part that was written from what the colours come from now needs only the pieces whose light has changed.
    const Source source{_shown, _progress, _swell, _swell_part, _whole, _heat};
    const bool inner_stands = inner && _made[half][0] == source, outer_stands = outer && _made[half][1] == source;
    if (inner) _made[half][0] = source;
    if (outer) _made[half][1] = source;
    // Where the inner part ends and the outer one begins, they share some places of the coarse table. An outer part
    // that is written alone takes them all with its first piece, which so never stands; and the inner part must write
    // them again after that. The first job of a half keeps count of this: the second one, which writes the outer
    // part of a picture that has both, leaves those places to the inner part.
    const bool taken = !second && _taken[half];
    if (!second) _taken[half] = !inner;
    bool taking      = !second && !inner;
    auto& lit        = _lit[half];
    auto& reached    = _reached[half];
    int wrote        = 0;
    // Whether a piece stands in the tables with this light. If not, it does after this update.
    const auto stands = [&](bool part, int piece, uint32_t light) {
        const bool first = std::exchange(taking, false);
        // A light at the end of what is kept never stands: it could be any light beyond.
        if (part && !first && light < UINT16_MAX && lit[piece] == light) return true;
        lit[piece] = uint16_t(std::min<uint32_t>(light, UINT16_MAX));
        ++wrote;
        return false;
    };
    uint32_t light   = 0;  // Of this piece of the iris,
    uint32_t gain    = 0;  // and with the dark rim.
    int reach        = 0;  // Of the red part: the inner part finds it.
    bool even        = false;  // An even tone: no thresholds.
    const auto write = [&](Pair& pair, int end, const Rgb& colour) {
        if (end <= pair.at) return false;
        uint32_t r = colour.r, g = colour.g, b = colour.b;
        if ((r | g | b) == 0 || gain == 0) {
            pair.fill(end, 0, 0);
            return false;
        }
        r = std::min<uint32_t>(r * gain, 65535), g = std::min<uint32_t>(g * gain, 65535);
        b = std::min<uint32_t>(b * gain, 65535);
        if (even) {
            pair.fill(end, pack(r, g, b), pack(r, g, b));
        } else {
            pair.fill(end, pack(r, g, b, low), pack(r, g, b, high));
        }
        return true;
    };
    // The eye as a whole: one without a white loses its dark rim, and is of one colour. The others get a white, and their
    // soft dark rim becomes a clean black line before it.
    const int whole   = _whole;
    const bool lifted = whole > 0 && _ringed;
    const bool lined  = whole > 0 && !_ringed;
    // A piece of the light lies all in the inner part or all in the outer one, and has a red part or none.
    static_assert(CoreSteps % LightEach == 0);
    EYES_FROM_SIZE int NearSteps = near_steps(pattern_size()), AllSteps = all_steps(pattern_size());
    // From the square of a step to 16 times that of the distance on the screen.
    EYES_FROM_SIZE int SquareFactor = square_factor(pattern_size());
    // The place in a table where a step ends: a place is 16 << shift of the squared distance at which the step ends,
    // and belongs to the step that holds its middle.
    const auto end = [&](int s, int shift, int count) {
        const int square = (s + 1) * (s + 1) * SquareFactor >> Finer, middle = 8 << shift;
        return square > middle ? std::min(((square - middle - 1) >> (shift + 4)) + 1, count) : 0;
    };
    // The outer part of a picture that has both begins where the inner part ends, wherever that job is by now.
    if (second) far.at = std::max(FarBegin, end(NearSteps - 1, FarShift, FarCount));
    const int swell = _swell;
    // The glow is hottest where the iris is brightest, and leaves the pupil and the rim as they are.
    constexpr int HotStep = int(MiddleAt * Steps), HotSteps = Steps - HotStep;
    const int heat        = _heat;
    const float shining   = Effects::Dims ? _light * _shine * _shade : _light * _shine;
    // An eye without an iris is one even tone, like the white beyond the rim.
    const bool bare = _bare.on && whole > 0;
    // An eye without an iris has nothing that could go dark.
    const int night = bare ? 0 : _night;
    // Without a line around the iris its last pixel is shared with the white, which has this colour and light there.
    const bool meets           = Unlined && lined && !bare && has_no_line(*_style);
    const Rgb white_there      = meets ? mixed(_outside, _aglow, _halo) : Rgb{};
    const uint32_t white_light = meets ? uint32_t(256.0f * _light * (whole * (1.0f / 256.0f))) * 255 >> 8 : 0;
    // The breath of light: so deep, and from one step to the next so much later.
    const float deep = styles::number_of<&Style::breath_deep>(*_style);
    const float lag  = styles::number_of<&Style::breath_lag>(*_style) / Radius;
    for (int s = inner ? 0 : NearSteps; s < (outer ? Steps : NearSteps); ++s) {
        if (s % LightEach == 0) {
            const float turn = (_phase - (s / StepsEach) * lag) * 2.0f * std::numbers::pi_v<float>;
            light            = uint32_t(256.0f * shining * (1.0f - deep * (0.5f - 0.5f * std::sin(turn))));
            if (bare && !_ringed) light = uint32_t(256.0f * _light * (whole * (1.0f / 256.0f))), even = true;
            const int piece = s / LightEach, last = std::min(s + LightEach, Steps) - 1;
            const bool lost = taken && s < NearSteps && end(last, FarShift, FarCount) > FarBegin;
            if (stands(!lost && (s < NearSteps ? inner_stands : outer_stands), piece, light)) {
                // On to its last step: the tables are written up to where that ends.
                s       = last;
                near.at = std::max(near.at, end(s, NearShift, NearCount));
                far.at  = std::max(far.at, end(s, FarShift, FarCount));
                if (s < CoreSteps) {
                    core.at = std::max(core.at, end(s, CoreShift, CoreCount));
                    if (reached[piece] != 0) reach = reached[piece];
                }
                continue;
            }
            if (s < CoreSteps) reached[piece] = 0;
        }
        gain = light;
        if (s >= RimStep && !bare) {
            const int rim = _rim[s - RimStep];
            const int to  = lifted ? 256 : lined ? _line[s - RimStep] : rim;
            gain          = light * uint32_t(rim + ((to - rim) * whole >> 8)) >> 8;
        }
        // Near the middle, and in a small eye everywhere, the steps are finer than the tables.
        const int near_end = end(s, NearShift, NearCount), far_end = end(s, FarShift, FarCount);
        if (near_end > near.at || far_end > far.at) {
            Rgb colour = s < swell ? swollen(s, base(s)) : base(s);
            if (lifted && !bare && s >= LiftStep) colour = mixed(colour, _lifted[s - LiftStep], whole);
            if constexpr (Effects::Dims) {
                if (s < night) colour = darkened(s, colour);
            }
            if (heat > 0 && std::abs(s - HotStep) < HotSteps) {
                const int off = (s - HotStep) * 256 / HotSteps, hot = 65536 - off * off;
                colour        = heated(colour, heat * (hot >> 8) * (hot >> 8) >> 16);
            }
            if constexpr (Unlined) {
                if (s >= RimStep && meets && _line[s - RimStep] < 256) {
                    // The white, as light as it is beyond the rim, in what the iris leaves of this pixel.
                    const uint32_t light = white_light * uint32_t(256 - _line[s - RimStep]) >> 8;
                    const auto both      = [&](uint8_t iris, uint8_t white) {
                        return uint8_t(std::min<uint32_t>((iris * gain + white * light) >> 8, 255));
                    };
                    colour = {both(colour.r, white_there.r), both(colour.g, white_there.g), both(colour.b, white_there.b)};
                    gain   = 256;
                }
            }
            write(near, near_end, colour);
            write(far, far_end, colour);
        }
        const auto inside = [&] { return Effects::Dims && s < night ? darkened(s, this->core(s)) : this->core(s); };
        if (s < CoreSteps && write(core, end(s, CoreShift, CoreCount), inside())) {
            reach                  = std::min(int(s * pattern_size() / StepsEach) + 2, NearRadius);
            reached[s / LightEach] = uint8_t(reach);
        }
    }
    // Beyond the rim. A white is one even tone from its edge at the iris on, and does not breathe with the iris: so
    // it stays as it is until its light changes. Rings that go on from the iris must breathe with it; where the
    // tables end, their colour goes on without them.
    const float amount = _light * (whole * (1.0f / 256.0f));
    // The halo of an eye that glows is the square of what is left of its way, from the rim on. A white takes the
    // colour of the iris from it, through tones between the colours of the panel: with the nearest colour for each,
    // its tint would change from one tone to the next, so then all of it has the pattern of thresholds, too.
    const int halo     = _ringed ? 0 : _halo;
    const Beyond now   = whole > 0 ? Beyond{amount, _beyond_of, halo} : Beyond{};
    // All of this is the outer part's. An inner part looks at it only when it is written alone.
    const bool same    = (outer || _hurry) && !_ringed && now == _written[half];
    if (_hurry && !outer && whole == 0 && !same) {
        // The night comes back at once, also in a hurry: the round pattern alone is drawn with these tables, and
        // would show what is left in them beyond its rim.
        EYES_FROM_SIZE int RimSquare = Steps * Steps * SquareFactor >> Finer;
        EYES_FROM_SIZE int RimEnd    = std::min(((RimSquare - (8 << FarShift) - 1) >> (FarShift + 4)) + 1, FarCount);
        Pair{far.even, far.odd, RimEnd}.fill(FarCount, 0, 0);
        _written[half] = now;
        _made[half][1] = {};  // The rings that were there do not stand any more.
    }
    if (outer && !same) _written[half] = now;
    if (outer && whole > 0 && !same) {
        uint32_t piece = uint32_t(256.0f * amount);
        const int HaloSteps = halo_steps(*_style);
        even           = !_ringed && halo == 0;
        for (int s = Steps; s < AllSteps; ++s) {
            const int i = s - Steps, left = std::max(HaloSteps - i, 0);
            if (_ringed && i % LightEach == 0) {
                // Rings are as much lighter in the halo as those in the iris are, where it begins.
                const float way   = left * (1.0f / HaloSteps);
                const float shine = (1.0f + (_shine - 1.0f) * way * way) * (Effects::Dims ? _shade : 1.0f);
                const float turn  = _phase - (s / StepsEach) * lag;
                piece = uint32_t(256.0f * amount * shine * (1.0f - deep * (0.5f - 0.5f * rough_sine(turn))));
                if (stands(outer_stands, Pieces + i / LightEach, piece)) {
                    s      = std::min(s + LightEach, AllSteps) - 1;
                    far.at = std::max(far.at, end(s, FarShift, FarCount));
                    continue;
                }
            }
            const int far_end = end(s, FarShift, FarCount);
            if (far_end <= far.at) continue;
            gain          = piece * (bare ? 256 : _beyond[i]) >> 8;
            const int lit = halo * left * left / (HaloSteps * HaloSteps);
            write(far, far_end, lit > 0 ? mixed(_outside, _aglow, lit) : _outside);
            // The edge is done, and the halo: all the rest is the same.
            if (!_ringed && _beyond[i] == 255 && (halo == 0 || left == 0)) break;
        }
        gain = piece;
        write(far, FarCount, _outside);
    }
    if (outer && !same) far.fill(FarCount, 0, 0);
    if (inner) {
        core.fill(CoreCount, 0, 0);
        _core_reach[half] = reach;
    }
    _wrote[job] = uint16_t(wrote);
}

}  // namespace eyes
