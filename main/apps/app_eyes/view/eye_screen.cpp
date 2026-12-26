/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_screen.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <numbers>

namespace eyes {

namespace {

constexpr float BreathTime = 5.2f;
constexpr float OpenTime   = 0.35f;
constexpr float LeaveTime  = 0.16f;
constexpr float Pupil      = 38.833f;  // Of the eyes with tomoe.

// Whether an eye has all shapes of another one, and more: it is the Eternal Mangekyo of that person. Its first contours
// are the person's own.
bool contains(const EyeDesign& eye, const EyeDesign& own)
{
    return !own.contours.empty() && own.contours.size() < eye.contours.size() &&
           std::equal(own.contours.begin(), own.contours.end(), eye.contours.begin(), [](auto& a, auto& b) {
               return a.points == b.points && a.radius == b.radius && a.angle == b.angle && a.repeat == b.repeat;
           });
}

// The kind of change between two eyes. It follows from what they are, so that their order can be any.
struct Kind {
    const Change& change;
    bool backward;
};
Kind kind_of(const EyeDesign& from, const EyeDesign& to)
{
    const bool lower = to.level < from.level || (to.level == from.level && &to < &from);
    if (from.level == Level::Rinnegan || to.level == Level::Rinnegan) return {feel::Ripples, lower};
    if (from.level == Level::Tomoe && to.level == Level::Tomoe) return {feel::Tomoe, lower};
    if (from.level == Level::Tomoe || to.level == Level::Tomoe) return {feel::Awakening, lower};
    if (contains(to, from) || contains(from, to)) return {feel::Eternal, contains(from, to)};
    return {feel::Rings, &to < &from};
}

// The contours of an eye that are its own: the rest of an Eternal Mangekyo is the brother's.
int own_contours(const EyeDesign& design)
{
    for (const EyeDesign& other : designs())
        if (contains(design, other)) return int(other.contours.size());
    return int(design.contours.size());
}

}  // namespace

EyeScreen::EyeScreen(int first, uint32_t seed) : _index(first), _life(seed) {}

void EyeScreen::show(int direction)
{
    const auto all        = designs();
    const int count       = int(all.size());
    const EyeDesign& from = all[(_index % count + count) % count];
    _index                = ((_index + direction) % count + count) % count;
    const EyeDesign& to   = all[_index];
    // A change in the middle of another one goes on from what is on the screen. Ripples need a whole eye to push
    // out, and a brother's part needs the own pattern to join: without that it goes through the rings.
    const Kind kind      = kind_of(from, to);
    const bool possible  = &kind.change == &feel::Ripples   ? _figure->formed()
                           : &kind.change == &feel::Eternal ? _figure->holds((kind.backward ? to : from).contours)
                                                            : true;
    const Change& change = possible ? kind.change : feel::Rings;
    const bool backward  = possible && kind.backward;
    _figure->show(to, direction > 0 ? 1 : -1, change, backward, own_contours(to));
    _iris->show(to, change.colours, backward);
}

void EyeScreen::step(int eyes)
{
    if (eyes == 0 || _leaving) return;
    _wheel.stop();  // The figure has its speed already and goes on with it.
    show(eyes);
}

void EyeScreen::touch(bool down, int x, int y, uint32_t now)
{
    if (_leaving) return;
    // A tap asks the eye for its power. It does not take every one: Life::cast().
    if (_wheel.touch(down, x, y, now)) _life.cast();
}

void EyeScreen::leave()
{
    _leaving = true;
}

void EyeScreen::update(float seconds)
{
    const bool first = !_started;
    if (first) {
        _started = true;
        _index -= 1;
        show(1);
    }
    seconds = std::min(seconds, LongestStep);

    PartClock clock;
    _figure->update(seconds);
    const float turned = _wheel.advance(seconds);
    _light  = std::clamp(_light + seconds / (_leaving ? -LeaveTime : OpenTime), 0.0f, 1.0f);
    _breath = std::fmod(_breath + seconds / BreathTime, 1.0f);

    _life.be(designs()[_index]);
    _life.update(seconds, idle(), _shaken);
    const Life::Pose pose = _life.pose();
    _lidded               = !_life.quiet();
    // The hand turns the pattern, and with its power the eye turns it by itself.
    const float own = seconds > 0.0f ? pose.turn : 0.0f;
    _figure->turn(turned + own, _wheel.speed() + (own != 0.0f ? own / seconds : 0.0f), seconds);
    clock.to(_times[0].figure);
    put(pose, _lidded, *_lids, _raster, *_iris, *_halo, *_tears, _inversion);

    // The colours and the blur follow the change. In a fast spin the shapes draw together, once they change, and the
    // iris lights up, as much as the kind of change says: both follow softly, also from one kind to another.
    const Change& change = _figure->change();
    const bool changing  = _figure->changing();
    const float spread   = changing ? change.spread.part(_figure->way()) : 1.0f;
    const float strain   = changing ? std::min(std::fabs(_figure->changeSpeed()) / feel::FullSpeed, 1.0f) : 0.0f;
    const float follow   = std::min(seconds / feel::StrainTime, 1.0f);
    const float pull = _figure->waiting() ? 0.0f : change.pull * strain;
    _pull += (pull - _pull) * follow;
    _flare += (change.flare * strain - _flare) * follow;
    if (pull == 0.0f && _pull < 0.001f) _pull = 0.0f;
    // The blur lies behind the movement, and is as long as the kind of change makes it.
    const float moved = _figure->moved();
    const float arc   = std::copysign(std::fabs(moved) * change.shutter + _figure->smear(), moved);
    _raster.begin(*_figure, 1.0f - _pull, arc, _lidded ? pose.split : 0.0f);
    _fast = !_figure->resting() && std::fabs(arc) >= EyeRaster::TurnArc;
    // In the fast part the iris may make half of its tables new. The first time it needs all of them, and with ripples
    // too: they move so far in a frame that every ring would be seen twice.
    const bool hurry    = _fast && !first && (spread >= 1.0f || change.colours != Colours::Ripples);
    const float swollen = changing ? change.around(change.swollen, _figure->way()) : 0.0f;
    _iris->swell(change.swell > 0.0f ? Pupil + change.swell * swollen : 0.0f, std::min(3.0f * swollen, 1.0f));
    _iris->set(spread, _light * (1.0f + _flare) * glareLight(pose), _breath, hurry);
    clock.to(_times[0].pose);
}

void EyeScreen::put(const Life::Pose& pose, bool lidded, Lids& lids, EyeRaster& raster, Iris& iris, Halo& halo,
                    Tears& tears, Inversion& inversion)
{
    // Before the first blink the light is in the iris only, and the lids need no more than its columns.
    const bool whole = feel::WholeEye && lidded && pose.white > 0.0f;
    if (lidded) {
        lids.set({pose.upper, pose.lower, pose.glare, pose.follow}, whole ? 0 : EyeRaster::IrisFrom,
                 whole ? ScreenSize : EyeRaster::IrisTo);
    }
    raster.look({pose.look.x, pose.look.y, pose.near, pose.tight, pose.press}, lidded ? &lids : nullptr, whole);
    // The glare makes the iris lighter, not the white.
    iris.whole(whole ? pose.white / glareLight(pose) : 0.0f);
    // The glow is in the iris, in what lies around it, and in the night around the lids: there it has the colour of
    // the eye at its lids, and is gone with it.
    iris.glow(lidded ? pose.glow : 0.0f);
    halo.set(lids, whole ? pose.glow * pose.white : 0.0f, iris.outside());
    // Only a whole eye bleeds: the blood hangs from its lower lid, which is there from corner to corner.
    tears.set(lids, whole ? pose.blood : Flow{});
    inversion.set(lidded ? pose.negative : Zone{});
}

void EyeScreen::prepare(int half)
{
    PartClock clock;
    _iris->update(half);
    clock.to(_times[half].iris);
    _raster.build(half, *_figure, *_iris);
}

void EyeScreen::finish()
{
    _raster.end();
}

Ground EyeScreen::ground(int strip, bool lidded, const Lids& lids, const EyeRaster& raster, const Halo& halo,
                         const Tears& tears, const Inversion& inversion)
{
    const int top  = strip * EyeRaster::StripRows;
    const int rows = std::min(EyeRaster::StripRows, ScreenSize - top);
    if (!lidded) return raster.dark(top, rows) ? Ground::Night : Ground::None;
    if (!lids.covers(top, rows) || halo.in(top, rows)) return Ground::None;
    const bool plain = inversion.misses(top, rows);
    if (tears.in(top, rows)) {
        // Blood that only runs through a strip of the night stands in it. Where it hangs from the lid, or where a
        // streak of it ends, the strip is another one in the next picture.
        const int streaks = tears.through(top, rows);
        return plain && streaks >= 0 ? bled(unsigned(streaks)) : Ground::None;
    }
    // The edge of a negative goes through some strips of the night: they are neither.
    if (plain) return Ground::Night;
    return inversion.fills(top, rows) ? Ground::Negative : Ground::None;
}

void EyeScreen::draw(int strip, int half, uint16_t* pixels)
{
    if (!_lidded) {
        _raster.draw(strip, half, *_iris, pixels);
        return;
    }
    const int left  = border(strip);
    const int width = ScreenSize - 2 * left;
    const int top   = strip * EyeRaster::StripRows + half * EyeRaster::HalfRows;
    const int rows  = std::min(EyeRaster::HalfRows, ScreenSize - top);
    if (rows <= 0) return;
    uint16_t* const first = pixels + half * EyeRaster::HalfRows * width;
    const bool lit = !_lids->covers(top, rows);
    if (lit) _raster.draw(strip, half, *_iris, pixels);
    else std::memset(first, 0, sizeof(uint16_t) * rows * width);
    PartClock clock;
    if (lit) _lids->draw(top, rows, left, width, first);
    clock.to(_times[half].lids);
    _halo->draw(top, rows, left, width, first);
    clock.to(_times[half].halo);
    _tears->draw(top, rows, left, width, first);
    clock.to(_times[half].blood);
    _inversion.draw(top, rows, left, width, first);
    clock.to(_times[half].negative);
}

}  // namespace eyes
