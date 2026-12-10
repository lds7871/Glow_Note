/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "commandbase.hpp"
#include "glownote_command_debug.h"

CommandBase::CommandBase()
{
}

CommandBase::~CommandBase()
{
    qCDebug(GLOWNOTE_COMMAND_LOG) << "Object deleted: CommandBase";
}
