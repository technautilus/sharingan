/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Plays a scene on this computer: it reads calls of ../eye_api.h, one in a line, and writes every picture that is drawn.
// same_pictures.mjs, which knows the scene, makes the same calls in the page's own module.
#include "../eye_api.h"
#include "../own_character.h"
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main()
{
    const std::size_t pixels = std::size_t(eye_size()) * eye_size();
    for (std::string call; std::cin >> call;) {
        double value[6] = {};
        int count       = 0;
        std::cin >> count;
#ifdef EYES_CHARACTERS_LIVE
        // The character of an eye, byte for byte.
        if (call == "guest_take") {
            std::vector<uint8_t> bytes(count);
            for (int i = 0, byte = 0; i < count && std::cin >> byte; ++i) bytes[i] = uint8_t(byte);
            if (eyes::own::take_guest(bytes) < 0) return 1;
            continue;
        }
        if (call == "own_character") {
            std::cin >> value[0];
            own_character(int(value[0]));
            continue;
        }
#endif
        for (int i = 0; i < count && i < 6; ++i) std::cin >> value[i];
        if (call == "eye_open") {
            eye_open(int(value[0]), uint32_t(value[1]));
        } else if (call == "eye_step") {
            eye_step(int(value[0]));
        } else if (call == "eye_touch") {
            eye_touch(int(value[0]), int(value[1]), int(value[2]), uint32_t(value[3]));
        } else if (call == "eye_shake") {
            eye_shake(float(value[0]));
        } else if (call == "eye_go") {
            eye_go(int(value[0]), int(value[1]));
        } else if (call == "own_begin") {
            own_begin(int(value[0]), int(value[1]), int(value[2]), float(value[3]), float(value[4]), float(value[5]));
        } else if (call == "own_colour") {
            own_colour(float(value[0]), int(value[1]), int(value[2]), int(value[3]));
        } else if (call == "own_shape") {
            own_shape(int(value[0]), int(value[1]), int(value[2]), float(value[3]), float(value[4]), int(value[5]));
        } else if (call == "own_ring") {
            own_ring(float(value[0]), float(value[1]), float(value[2]));
        } else if (call == "own_stand") {
            own_stand(int(value[0]));
        } else if (call == "own_behave") {
            own_behave(int(value[0]), int(value[1]));
        } else if (call == "own_style") {
            own_style(int(value[0]), float(value[1]), float(value[2]), float(value[3]));
        } else if (call == "own_change") {
            own_change(int(value[0]), float(value[1]), float(value[2]), float(value[3]), float(value[4]),
                       float(value[5]));
        } else if (call == "own_place") {
            own_place();
        } else if (call == "eye_draw") {
            eye_draw(float(value[0]));
            std::fwrite(eye_picture(), sizeof(uint16_t), pixels, stdout);
        } else {
            std::fprintf(stderr, "no such call: %s\n", call.c_str());
            return 1;
        }
    }
}
