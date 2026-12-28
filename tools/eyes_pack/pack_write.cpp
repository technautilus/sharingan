/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
// Writes the pack of this build as bytes (engine/pack/FORMAT.md):
//
//   pack_write <file> [title, author, licence, credits, tool]
//
// tools/eyes/write_packs.py builds it for each pack and calls it, with the texts from the page of the pack.
#include "apps/app_eyes/engine/pack/reader.h"
#include "compiled.h"
#include <cstdio>
#include <fstream>

namespace eyes {
// Nothing is drawn here. The engine's own door to the eyes, for the headers that ask at it.
std::span<const EyeDesign> designs()
{
    return compiled_designs();
}
}  // namespace eyes

int main(int count, char** arguments)
{
    using namespace eyes::pack;
    if (count < 2) {
        std::fputs("pack_write <file> [title, author, licence, credits, tool]\n", stderr);
        return 2;
    }
    const auto text = [&](int which) { return std::string_view(which < count ? arguments[which] : ""); };
    const Compiled compiled({text(2), text(3), text(4), text(5), text(6)});
    const std::vector<uint8_t> bytes = write(compiled.pack);
    const std::vector<uint32_t> words = [&] {
        std::vector<uint32_t> all(bytes.size() / 4);
        std::memcpy(all.data(), bytes.data(), bytes.size());
        return all;
    }();
    const std::span<const uint8_t> there(reinterpret_cast<const uint8_t*>(words.data()), bytes.size());
    std::size_t needs = 0;
    Fault fault       = check(there, &needs);
    // What the effects are as a whole is asked where they lie in the room of an engine.
    std::vector<Eye> room(needs / sizeof(Eye) + 1);
    Pack<eyes::EyeDesign> read_again;
    if (!fault) fault = read(there, std::as_writable_bytes(std::span(room)), read_again);
    if (fault) {
        char why[300];
        tell(fault, why, sizeof why);
        std::fprintf(stderr, "no engine would take this pack: %s\n", why);
        if (fault.record == 5 && fault.one >= 0) std::fprintf(stderr, "that is the eye %s\n", compiled.eyes[std::size_t(fault.one)].design.name);
        if (fault.record == EffectsKind && fault.one >= 0)
            std::fprintf(stderr, "that is the effect %s\n", compiled.effects.said[std::size_t(fault.one)].name);
        if (fault.record == ChangesKind && fault.one >= 0)
            std::fprintf(stderr, "that is the change %s\n", compiled.changes.names[std::size_t(fault.one)].c_str());
        return 1;
    }
    std::ofstream file(arguments[1], std::ios::binary);
    file.write(reinterpret_cast<const char*>(bytes.data()), std::streamsize(bytes.size()));
    file.close();
    if (!file) {
        std::fprintf(stderr, "%s cannot be written\n", arguments[1]);
        return 1;
    }
}
