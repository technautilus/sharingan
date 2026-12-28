/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
// Only with -DSTOPWATCH_EYES_PROFILE=ON: presses the keys by itself and prints the times of every change, and then of
// the power of the eye and of a fight. The long tests in soak.h measure in the same way.
#ifdef STOPWATCH_EYES_PROFILE
#include "engine/model/names.h"
#include "engine/model/room.h"
#include "engine/pack/fields.h"
#include "engine/view/eye_screen.h"
#include "engine/view/part_times.h"
#include "pack_says.h"
#include "profile_part.h"
#include <esp_timer.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string_view>
#include <utility>

namespace eyes {

/**
 * @brief Measures one picture after the other.
 */
class Meter {
public:
    static constexpr int Strips = 30;

    // The panel: microseconds for a refresh and for a line, and when it read line 0 before the last signal.
    float period = 16821.65f, line = 34.9f;

    // The app has its turn again. What lies between two pictures up to here is the main loop's, with its sleep until
    // the next tick, and not the app's.
    void entered()
    {
        _entered = uint32_t(esp_timer_get_time());
    }
    void frame(uint32_t zero)  // The panel read line 0 at this time.
    {
        _zero  = zero;
        _frame = {};
        _begin = uint32_t(esp_timer_get_time());
        _bus   = _begin;
        _low = 1e9f, _high = -1e9f;
    }
    void prepared()
    {
        _frame.prepare = uint32_t(esp_timer_get_time()) - _begin;
    }
    void drawn(uint32_t us)
    {
        _frame.draw += us;
        if (us > _frame.worst) _frame.worst = us;
    }
    // A strip was ready this long before the reading line had passed it, and waited for the line until this time.
    // While the bus still sent the strip before it, it would have waited for the bus instead.
    void waited(uint32_t us, uint32_t until)
    {
        _frame.line += us;
        _frame.bus += uint32_t(std::clamp(int32_t(_bus - (until - us)), int32_t(0), int32_t(us)));
    }
    // A strip is sent between these times, and it changes the picture or not.
    void sent(int top, int rows, uint32_t from, uint32_t to, bool change)
    {
        _bus = to;
        if (!change) return;
        // The refresh that first shows what was written.
        const float a = (float(int32_t(from - _zero)) - top * line) / period;
        const float b = (float(int32_t(to - _zero)) - (top + rows - 1) * line) / period;
        _low          = std::fmin(_low, std::fmin(a, b));
        _high         = std::fmax(_high, std::fmax(a, b));
    }
    // What only the app knows about a frame. Times are in microseconds.
    struct Shown {
        PartTimes parts;       // Of both cores together.
        float speed      = 0;
        int copies       = 0;  // Outlines for each shape, 0 with the table of the fast spin.
        int steps        = 0;  // Refreshes that the movement went on,
        int rhythm       = 0;  // and those that a picture has now.
        uint32_t here    = 0;  // Work of the core of the app in the halves that both cores share,
        uint32_t there   = 0;  // and of the other core.
        uint32_t partner = 0;  // Then the app waited this long for the other core,
        uint32_t dma     = 0;  // this long until a strip was sent,
        int strips       = 0;  // of so many that were sent: the others are night, and the panel shows it already.
        uint32_t slot    = 0;  // And it waited this long before the frame, for its refresh,
        uint32_t start   = 0;  // which began at this time.
        int32_t left     = 0;  // The first strip was ready so long before the end of its refresh,
        int32_t behind   = 0;  // and so far the strips fell behind the reading line after it.
    };

    struct Frame {
        uint32_t prepare = 0, draw = 0, worst = 0, total = 0;
        // Of the total it waited so long for the reading line, and of that the bus would have taken this much anyway.
        uint32_t line = 0, bus = 0;
        // From the refresh of the last picture to its own, which tells a late picture: a picture ends with the last
        // strip that it sends, early or late in its refresh. And the time between the two pictures without the wait
        // for the refresh: the keys, the finger and whatever else the watch does. So much of that passed before the
        // app had its turn again.
        uint32_t gap = 0, between = 0, loop = 0;
        // What it takes of its refresh, and how much later its first strip could have been ready: see engine/model/room.h.
        uint32_t cost = 0;
        int32_t spare = 0;
        Shown shown;
        // Its first and its last strip were written so many refreshes after the reading line of its own refresh had
        // passed them: between 0 and 1, both, in a picture that is whole.
        float low = 0, high = 0;
        float speed = 0;
        int copies  = 0;
        bool torn   = false;
    };

protected:
    uint32_t _before = 0;  // When the refresh of the last picture began, 0 if the time since then does not count.
    Room _room;            // Of the pictures since its beginning.

