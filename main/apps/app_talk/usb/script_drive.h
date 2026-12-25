/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#pragma once

namespace usb {

// The small read-only USB drive next to the microphone. It holds the files in ../scripts, which select StopWatch Mic
// as the system input; the owner starts them by hand. Call this before the USB device starts, so that a drive that was
// ejected last time is there again.
void insertScriptDrive();

}  // namespace usb
