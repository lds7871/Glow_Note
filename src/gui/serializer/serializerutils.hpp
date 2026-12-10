/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once
#include "libglownotegui_export.h"
#include <QByteArray>
#include <QString>
class QJsonObject;
class QPointF;
namespace SerializerUtils
{
enum class Version : int8_t {
    Initial = 1,
    HtmlText = 2,
    Page = 3,
};

[[nodiscard]] LIBGLOWNOTEGUI_EXPORT int version();
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT int pageVersion();
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QJsonObject toJson(const QPointF &point);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QByteArray compressData(const QJsonObject &obj);
LIBGLOWNOTEGUI_EXPORT void saveInFile(const QJsonObject &obj, const QString &filename);
} // namespace SerializerUtils
