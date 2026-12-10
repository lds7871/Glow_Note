/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include "libglownotewidgets_private_export.h"
#include <QString>

namespace AutoSaveJobUtil
{
LIBGLOWNOTEWIDGETS_TESTS_EXPORT void createAutoSaveStandardPath();
[[nodiscard]] LIBGLOWNOTEWIDGETS_TESTS_EXPORT QString temporaryFileName();
[[nodiscard]] LIBGLOWNOTEWIDGETS_TESTS_EXPORT bool checkExistingAutoSaveFile();
LIBGLOWNOTEWIDGETS_TESTS_EXPORT void removeAutoSaveFile();
} // namespace AutoSaveJobUtil
