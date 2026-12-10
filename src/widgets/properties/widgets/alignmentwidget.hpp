/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once
#include "libglownotewidgets_private_export.h"
#include "propertywidget.hpp"
class ActionManager;
class LIBGLOWNOTEWIDGETS_TESTS_EXPORT AlignmentWidget : public PropertyWidget
{
    Q_OBJECT
public:
    explicit AlignmentWidget(ActionManager *actionManager, QWidget *parent = nullptr);
    [[nodiscard]] QString name() const override;
    [[nodiscard]] Property value() const override;
};
