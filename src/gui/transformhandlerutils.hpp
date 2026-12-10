/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include "libglownotegui_export.h"
namespace TransformHandlerUtils
{
enum class LIBGLOWNOTEGUI_EXPORT Type {
    MoveTransformHandler,
    ResizeTransformHandler,
    RotateTransformHandler,
    LineMoveTransformHandler,
    LineResizeTransformHandler,
};
}
