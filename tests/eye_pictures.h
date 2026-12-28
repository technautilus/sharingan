/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// What the tests that look at pictures have in common.
#pragma once
#include "../main/apps/app_eyes/changes/changes.h"
#include "../main/apps/app_eyes/engine/model/night.h"
#include "../main/apps/app_eyes/engine/view/eye_screen.h"
#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

namespace eyes {

inline constexpr float Refresh = 0.016822f;  // Seconds: one picture of the panel.

// What a part must keep, in words that say what to change in it: the test ends if it does not.
inline void need(bool kept, const std::string& what)
{
    if (kept) return;
    std::printf("Not kept: %s\n", what.c_str());
    std::exit(1);
}

// What an eye is called at the command line: the name of its file in tools/eyes/patterns/. The file of a pack does not
// have those, so in a build that is given one it is the place of the eye, from 1 on.
inline std::string word_of(int eye)
{
#ifdef EYES_OF_A_FILE
    return std::to_string(eye + 1);
#else
    return design_file(eye);
#endif
}

// The number of the eye with this name, or with this word: it must be there.
inline int eye_named(std::string_view name)
{
    const int count = int(designs().size());
    for (int i = 0; i < count; ++i)
        if (name == designs()[i].name || name == word_of(i)) return i;
    std::printf("no eye with the name %.*s. The eyes are:", int(name.size()), name.data());
    for (int i = 0; i < count; ++i) std::printf(" %s (%s)", word_of(i).c_str(), designs()[i].name);
    std::printf("\n");
    std::exit(1);
}
// The kinds of the watch as it comes, for the tests that are written for its eyes.
namespace kinds {
inline constexpr uint8_t Tomoe = kind_of("tomoe"), Mangekyo = kind_of("mangekyo"), Eternal = kind_of("eternal"),
                         Rinnegan = kind_of("rinnegan");
}
// The first eye of a kind, with shapes that can turn or with nothing but rings.
inline const EyeDesign& eye_of(uint8_t kind, bool shapes = true)
{
    for (const EyeDesign& eye : designs())
        if (eye.kind == kind && eye.contours.empty() != shapes) return eye;
    std::puts("no such eye");
    std::exit(1);
}

// A pixel as the panel gets it: 0..190.
inline int brightness(uint16_t swapped)
{
    const int c = __builtin_bswap16(swapped);
    return (c >> 11) * 2 + (c >> 5 & 63) + (c & 31) * 2;
}

using Picture = std::vector<uint16_t>;  // ScreenSize times ScreenSize, in the byte order of the panel.

// Puts a picture together. Draw writes both halves of a strip.
template <typename Draw>
void assemble(Picture& picture, Draw draw)
{
    picture.assign(ScreenSize * ScreenSize, 0);
    std::vector<uint16_t> pixels(ScreenSize * EyeRaster::StripRows);
    for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
        const int left = EyeRaster::border(strip), width = ScreenSize - 2 * left;
        draw(strip, pixels.data());
        for (int row = 0; row < EyeRaster::StripRows && strip * EyeRaster::StripRows + row < ScreenSize; ++row) {
            const int y = strip * EyeRaster::StripRows + row;
            std::copy_n(&pixels[row * width], width, &picture[y * ScreenSize + left]);
        }
    }
}

// The next picture of the screen.
inline void draw(EyeScreen& screen, Picture& picture, float seconds = Refresh)
{
    screen.update(seconds);
    for (int half = 0; half < EyeScreen::Halves; ++half) screen.prepare(half);
    screen.finish();
    assemble(picture, [&](int strip, uint16_t* pixels) {
        for (int half = 0; half < EyeScreen::Halves; ++half) screen.draw(strip, half, pixels);
    });
}

// The panel as the app fills it. It keeps what it was sent, and gets a strip only if the night says that it is needed.
struct Panel {
    Picture shown = Picture(ScreenSize * ScreenSize, 0xF81F);  // What no picture of the eye has left there.
    Night<EyeRaster::Strips> night;
    int sent  = 0;  // Strips of the last picture.
    // Strips that were only sent again and yet changed the panel, of all pictures. Such a strip does not wait for the
    // line that the panel is reading: with a change in it, it could be seen apart from the rest of its picture.
    int seams = 0;