    // It came later than its own pace asks: a picture that has two refreshes is not late when it takes both.
    bool came_late(const Frame& frame) const
    {
        return frame.gap > period * (frame.shown.rhythm + 0.3f);
    }

    Frame close(const Shown& shown)
    {
        const uint32_t now  = uint32_t(esp_timer_get_time());
        const uint32_t idle = _begin - _ended;
        _frame.total        = now - _begin;
        _frame.gap          = _before ? shown.start - _before : 0;
        _frame.between      = _before && idle > shown.slot ? idle - shown.slot : 0;
        _frame.loop         = std::min(_entered - _ended, _frame.between);
        const Room::Picture picture{.total     = _frame.total,
                                    .line      = _frame.line - _frame.bus,
                                    .between   = _frame.between,
                                    .slot      = shown.slot,
                                    .left      = shown.left,
                                    .behind    = shown.behind,
                                    .refreshes = shown.rhythm};
        _frame.cost  = Room::cost(picture);
        _frame.spare = _room.add(picture);
        // A picture without a strip that changes it leaves the panel as it is. The strips were measured from the
        // refresh in which the work began: the picture's own may be a later one.
        const bool changed = _low <= _high;
        const float own    = float(int32_t(shown.start - _zero)) / period;
        _frame.low         = changed ? _low - own : 0.0f;
        _frame.high        = changed ? _high - own : 0.0f;
        _frame.torn        = changed && std::ceil(_low) != std::ceil(_high);
        _frame.speed       = shown.speed;
        _frame.copies      = shown.copies;
        _frame.shown       = shown;
        _before            = shown.start;
        _ended             = now;
        return _frame;
    }

private:
    uint32_t _zero = 0, _begin = 0;
    uint32_t _ended   = 0;  // The last picture,
    uint32_t _entered = 0;  // and the app had its turn again.
    uint32_t _bus     = 0;  // Until then the bus sends the last strip.
    float _low = 0, _high = 0;
    Frame _frame;
};

class Profile : public Meter {
public:
    // A finger that turns the eye fast and lets it run out: before the keys, and after them as fast as it goes, again
    // and again, with a key each time.
    bool finger(uint32_t now, int& x, int& y)
    {
        if (_first == 0) _first = _last = now;
        if (_flick == 0 && now - _first > 1500) _flick = 1, _flick_time = now;
        if (_flick == 2 && _presses >= allPresses() && now - _last > 1500) {
            _flick      = 3;
            _flick_time = 0;
            return false;
        }
        if (_flick == 3 && _flick_time == 0) _flick_time = now;
        if (!flicking()) return false;
        const uint32_t since = now - _flick_time;
        if (since > 7600) {
            run();
            ++_flick;
            _last = now;
            return false;
        }
        const float angle = since * (_flick == 3 ? 0.060f : 0.028f);
        x                 = 233 + int(200.0f * std::cos(angle));
        y                 = 233 + int(200.0f * std::sin(angle));
        return (_flick == 3 ? since % FlickTime : since) < 130;
    }

