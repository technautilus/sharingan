/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

namespace eyes {

/**
 * @brief Gets the memory of the picture and of the display when the app opens.
 *
 * The picture comes first: it needs the largest gaps in the fast memory, and the strips of the display fit in nearly
 * everywhere. But those must be there, and the picture also works, slower, with parts in the other memory. So if
 * nothing is left for the strips, the picture gives everything back and comes second. False, and nothing is kept, if
 * there is no room for the strips even then.
 *
 * The picture and the display are pointers that own what they point to, of any kind.
 */
template <typename Picture, typename Display, typename MakePicture, typename OpenDisplay>
bool openBoth(Picture& picture, Display& display, MakePicture&& make_picture, OpenDisplay&& open_display)
{
    picture = make_picture();
    display = open_display();
    if (display) return true;
    picture.reset();
    display = open_display();
    if (!display) return false;
    picture = make_picture();
    return true;
}

}  // namespace eyes
