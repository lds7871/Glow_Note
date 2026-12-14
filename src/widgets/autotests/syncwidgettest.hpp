/*
 * SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include <QObject>

class SyncWidgetTest : public QObject
{
    Q_OBJECT
public:
    explicit SyncWidgetTest(QObject *parent = nullptr);
    ~SyncWidgetTest() override = default;

private Q_SLOTS:
    void shouldHaveDefaultValues();
};