    // Presses the keys: through all eyes and back again, with time for each change, and then quickly.
    int step(uint32_t now)
    {
        if (_flick == 3 && _flick_time != 0 && now - _flick_time >= _flick_presses * FlickTime + 200u) {
            ++_flick_presses;
            return 1;
        }
        if (_flick != 2) return 0;
        const int eyes   = eyeCount();
        const bool quick = _presses >= 2 * eyes;
        // Printing takes long: it has to be while the eye rests.
        if (!_reported && now - _last > 850u) {
            report();
            _reported = true;
            return 0;
        }
        if (now - _last < (quick && _presses > 2 * eyes ? 130u : 1250u) || _presses >= allPresses()) return 0;
        _last     = now;
        _reported = false;
        ++_presses;
        return _presses > eyes && _presses <= 2 * eyes ? -1 : 1;
    }
    // After the last run: the power. Scene by scene the keys go to an eye, it rests, and then it is asked for one
    // effect alone, or the watch seems to be shaken: a fight, and the glare after it. Before the picture is made.
    void power(uint32_t now, EyeScreen& screen)
    {
        if (_flick != 4) return;
        const Life& life       = screen.life();
        const Effects& effects = life.effects();
        const auto all         = designs();
        if (feel::Alive && _eye_count < 0) choose();
        // What an eye does not show has no scene.
        while (_at.eye < _eye_count && !fight() && !effects.shows(_at.effect, all[_eyes[_at.eye]])) next(effects);
        if (_at.eye >= _eye_count) {
            ++_flick;
            _last = now;
            return;
        }
        const int eyes  = int(all.size());
        const int ahead = ((_eyes[_at.eye] - screen.current()) % eyes + eyes) % eyes;
        _shown          = life.casting() || life.pose().glow > 0.0f;
        if (_running) {
            const uint32_t since = now - _scene_time;
            if (fight() && since < FightTime) screen.shake(FightShake);
            if (since < (fight() ? FightTime + GlareTime : CastTime)) return;
            tell(all[_eyes[_at.eye]].name, fight() ? "fight" : effects[_at.effect].name());
            _running = false;
            _last    = now;
            next(effects);
        } else if (ahead != 0) {
            // The short way round, a key at a time.
            if (now - _last < KeyTime) return;
            screen.step(ahead <= eyes / 2 ? 1 : -1);
            _last = now;
        } else if (now - _last >= RestTime && screen.still()) {
            // The eye does not take every wish: it may be busy with itself. Then it is asked again.
            if (!fight() && !screen.cast(int8_t(_at.effect))) return;
            // The picture before this one was one of the rest: so the first one of the scene counts too, the one in
            // which the lids may come for the first time.
            _running    = true;
            _scene_time = now;
            _scenes     = {};
            _sums       = {};
            _heaviest   = {};
            _nearest    = {};
            _room.begin();
        }
    }
    // own() says how much of its own stack the caller has left. It is asked once, at the end: it takes a while.
    void done(uint32_t now, uint32_t stack, const auto& own)
    {
        if (_flick != 5 || _ended || now - _last < 100) return;
        std::printf("STACK of the other core: %lu bytes left" EYES_ONLY_PART "\n", stack);
        // Here an eye begins anew, and its life is copied for that.
        std::printf("STACK of the main task: %lu bytes left" EYES_ONLY_PART "\n",
                    (unsigned long)own());
        total();
        _ended = true;
    }

    void finish(const Shown& shown)
    {
        const Frame frame = close(shown);
        if (flicking()) {
            add(frame);
        } else if (_flick == 4) {
            if (!_running) return;
            count(_scenes[0], frame);
            _sums[0].add(frame);
            if (frame.spare == _room.nearest()) _nearest = frame;
            for (Frame held = frame; Frame& place : _heaviest)
                if (held.cost > place.cost) std::swap(held, place);
            if (_shown) {
                count(_scenes[1], frame, false);
                _sums[1].add(frame);
            }
        } else if (_count < int(_frames.size())) {
            _frames[_count++] = frame;
        }
    }

private:
    // As many as the table holds: nobody counts them by hand. Of a part of the pack, as many as are in it: the keys go
    // from its first eye to the one behind its last, and back. So the parts of a pack have each change once.
    static int eyeCount()
    {
        return ProfilePart::count();
    }
    // Through all eyes and back, and sixteen quick presses after that.
    static int allPresses()
    {
        return 2 * eyeCount() + 16;
    }
    static constexpr uint32_t FlickTime = 1300;  // Milliseconds from one flick of the finger to the next.

    std::array<Frame, 64> _frames;
    int _count      = 0;
    int _presses    = 0;
    uint32_t _first = 0, _last = 0;
    bool _ended    = false;
    bool _reported = false;

    // A free run, by its speed.
    struct Band {
        int frames = 0, late = 0, torn = 0, slow = 0;
        uint32_t work = 0, most = 0;
    };
    int _flick           = 0;  // 1 and 3 while the eye runs, 4 for the power.
    uint32_t _flick_time = 0;
    int _flick_presses   = 0;
    std::array<Band, 8> _bands{};
    std::array<Frame, 24> _odd{};  // The first unusual pictures.
    int _odds = 0;

