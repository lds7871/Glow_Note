/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "libglownotewidgets_private_export.h"
#include <QToolButton>

class LIBGLOWNOTEWIDGETS_TESTS_EXPORT ButtonActionsWidget : public QToolButton
{
    Q_OBJECT
public:
    explicit ButtonActionsWidget(QWidget *parent = nullptr);
    ~ButtonActionsWidget() override;
};
