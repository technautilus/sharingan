/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "eye_screen.h"
#include "../../choice.h"
#include EYES_FILE(../../changes, changes)
#include <algorithm>
#include <cmath>
#include <cstring>
#include <numbers>
#include <utility>

namespace eyes {

namespace {

constexpr float OpenTime   = 0.35f;
constexpr float LeaveTime  = 0.16f;

// The contours of an eye that are its own: the rest is what it has gained over an eye that it grew out of.
int own_contours(const EyeDesign& design)
{
    for (const EyeDesign& other : designs())
        if (contains(design, other)) return int(other.contours.size());
    return int(design.contours.size());
}

// The columns in which the iris is seen when its ball stands like this: from the first, and before the second. In the
// middle they are EyeRaster::irisFrom() and irisTo().
std::pair<int, int> columns(const Eyeball::Pose& look, const Lids& whose)
{
    Eyeball ball;
    ball.wear(whose);
    ball.set(look);
    const float middle = ball.middleX(), wide = ball.wide();
    const auto column = [](float at) { return int(Radius + at * (Radius * pattern_size())); };
    return {column(middle - wide), column(middle + wide) + 1};  // Lids::set() keeps them on the screen.
}

// Before the first blink the light is in the iris only. In a style without anything beside the iris this is so for
// ever.
template <typename Whose>
bool whole_eye(const Life::Pose& pose, bool lidded, const Whose& whose)
{
    return whose.style().whole_eye && lidded && pose.white > 0.0f;
}

}  // namespace

EyeScreen::EyeScreen(int first, uint32_t seed) : _index(first), _life(seed) {}

// A key takes a sign along: it turns into the next eye.
template <typename Its>
void EyeScreen::uncover(Its& shown)
{
    if (shown.sign != Sign::None) _iris->bare(false);
    shown.sign = Sign::None;
}

void EyeScreen::show(int direction)
{
    const auto all        = designs();
    const int count       = int(all.size());
    const EyeDesign& from = all[(_index % count + count) % count];
    _index                = ((_index + direction) % count + count) % count;
    const EyeDesign& to   = all[_index];
    // A change in the middle of another one goes on from what is on the screen. Ripples need a whole eye to push
    // out, and shapes that join a pattern need that pattern to be there: without it it goes through the rings.
    // Between two eyes of which one does not turn nothing turns, whatever the pack names, and a spin ends at once.
    const bool turns         = characters::both_turn(from, to);
    const changes::Pick kind = changes::between(from, to);
    const bool possible      = kind.needs == Needs::Whole ? _figure->formed()
                               : kind.needs == Needs::Own ? _figure->holds((kind.backward ? to : from).contours)
                                                          : true;
    const Change& change     = possible ? kind.change : changes::plain(turns);
    const bool backward      = possible && kind.backward;
    uncover(_shown);
    if constexpr (!characters::AllTurn) {
        _wheel.turns(characters::of(to).turns);
        if (!turns) _figure->halt();
    }
    _figure->show(to, direction > 0 ? 1 : -1, change, backward, own_contours(to));
    _iris->show(to, change.colours, backward);
}

// The life has put a sign in the place of the pattern, or taken it away. Behind the shut lids nobody sees that. A
// finger or the end of the app takes it away before open lids: then its shapes turn into those of the eye, and quickly.
template <typename Its>
void EyeScreen::sign(Its& shown, bool rest)
{
    const Sign now = _life.sign();
    if (now == shown.sign) return;
    const EyeDesign& eye = designs()[_index];
    if (shown.sign == Sign::None) shown.hand = _figure->turnedByHand();
    shown.sign = now;
    if (now != Sign::None) shown.eye.make(eye, now, _iris->outside());
    const EyeDesign& next = now == Sign::None ? eye : shown.eye.design;
    _iris->bare(now == Sign::Pinpoint);
    if (rest) {
        _figure->put(next, now == Sign::None ? shown.hand : 0.0f, own_contours(eye));
        _iris->show(next);
        return;
    }
    constexpr Change Quick{.turn    = 0.0f,
                           .pace    = 16.0f,
                           .bounce  = 0.0f,
                           .morph   = {0.0f, 0.9f},
                           .shutter = feel::Shutter,
                           .spread  = {0.0f, 0.9f}};
    _figure->show(next, 1, Quick, false, own_contours(eye));
    _iris->show(next, Quick.colours);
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
    if (!_wheel.touch(down, x, y, now)) return;
    const auto [right, below] = _wheel.place();
    _life.cast(Effects::None, {right, below});
}

void EyeScreen::leave()
{
    _leaving = true;
}

void EyeScreen::move(float seconds)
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
    const EyeDesign& eye = designs()[_index];
    // An eye that stands upright swings back to that when the finger has gone. Not while its power turns the pattern:
    // that brings it back itself. How fast is a matter of its character.
    const float turned =
        _wheel.advance(seconds, {_life.casting() || _life.gesturing() || covered(_shown) ? 0 : eye.upright,
                                 _life.habits().upright_pace, _figure->turnedByHand()});
    _light  = std::clamp(_light + seconds / (_leaving ? -LeaveTime : OpenTime), 0.0f, 1.0f);
    _breath = std::fmod(_breath + seconds / styles::number_of<&Style::breath_time>(_life.style()), 1.0f);