    bool flicking() const
    {
        return _flick == 1 || _flick == 3;
    }
    void add(const Frame& frame)
    {
        const int at = int(std::fabs(frame.speed) / 4.0f);
        count(_bands[at < 7 ? at : 7], frame);
    }
    // An unusual picture is kept to be printed, unless it has been counted before.
    void count(Band& band, const Frame& frame, bool keep = true)
    {
        const uint32_t work = frame.prepare + frame.draw;
        const bool late     = came_late(frame);
        ++band.frames;
        band.late += late;
        band.torn += frame.torn;
        band.slow += frame.shown.rhythm > 1;
        band.work += work;
        if (work > band.most) band.most = work;
        if (keep && (late || frame.torn) && _odds < int(_odd.size())) _odd[_odds++] = frame;
    }
    void run()
    {
        for (int i = 0; i < int(_bands.size()); ++i) {
            const Band& b = _bands[i];
            if (b.frames == 0) continue;
            std::printf("RUN %d speed %d.. frames=%d late=%d torn=%d slow=%d work avg=%.1f max=%.1f ms\n", _flick, i * 4,
                        b.frames, b.late, b.torn, b.slow, b.work / 1000.0 / b.frames, b.most / 1000.0);
        }
        for (int i = 0; i < _odds; ++i) print("ODD", i, _odd[i]);
        _bands  = {};
        _odds   = 0;
        _before = 0;
    }

    // The power. The scenes of an eye are the effects of the build that it shows, each alone and in their order
    // there (EYES_EFFECTS), and a fight after them. A watch with few eyes is measured in each of them. The watch as
    // it comes has too many: its pack names those that are measured, in EYES_MEASURED. A pack with many eyes that names
    // none is measured in its first and its last eye. If its eyes have several styles, it is measured in one eye of
    // each: see one_of_each().
    static constexpr int MostEyes = MostMeasured;
    // A part of a pack (profile_part.h) is chosen from in the same way.
    // What glows and the fight in the first of these eyes are the heaviest scenes, and no two uses of the power are
    // the same: they are played so many times. In a part only if this eye is in it, as in a run of the whole pack.
    static constexpr int Times = 3;

    static_assert(pack::MostLooks >= MostEyes && pack::MostEyes <= 256);
    using Eyes = std::array<uint8_t, pack::MostLooks>;
    Eyes _eyes{};         // Their numbers in the designs.
    int8_t _eye_count = -1;  // Not chosen yet.
    struct At {
        int eye    = 0;  // Which of them,
        int effect = 0;  // its number in the effects, or their count for the fight,
        int time   = 0;  // and how often the scene has been played.
    };
    At _at;