    // The next picture of the screen: on the panel, and whole, as it is when every strip is drawn.
    void show(EyeScreen& screen, Picture& whole, float seconds = Refresh)
    {
        screen.update(seconds);
        for (int half = 0; half < EyeScreen::Halves; ++half) screen.prepare(half);
        screen.finish();
        night.begin();
        sent = 0;
        assemble(whole, [&](int strip, uint16_t* pixels) {
            for (int half = 0; half < EyeScreen::Halves; ++half) screen.draw(strip, half, pixels);
            const Sending sending = night.needed(strip, screen.ground(strip));
            if (sending == Sending::None) return;
            ++sent;
            bool same = true;
            each_row(strip, [&](int y, int left, int width, int row) {
                const uint16_t* const from = &pixels[row * width];
                same = same && std::equal(from, from + width, &shown[y * ScreenSize + left]);
                std::copy_n(from, width, &shown[y * ScreenSize + left]);
            });
            seams += sending == Sending::Repeat && !same;
        });
    }
    // The strips in which the panel does not show the picture.
    std::vector<int> wrong(const Picture& whole) const
    {
        std::vector<int> strips;
        for (int strip = 0; strip < EyeRaster::Strips; ++strip) {
            bool same = true;
            each_row(strip, [&](int y, int left, int width, int) {
                same = same && std::equal(&whole[y * ScreenSize + left], &whole[y * ScreenSize + left] + width,
                                          &shown[y * ScreenSize + left]);
            });
            if (!same) strips.push_back(strip);
        }
        return strips;
    }
    // The rows of a strip: where each is on the screen, and which row of the strip it is.
    template <typename Use>
    static void each_row(int strip, Use use)
    {
        const int left = EyeRaster::border(strip), width = ScreenSize - 2 * left;
        for (int row = 0; row < EyeRaster::StripRows && strip * EyeRaster::StripRows + row < ScreenSize; ++row)
            use(strip * EyeRaster::StripRows + row, left, width, row);
    }
};

// A figure alone, with the blur of an angle.
inline void draw(EyeRaster& raster, const EyeFigure& figure, const Iris& iris, float scale, float arc, Picture& picture)
{
    raster.begin(figure, scale, arc);
    for (int half = 0; half < EyeRaster::Halves; ++half) raster.build(half, figure, iris);
    raster.end();
    assemble(picture, [&](int strip, uint16_t* pixels) {
        for (int half = 0; half < EyeRaster::Halves; ++half) raster.draw(strip, half, iris, pixels);
    });
}

// One eye in poses that are given, without its life: the ball, the lids and the light as the screen puts them together.
struct PosedEye {
    EyeFigure figure;
    std::unique_ptr<Iris> iris        = std::make_unique<Iris>();
    std::unique_ptr<EyeRaster> raster = std::make_unique<EyeRaster>();
    std::unique_ptr<Lids> lids        = std::make_unique<Lids>();
    std::unique_ptr<Halo> halo        = std::make_unique<Halo>();
    Tears tears;
    Inversion inversion;
    decltype(skin_of_the_build()) skin   = skin_of_the_build();
    decltype(paint_of_the_build()) paint = paint_of_the_build();
    // The lids only leave their opening to the ball, and draw nothing: for a look at the colours next to them.
    bool bare      = false;
    bool unlined   = false;  // The line along the lids is left out,
    bool skinless  = false;  // and so is the skin around the eye,
    bool unpainted = false;  // or only the fold and the shade on it.
    // A pose that is written by hand says nothing of a size: an eye with one of its own gets what the life gives an
    // eye with this white (engine/model/sized.h). Unless the pose says it itself.
    bool sized_as_posed = false;
    // An eye without its lids is the pattern alone, and round. For a look at the ball of a tall eye without them, it
    // is drawn this part higher than wide: what the screen tells the ball of the whole eye (engine/model/sized.h).
    float taller_alone = 0.0f;

