/*
 * SPDX-FileCopyrightText: 2026 Yunho Ding
 *
 * SPDX-License-Identifier: MIT
 */
#include "command_log.h"

namespace preview {
thread_local CommandLog command_log;
}

namespace mcui::render {

// Replaces the function that library_display_list.cpp leaves out.
bool DisplayList::Push(const DrawCmd& cmd)
{
    auto& log         = preview::command_log;
    log.list          = this;
    const auto status = TryPush(cmd);
    const bool cut    = cmd.type == CmdType::kText && !cmd.payload.text.is_external &&
                     cmd.payload.text.text_len >= sizeof(cmd.payload.text.text);
    if (status == PushStatus::kDuplicateId) ++log.duplicates;
    if (status == PushStatus::kFull) ++log.overflows;
    if (cut) ++log.cut_texts;
    if (status != PushStatus::kOk || cut) log.bad_id = cmd.id;
    return status == PushStatus::kOk;
}

}  // namespace mcui::render
