/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Plays a scene on this computer: it reads calls of ../eye_api.h, one in a line, and writes every picture that is drawn.
// same_pictures.mjs, which knows the scene, makes the same calls in the page's own module.
#include "../eye_api.h"
#include <cstdio>
#include <iostream>
#include <string>

int main()
{
    const std::size_t pixels = std::size_t(eye_size()) * eye_size();
    for (std::string call; std::cin >> call;) {
        double value[4] = {};
        int count       = 0;
        std::cin >> count;
        for (int i = 0; i < count && i < 4; ++i) std::cin >> value[i];
        if (call == "eye_open") {
            eye_open(int(value[0]), uint32_t(value[1]));
        } else if (call == "eye_step") {
            eye_step(int(value[0]));
        } else if (call == "eye_touch") {
            eye_touch(int(value[0]), int(value[1]), int(value[2]), uint32_t(value[3]));
        } else if (call == "eye_shake") {
            eye_shake(float(value[0]));
        } else if (call == "eye_draw") {
            eye_draw(float(value[0]));
            std::fwrite(eye_picture(), sizeof(uint16_t), pixels, stdout);
        } else {
            std::fprintf(stderr, "no such call: %s\n", call.c_str());
            return 1;
        }
    }
}