    _life.be(eye);
    if constexpr (characters::Feels) {
        const auto [x, y] = _wheel.place();
        _life.touch({_wheel.touched(), _wheel.held(), {x, y}});
    }
    const bool rest = idle() || lives_on();
    _life.update(seconds, rest, _shaken);
    sign(_shown, rest);
    _pose   = held(_life.pose());  // All that is drawn is drawn from this one.
    _lidded = !_life.quiet();
    // The life has the style of its eye from the moment it is that eye. The drawing puts it on in a picture without
    // lids: so the lids of the last eye are never seen with the numbers of this one, and those of this one stand
    // where they belong when they come. The iris is told first, before its tables are made, and the lids take it
    // from there. With one style in the build there is nothing to put on, and the constant says so before the compiler
    // reads the rest: the code of the watch as it comes stays, to the byte, what was measured.
    if ((styles::Beside > 0 || styles::Live) && !_lidded) _iris->wear(_life);
    // The hand turns the pattern, and with its power the eye turns it by itself.
    const float own = seconds > 0.0f ? _pose.turn : 0.0f;
    _figure->turn(turned + own, _wheel.speed() + (own != 0.0f ? own / seconds : 0.0f), seconds);
    if constexpr (Effects::Widens) _figure->open(_lidded ? _pose.pupil : 0.0f);
    clock.to(_times[0].figure);
    // The colours come first. Their tables are the most work before the first strip, and they need nothing of the
    // lids, the ball and the halo: once this is done, another core can make them while this one goes on.
    light(_pose, _lidded, *_iris);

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
    _arc  = std::copysign(std::fabs(moved) * change.shutter + _figure->smear(), moved);
    const bool fast   = !_figure->resting() && std::fabs(_arc) >= EyeRaster::turnArc();
    // In the fast part the iris may make half of its tables new. The first time it needs all of them, and with ripples
    // too: they move so far in a frame that every ring would be seen twice.
    const bool hurry    = fast && !first && (spread >= 1.0f || change.colours != Colours::Ripples);
    const float swollen = changing ? change.around(change.swollen, _figure->way()) : 0.0f;
    _iris->swell(change.swell > 0.0f ? change.pupil + change.swell * swollen : 0.0f, std::min(3.0f * swollen, 1.0f));
    float light = _light * (1.0f + _flare) * glareLight(_pose);
    // Only in a build with such a change. A key in the middle of the dark begins another change: the light then comes
    // back softly, not from one picture to the next.
    if constexpr (changes::Roster::Darkens) {
        const float dark = changing ? change.dark * change.around(change.darkened, _figure->way()) : 0.0f;
        _dark            = std::max(dark, _dark - seconds / feel::DarkTime);
        light *= 1.0f - _dark;
    }
    _iris->set(spread, light, _breath, hurry);
    clock.to(_times[0].pose);
}

void EyeScreen::pose()
{
    PartClock clock;
    place(_pose, _lidded, *_lids, _raster, *_iris, *_halo, *_tears, _inversion);
    if constexpr (styles::Skinned) _skin->set(*_lids, _lidded ? _pose.white : 0.0f), _skin->over(*_halo);
    if constexpr (styles::Painted) _paint->set(*_lids, *_skin.get());
    _raster.begin(*_figure, 1.0f - _pull, _arc, _lidded ? _pose.split : 0.0f);
    float light = _light;
    if constexpr (changes::Roster::Darkens) light *= 1.0f - _dark;
    if (_lidded)
        _raster.light(*_figure, light, Effects::Dims ? _pose.dim : 0.0f, Effects::Dims ? _pose.dark : 0.0f,
                      inks_of(_pose));
    else
        _raster.light(*_figure, light);
    clock.to(_times[0].pose);
}

