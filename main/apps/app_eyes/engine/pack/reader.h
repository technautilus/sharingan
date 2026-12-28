/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include "check.h"

namespace eyes::pack {

/**
 * @brief Reads a pack. Its table is built in `room`, which check() says the size of and which lies at a multiple of
 * RoomAlign. The bytes must stay where they are: the points of the outlines and the texts of `about` are not copied.
 *
 * It checks all of the file first. If that is not sound it says why, and has written nothing. Only what its effects and
 * its changes are as a whole is asked at the end, where they lie in the room: then the room is written to, and `pack`
 * is not to be used.
 *
 * The engine keeps the design of each eye. With Kept = Eye, for a tool, the table has all that the file says of it.
 */
template <typename Kept = EyeDesign>
Fault read(std::span<const uint8_t> bytes, std::span<std::byte> room, Pack<Kept>& pack)
{
    std::size_t needs = 0;
    if (const Fault fault = check<Kept>(bytes, &needs)) return fault;
    if (room.size() < needs || reinterpret_cast<std::uintptr_t>(room.data()) % RoomAlign != 0) return {.what = Wrong::Room};
    return Walk(bytes, room.data()).through(pack);
}

}  // namespace eyes::pack
