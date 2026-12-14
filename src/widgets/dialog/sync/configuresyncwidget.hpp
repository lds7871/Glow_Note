/*
 * SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once
#include "libglownotewidgets_private_export.h"
#include <QWidget>

class SyncConnectionWidget;
class SyncFilesWidget;

// 「数据同步」设置页
class LIBGLOWNOTEWIDGETS_TESTS_EXPORT ConfigureSyncWidget : public QWidget
{
public:
    explicit ConfigureSyncWidget(QWidget *parent = nullptr);
    ~ConfigureSyncWidget() override;

    void save();
    void load();
    void restoreToDefaults();

private:
    SyncConnectionWidget *const m_connectionWidget;
    SyncFilesWidget *const m_filesWidget;
};