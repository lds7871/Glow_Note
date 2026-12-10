/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once
#include "libglownotewidgets_private_export.h"
#include <QWidget>
class CustomElementsListView;
class CustomElementsManager;
class LIBGLOWNOTEWIDGETS_TESTS_EXPORT CustomElementsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CustomElementsWidget(CustomElementsManager *manager, QWidget *parent = nullptr);
    ~CustomElementsWidget() override;

private:
    CustomElementsListView *const mListView;
};
