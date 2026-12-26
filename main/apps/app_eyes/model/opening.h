/*
 * SPDX-FileCopyrightText: 2026 Tech Nautilus
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once
#include <memory>

namespace eyes {

/**
 * @brief Gets the memory of the picture and of the display when the app opens.
 *
 * The picture comes first: it needs the largest gaps in the fast memory, and the strips of the display fit in nearly
 * everywhere. But those must be there, and the picture also works, slower, with parts in the other memory. So if
 * nothing is left for the strips, the picture gives everything back and comes second. False, and nothing is kept, if
 * there is no room for the strips even then.
 */
template <typename Picture, typename Display, typename MakePicture, typename OpenDisplay>
bool openBoth(std::unique_ptr<Picture>& picture, std::unique_ptr<Display>& display, MakePicture&& make_picture,
              OpenDisplay&& open_display)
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