    explicit PosedEye(int eye) : PosedEye(designs()[eye]) {}
    explicit PosedEye(const EyeDesign& design)
    {
        figure.show(design, 1, changes::Rings::How);
        for (int i = 0; i < 400; ++i) figure.update(Refresh);
        // In the style of this eye: the lids, the ball and the halo take it from the iris when they are posed.
        iris->wear(design);
        iris->show(design);
    }
    // What a strip of the picture is that pose() has posed last.
    Ground ground(int strip, bool lidded = true) const
    {
        const Ground night = EyeScreen::ground(strip, lidded, *lids, *raster, *halo, tears, inversion);
        if constexpr (styles::Painted)
            if (paint->in(strip * EyeRaster::StripRows, EyeRaster::StripRows)) return paint->ground(night, *skin.get());
        if constexpr (styles::Skinned) return skin->ground(night, strip * EyeRaster::StripRows, EyeRaster::StripRows);
        return night;
    }
    // The parts get their pose, and nothing is drawn: enough to ask for the strips.
    void pose(Life::Pose pose, bool lidded = true)
    {
        if (!sized_as_posed) size_with_white(pose);
        EyeScreen::put(pose, lidded, *lids, *raster, *iris, *halo, tears, inversion);
        if constexpr (styles::Tall) {
            if (!lidded && taller_alone != 0.0f) {
                Eyeball::Pose look{pose.look.x, pose.look.y, pose.near, pose.tight, pose.press};
                heighten(look, taller_alone);
                raster->look(look);
            }
        }
        if constexpr (styles::Skinned) skin->set(*lids, lidded ? pose.white : 0.0f), skin->over(*halo);
        if constexpr (styles::Painted) paint->set(*lids, *skin.get());
    }
    // With the lids before it, or the ball alone.
    void draw(const Life::Pose& pose, Picture& picture, bool lidded = true)
    {
        this->pose(pose, lidded);
        if constexpr (Effects::Widens) figure.open(lidded ? pose.pupil : 0.0f);
        iris->set(1.0f, EyeScreen::glareLight(pose), 0.0f);
        for (int half = 0; half < Iris::Halves; ++half) iris->update(half);
        raster->begin(figure, 1.0f, 0.0f, lidded ? pose.split : 0.0f);
        raster->light(figure, 1.0f, lidded ? pose.dim : 0.0f, lidded ? pose.dark : 0.0f,
                      lidded ? inks_of(pose) : EyeRaster::Lit{});
        for (int half = 0; half < EyeRaster::Halves; ++half) raster->build(half, figure, *iris);
        raster->end();
        assemble(picture, [&](int strip, uint16_t* pixels) {
            const int left = EyeRaster::border(strip), width = ScreenSize - 2 * left;
            for (int half = 0; half < EyeRaster::Halves; ++half) {
                const int top  = strip * EyeRaster::StripRows + half * EyeRaster::HalfRows;
                const int rows = std::min(EyeRaster::HalfRows, ScreenSize - top);
                if (rows <= 0) continue;
                uint16_t* const first = pixels + half * EyeRaster::HalfRows * width;
                raster->draw(strip, half, *iris, pixels);
                if (lidded && !bare) lids->draw(top, rows, left, width, first);
                if (lidded && !bare && !unlined) lids->drawLine(top, rows, left, width, first);
                if (lidded && !bare && !skinless && skin->in(top, rows)) {
                    const bool light = halo->in(top, rows);
                    skin->lay(*lids, light, top, rows, left, width, first);
                    if (light) skin->glow(*lids, *halo, top, rows, left, width, first);
                    if (light) skin->soften(*lids, top, rows, left, width, first);
                } else if (lidded && !bare) {
                    halo->draw(top, rows, left, width, first);
                }
                if constexpr (styles::Painted)
                    if (lidded && !bare && !skinless && !unpainted)
                        paint->draw(*lids, *skin.get(), halo->in(top, rows), top, rows, left, width, first);
                if (lidded && !bare) tears.draw(top, rows, left, width, first);
                if (lidded && !bare) inversion.draw(top, rows, left, width, first);
            }
        });
    }
};

// An iris that is the same light colour everywhere, up to the dark rim.
inline void plain(Iris& iris)
{
    EyeDesign design = designs()[0];
    design.inner = design.middle = design.outer = {240, 240, 240};
    design.rings  = {};
    design.pupil  = 0.0f;
    design.core_out = 0.0f;
    iris.show(design);
    iris.set(1.0f, 1.0f, 0.0f);
    for (int half = 0; half < Iris::Halves; ++half) iris.update(half);
}

// Does something for every case, on some threads.
template <typename Case, typename Use>
void each_case(std::vector<Case>& cases, Use use)
{
    std::atomic<std::size_t> next{0};
    std::vector<std::thread> threads;
    for (int i = 0; i < 6; ++i) {
        threads.emplace_back([&] {
            for (std::size_t c = next++; c < cases.size(); c = next++) use(cases[c]);
        });
    }
    for (auto& thread : threads) thread.join();
}

}  // namespace eyes
