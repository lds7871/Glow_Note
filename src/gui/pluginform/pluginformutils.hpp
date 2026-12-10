/*
  SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once
#include "libglownotegui_export.h"
#include <QString>
class QJsonObject;

namespace PluginFormUtils
{
LIBGLOWNOTEGUI_EXPORT void serializePluginForm(QJsonObject &obj, const QString &pluginName, const QString &customObjectName);
LIBGLOWNOTEGUI_EXPORT void deserializePluginForm(const QJsonObject &obj, QString &pluginName, QString &customObjectName);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QString pluginNameStr();
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QString customObjectNameStr();
} // namespace PluginFormUtils