    bool fight() const
    {
        return _at.effect == Effects::Count;
    }
    void next(const Effects& effects)
    {
        const bool first = ProfilePart::Given ? _eyes[_at.eye] == first_of_all() : _at.eye == 0;
        const bool heavy = first && (fight() || effects[_at.effect].glows());
        if (++_at.time < (heavy ? Times : 1)) return;
        _at = fight() ? At{.eye = _at.eye + 1} : At{.eye = _at.eye, .effect = _at.effect + 1};
    }
    // One eye of each style that these eyes have, and how many that are: of two styles or more, or 0. An eye that the
    // pack names in EYES_MEASURED comes before the others of its style, and else the one with the most outlines does, as
    // the heaviest to draw.
    static int one_of_each(int first, int count, Eyes& eyes)
    {
        const auto all = designs();
        std::array<bool, pack::MostLooks> has{};
        int found      = 0;
        const auto add = [&](int eye) {
            if (!std::exchange(has[style_of(eye)], true)) eyes[found++] = uint8_t(eye);
        };
        for (int i = 0; i < names_in(Says.measured); ++i)
            if (const int eye = place_in(Says.order, name_in(Says.measured, i)); eye >= first && eye < first + count)
                add(eye);
        for (int style = 0; style < int(has.size()); ++style) {
            int most = 0, heaviest = -1;
            for (int eye = first; eye < first + count; ++eye) {
                if (style_of(eye) != style) continue;
                int outlines = 0;
                for (const Contour& contour : all[eye].contours) outlines += contour.repeat;
                if (heaviest < 0 || outlines > most) most = outlines, heaviest = eye;
            }
            if (heaviest >= 0) add(heaviest);
        }
        return found > 1 ? found : 0;
    }
    // The place of the style of an eye in those of its pack, in which that of the pack is the first.
    static int style_of(int eye)
    {
        return int(&styles::of(designs()[eye]) - &styles::of_pack());
    }
    // The name of the file of a style, by its place.
    static std::string_view style_named(int place)
    {
        std::string_view name = Says.style;
        if (place > 0) {
            name = Says.styles;
            for (; place > 0; --place) name.remove_prefix(name.find('(') + 1);
            name = name_in(name, 0);
        }
        return name.substr(name.rfind('/') + 1);  // A style of the tests lies elsewhere.
    }
    // The first eye that a run of the whole pack is measured in.
    static int first_of_all()
    {
        if (int(designs().size()) <= MostEyes) return 0;
        Eyes eyes{};
        if (one_of_each(0, int(designs().size()), eyes) > 0) return eyes[0];
        return Says.measured.empty() ? 0 : place_in(Says.order, name_in(Says.measured, 0));
    }
    void choose()
    {
        const auto all  = designs();
        const int eyes  = int(all.size());
        const int count = ProfilePart::count();
        _eye_count      = 0;
        if (count > MostEyes) _eye_count = one_of_each(ProfilePart::First, count, _eyes);
        if (count <= MostEyes) {
            for (int i = 0; i < count; ++i) _eyes[_eye_count++] = uint8_t(ProfilePart::First + i);
        } else if (_eye_count == 0) {
            for (int i = 0; i < names_in(Says.measured); ++i) {
                const int eye = place_in(Says.order, name_in(Says.measured, i));
                if (ProfilePart::has(eye)) _eyes[_eye_count++] = uint8_t(eye);
            }
            if (_eye_count == 0) {
                _eyes      = {uint8_t(ProfilePart::First), uint8_t(ProfilePart::last())};
                _eye_count = 2;
            }
        }
        std::printf("SCENES in %d of %d eyes:", _eye_count, eyes);
        for (int i = 0; i < _eye_count; ++i) {
            std::printf("%s %s", i > 0 ? "," : "", all[_eyes[i]].name);
            if (!Says.styles.empty()) {
                const std::string_view style = style_named(style_of(_eyes[i]));
                std::printf(" (style %.*s)", int(style.size()), style.data());
            }
        }
        std::printf(
            "\nLATE a picture is late when its first strip is not ready %.1f ms before the end of its refresh, or sooner "
            "by what the strips of the picture before it fell behind the reading line: then it is shown a refresh later "
            "(spare= is how much later that strip could have been ready).\n"
            "COST a picture may cost more than a refresh of %.2f ms (cost= is total - line + bus + between) and not be "
            "late, because its work begins so early that its first strip is ready when its refresh begins: the next "
            "picture only begins later by what was over, and it takes a row of such pictures to use up the time that a "
            "first strip has to spare.\n",
            Rhythm::LastChance / 1000.0, period / 1000.0);
    }
    static constexpr uint32_t KeyTime   = 130;    // Milliseconds from one key to the next on the way to an eye,
    static constexpr uint32_t RestTime  = 1500;   // and of rest before the eye is asked.
    static constexpr uint32_t CastTime  = 9000;   // A scene with an effect lasts so long: the stare and all of the effect.
    static constexpr uint32_t FightTime = 4000;   // The watch is shaken for so long,
    static constexpr uint32_t GlareTime = 6000;   // and the eye is watched for so long after it.
    static constexpr float FightShake   = 0.8f;   // How hard, 0..1.

    bool _running        = false;  // The scene is measured.
    bool _shown          = false;  // The eye uses its power now, or glows.
    uint32_t _scene_time = 0;
    std::array<Band, 2> _scenes{};  // All pictures of the scene, and those with the power or a glow in them.
    // Where their time went, in microseconds: before the first strip, in the strips, in sending them, in waiting for
    // the reading line of the panel, between this picture and the one before it (and how much of that in the main
    // loop), and in waiting for the other core. And how many of their strips were sent.
    struct Sums {
        uint32_t frames = 0, prepare = 0, draw = 0, send = 0, line = 0, bus = 0, between = 0, loop = 0, partner = 0;
        uint32_t strips = 0;
        PartTimes parts;
        void add(const Frame& frame)
        {
            ++frames;
            strips += uint32_t(frame.shown.strips);
            prepare += frame.prepare, draw += frame.draw, send += frame.shown.dma, line += frame.line;
            bus += frame.bus;
            between += frame.between;
            loop += frame.loop;
            partner += frame.shown.partner;
            parts += frame.shown.parts;
        }
    };
    std::array<Sums, 2> _sums{};
    // The pictures of the scene that cost the most, the heaviest first: what is added to a picture must fit beside
    // them. And the one that came nearest to being late.
    std::array<Frame, 3> _heaviest{};
    Frame _nearest{};