void EyeScreen::light(const Life::Pose& pose, bool lidded, Iris& iris)
{
    // The glare may make the iris lighter, not the white.
    iris.whole(whole_eye(pose, lidded, iris) ? pose.white / glareLight(pose) : 0.0f);
    // The glow is in the iris and in the halo around it.
    iris.glow(lidded ? pose.glow : 0.0f);
    if constexpr (Effects::Dims) iris.darken(lidded ? pose.dim : 0.0f, lidded ? pose.dark : 0.0f);
}

void EyeScreen::place(const Life::Pose& pose, bool lidded, Lids& lids, EyeRaster& raster, const Iris& iris, Halo& halo,
                      Tears& tears, Inversion& inversion)
{
    // Without the whole eye the lids need no more than the columns in which the iris is seen, also when the eye looks
    // aside.
    lids.wear(iris);
    const bool whole = whole_eye(pose, lidded, lids);
    Eyeball::Pose look{pose.look.x, pose.look.y, pose.near, pose.tight, pose.press};
    // An eye with a size of its own draws to it as its white comes, and is the pattern again when the white has gone:
    // the life says in the pose how much of its own size it has. Here that becomes a part of the pose of the ball,
    // and of that of the lids around it, for a whole eye only: the pattern alone has the size of the pack. A build
    // whose eyes are all of one size has none of this.
    if constexpr (styles::Sized) {
        if (whole) enlarge(look, styles::larger(lids.style()) * pose.sized);
    }
    // And the iris of a style with a tall one is higher than wide by as much of its height as the life says it has,
    // which comes as the size does. The pose of the life says that beside its press, and the ball got the press
    // alone: here its style says by which part it is taller, for a whole eye. The pattern alone is round. Only the
    // ball is told, and the lids stand where their style puts them.
    if constexpr (styles::Tall) {
        if (whole) heighten(look, styles::taller(lids.style()) * taller_of(pose));
    }
    if (lidded) {
        const auto [from, to] = whole ? std::pair{0, ScreenSize} : columns(look, lids);
        Lids::Pose stand{pose.upper, pose.lower, pose.glare, pose.follow, pose.smile, pose.slant};
        enlarge(stand, look.larger);
        lids.set(stand, from, to);
    }
    // What lies beside the iris is lit with the white: so is the line along the lids.
    if constexpr (styles::Lined) lids.light(whole ? pose.white : 0.0f);
    raster.look(look, lidded ? &lids : nullptr, whole);
    // The halo has the colour of the iris: on the eye, and in the night beyond the lids, where it is gone with the
    // eye.
    halo.set(lids, whole ? pose.glow * pose.white : 0.0f, iris.glowing(), look);
    // Only a whole eye bleeds: the blood hangs from its lower lid, which is there from corner to corner.
    tears.set(lids, whole ? pose.blood : Flow{});
    inversion.set(lidded ? pose.negative : Zone{});
}

void EyeScreen::tint(int job)
{
    PartClock clock;
    _iris->make(job);
    clock.to(_tinted[job]);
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
    if (!lids.covers(top, rows) || lids.lineIn(top, rows) || halo.in(top, rows)) return Ground::None;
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
    _lids->drawLine(top, rows, left, width, first);
    clock.to(_times[half].lids);
    if (styles::Skinned && _skin->in(top, rows)) {
        const bool halo = _halo->in(top, rows);
        _skin->lay(*_lids, halo, top, rows, left, width, first);
        clock.to(_times[half].skin);
        if (halo) {
            _skin->glow(*_lids, *_halo, top, rows, left, width, first);
            clock.to(_times[half].halo);
            _skin->soften(*_lids, top, rows, left, width, first);
            clock.to(_times[half].skin);
        }
    } else {
        _halo->draw(top, rows, left, width, first);
        clock.to(_times[half].halo);
    }
    if constexpr (styles::Painted) {
        _paint->draw(*_lids, *_skin.get(), _halo->in(top, rows), top, rows, left, width, first);
        clock.to(_times[half].skin);
    }
    _tears->draw(top, rows, left, width, first);
    clock.to(_times[half].blood);
    _inversion.draw(top, rows, left, width, first);
    clock.to(_times[half].negative);
}

}  // namespace eyes
