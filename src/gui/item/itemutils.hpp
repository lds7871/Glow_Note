/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "item/item.hpp"
#include "libglownotegui_export.h"
namespace ItemUtils
{
enum class AlignType : uint8_t {
    Unknown = 0,
    AlignLeft,
    AlignHorizontalCenter,
    AlignRight,
    AlignTop,
    AlignVerticalCenter,
    AlignBottom,
};

enum class ZorderMove : uint8_t {
    BringForward = 0,
    SendBackward,
    SendToBack,
    BringToFront,
};

[[nodiscard]] LIBGLOWNOTEGUI_EXPORT Item::FormType convertItemTypeStringToEnum(const QString &str);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QString convertItemTypeEnumToString(Item::FormType type);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT Item::StrokeType convertStrokeTypeStringToEnum(const QString &str);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QString convertItemStrokeTypeEnumToString(Item::StrokeType type);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT Qt::PenStyle convertItemStrokeTypeStringToPenStyle(const QString &penStyle);

[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QString convertItemBackgroundTypeEnumToString(Item::BackgroundType type);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT Qt::BrushStyle convertItemBackgroundTypeStringToBrushStyle(const QString &brushStyle);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT Item::BackgroundType convertBackgroundTypeStringToEnum(const QString &str);

[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QString convertFontStyleToString(int style);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT int convertStringToFontStyle(const QString &str);

[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QString convertTextAlignmentToString(int alignment);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT int convertStringToTextAlignment(const QString &str);

[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QString convertItemCornerRectangleTypeEnumToString(Item::CornerRectangleType type);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT Item::CornerRectangleType convertItemCornerRectangleTypeStringToEnum(const QString &str);

[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QString convertListStyleToString(int style);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT int convertStringToListStyle(const QString &str);

[[nodiscard]] std::shared_ptr<Item> createItemFromType(Item::FormType type);

} // namespace ItemUtils
