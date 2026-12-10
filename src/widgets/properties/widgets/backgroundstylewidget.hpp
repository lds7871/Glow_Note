/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once
#include "libglownotewidgets_private_export.h"
#include "propertywidget.hpp"
class QButtonGroup;
class LIBGLOWNOTEWIDGETS_TESTS_EXPORT BackgroundStyleWidget : public PropertyWidget
{
    Q_OBJECT
public:
    explicit BackgroundStyleWidget(QWidget *parent = nullptr);
    [[nodiscard]] QString name() const override;
    [[nodiscard]] Property value() const override;
    void setValue(const QVariant &val) override;

private:
    QButtonGroup *m_group = nullptr;
};
