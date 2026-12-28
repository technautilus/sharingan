# Writes the bytes of a file as a source file, for eyes::pack_bytes() (pack_file.h). choice.cmake calls it in the build:
#   cmake -DIN=<pack.bin> -DOUT=<source> -P pack_source.cmake
# The compiler puts them at a multiple of 4, where the points of the outlines are read as they lie in the file. What the
# tools of ESP-IDF embed has no such place.
file(READ "${IN}" bytes HEX)
string(REGEX REPLACE "(................................................................)" "\\1\n" bytes "${bytes}")
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${bytes}")
file(WRITE "${OUT}" "// Written by pack_source.cmake from ${IN}.
#include <cstdint>
#include <span>

namespace eyes {

alignas(4) static constexpr uint8_t PackBytes[] = {
${bytes}
};
std::span<const uint8_t> pack_bytes()
{
    return PackBytes;
}

}  // namespace eyes
")
