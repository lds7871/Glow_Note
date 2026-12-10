/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "libglownotegui_export.h"
#include "polygondeserializer.hpp"
class EllipseItem;
class LIBGLOWNOTEGUI_EXPORT EllipseDeserializer : public PolygonDeserializer
{
public:
    explicit EllipseDeserializer(EllipseItem *item);
    ~EllipseDeserializer() override;
};