    void tell(const char* eye, const char* effect)
    {
        const Band &all = _scenes[0], &lit = _scenes[1];
        char again[16]  = "";
        if (_at.time > 0) std::snprintf(again, sizeof(again), " (%d)", _at.time + 1);
        std::printf("POWER %s %s%s: frames=%d late=%d torn=%d slow=%d work avg=%.1f max=%.1f ms; "
                    "with the power or a glow: frames=%d work avg=%.1f max=%.1f ms\n",
                    eye, effect, again, all.frames, all.late, all.torn, all.slow,
                    all.work / 1000.0 / std::max(all.frames, 1), all.most / 1000.0, lit.frames,
                    lit.work / 1000.0 / std::max(lit.frames, 1), lit.most / 1000.0);
        const char* const which[2] = {"of all pictures", "with the power or a glow"};
        for (int i = 0; i < 2; ++i) {
            const Sums& s = _sums[i];
            if (s.frames == 0) continue;
            const double each = 0.001 / s.frames;  // To milliseconds for a picture.
            const PartTimes& p = s.parts;
            std::printf(
                "PARTS %s, ms for one: strips=%.1f prep=%.2f draw=%.2f send=%.2f line=%.2f bus=%.2f between=%.2f "
                "loop=%.2f partner=%.2f; of both cores: figure=%.2f pose=%.2f iris=%.2f outlines=%.2f sort=%.2f "
                "fill=%.2f edges=%.2f lay=%.2f lids=%.2f halo=%.2f blood=%.2f negative=%.2f table=%.2f blur=%.2f "
                "lookup=%.2f dim=%.2f\n",
                which[i], double(s.strips) / s.frames, s.prepare * each, s.draw * each, s.send * each, s.line * each,
                s.bus * each, s.between * each, s.loop * each, s.partner * each, p.figure * each, p.pose * each,
                p.iris * each, p.outlines * each, p.sort * each, p.fill * each, p.edges * each, p.lay * each,
                p.lids * each, p.halo * each, p.blood * each, p.negative * each, p.table * each, p.blur * each,
                p.lookup * each, p.dim * each);
            if constexpr (styles::Skinned)
                std::printf("PARTS %s, ms for one, of both cores: skin=%.2f\n", which[i], uint32_t(p.skin) * each);
        }
        // The room of the scene: see engine/model/room.h. With a late picture in it there is none to tell.
        const Room::Row row = _room.worst();
        std::printf(
            "ROOM a refresh is %.2f ms; the heaviest pictures cost=%.2f %.2f %.2f ms; nearest to late: spare=%.2f ms; "
            "worst row over a refresh: pictures=%d over=%.2f ms; ",
            period / 1000.0, _heaviest[0].cost / 1000.0, _heaviest[1].cost / 1000.0, _heaviest[2].cost / 1000.0,
            _room.nearest() / 1000.0, row.pictures, row.over / 1000.0);
        if (all.late > 0) {
            std::printf("bears=none, with late pictures\n");
        } else {
            std::printf("bears=%.2f ms more work in every picture%s\n", _room.bears() / 1000.0,
                        _room.bears() >= Room::Limit ? ", or more than that" : "");
        }
        for (int i = 0; i < int(_heaviest.size()); ++i)
            if (_heaviest[i].cost > 0) print("MOST", i, _heaviest[i]);
        print("NEAR", 0, _nearest);
        for (int i = 0; i < _odds; ++i) print("ODD", i, _odd[i]);
        _odds   = 0;
        _before = 0;
    }

    int _all = 0, _all_torn = 0, _all_late = 0, _all_slow = 0;
    uint64_t _sum_work = 0, _sum_gap = 0;
    uint32_t _max_work = 0, _max_gap = 0;

