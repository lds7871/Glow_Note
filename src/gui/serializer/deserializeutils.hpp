/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once
#include "item/item.hpp"
#include "libglownotegui_export.h"
#include <QList>
#include <memory>
class QJsonArray;

namespace DeserializeUtils
{
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT QList<std::shared_ptr<Item>> deserializeItems(const QJsonArray &items);
[[nodiscard]] LIBGLOWNOTEGUI_EXPORT std::shared_ptr<Item> deserializeItem(const QJsonObject &itemObj);
}
