/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "libglownotegui_export.h"
#include "polygondeserializer.hpp"
class DiamondItem;
class LIBGLOWNOTEGUI_EXPORT DiamondDeserializer : public PolygonDeserializer
{
public:
    explicit DiamondDeserializer(DiamondItem *item);
    ~DiamondDeserializer() override;
};