    static void print(const char* what, int i, const Frame& f)
    {
        const Shown& s = f.shown;
        std::printf(
            "%s %2d cost=%lu spare=%ld prep=%lu draw=%lu strip=%lu total=%lu gap=%lu lag=%.2f..%.2f %s v=%.1f n=%d "
            "step=%d/%d here=%lu there=%lu partner=%lu dma=%lu sent=%d line=%lu bus=%lu slot=%lu between=%lu "
            "loop=%lu",
            what, i, f.cost, f.spare, f.prepare, f.draw, f.worst, f.total, f.gap, f.low, f.high, f.torn ? "TORN" : "",
            f.speed, f.copies, s.steps, s.rhythm, s.here, s.there, s.partner, s.dma, s.strips, f.line, f.bus, s.slot,
            f.between, f.loop);
        const PartTimes& p = s.parts;
        if constexpr (styles::Skinned) std::printf(" skin=%lu", uint32_t(p.skin));
        std::printf(" figure=%lu pose=%lu iris=%lu table=%lu blur=%lu outlines=%lu sort=%lu fill=%lu lookup=%lu dim=%lu "
                    "edges=%lu lay=%lu lids=%lu halo=%lu blood=%lu negative=%lu\n",
                    p.figure, p.pose, p.iris, p.table, p.blur, p.outlines, p.sort, p.fill, p.lookup, p.dim, p.edges, p.lay,
                    p.lids, p.halo, p.blood, p.negative);
    }

    void report()
    {
        int torn = 0, late = 0, slow = 0;
        uint32_t most = 0;
        for (int i = 1; i < _count; ++i) {
            const Frame& f      = _frames[i];
            const uint32_t work = f.prepare + f.draw;
            torn += f.torn;
            late += came_late(f);
            slow += f.shown.rhythm > 1;
            most = work > most ? work : most;
            _sum_work += work, _sum_gap += f.gap;
            _max_work = work > _max_work ? work : _max_work;
            _max_gap  = f.gap > _max_gap ? f.gap : _max_gap;
        }
        std::printf("PRESS %d frames=%d torn=%d late=%d slow=%d work max=%.1f ms\n", _presses, _count, torn, late, slow,
                    most / 1000.0);
        // Every late or torn picture, with those around it.
        for (int i = 1, next = 0; i < _count; ++i) {
            if (!_frames[i].torn && !came_late(_frames[i])) continue;
            for (next = std::max(next, i - 3); next < std::min(i + 4, _count); ++next) print("F", next, _frames[next]);
        }
        _all += _count - 1, _all_torn += torn, _all_late += late, _all_slow += slow;
        _count  = 0;
        _before = 0;
    }
    void total()
    {
        std::printf(
            "ALL frames=%d torn=%d late=%d slow=%d work avg=%.1f max=%.1f ms, gap avg=%.1f max=%.1f ms" EYES_ONLY_PART
            "\n",
            _all, _all_torn, _all_late, _all_slow, _sum_work / 1000.0 / _all, _max_work / 1000.0,
            _sum_gap / 1000.0 / _all, _max_gap / 1000.0);
    }
};

/**
 * @brief Writes down how hard a hand shakes the watch: a line for each second of it, and the last one when it is over.
 *
 * The numbers are those that the answers of the eyes go by (engine/model/feel.h): the strength in each picture, and how
 * much of it has got to the eye. The run shakes the eye by itself and not through here: so a watch that lies still
 * writes nothing. A line takes time, and a picture may be late for it.
 */
class ShakingLog {
public:
    void add(float seconds, bool shaken, float strength)
    {
        _worn += strength > _worn ? (strength - _worn) * (1.0f - std::exp(-seconds / feel::WornIn))
                                  : -std::min(seconds / feel::WornOut, _worn - strength);
        if (shaken) {
            _time += seconds, _part += seconds;
            _sum += strength * seconds;
            _least = std::min(_least, strength), _most = std::max(_most, strength);
            _got = std::max(_got, _worn);
        }
        if (_part == 0.0f || (shaken && _part < 1.0f)) return;
        std::printf("SHAKEN for %.1f s: strength least=%.2f mean=%.2f most=%.2f got=%.2f\n", _time, _least,
                    _sum / _part, _most, _got);
        if (!shaken) _time = 0.0f;
        _part = _sum = _most = _got = 0.0f;
        _least                      = 1.0f;
    }

private:
    float _worn = 0.0f;  // As in Life.
    float _time = 0.0f;  // Seconds since the shaking began,
    float _part = 0.0f;  // and since the last line. What follows is of these.
    float _sum = 0.0f, _least = 1.0f, _most = 0.0f, _got = 0.0f;
};

}  // namespace eyes
#endif
