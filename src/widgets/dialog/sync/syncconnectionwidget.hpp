/*
 * SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "dialog/configgroupinterface.hpp"
#include "libglownotewidgets_private_export.h"

class QCheckBox;
class QLabel;
class QLineEdit;
class QPushButton;

// 「数据同步」设置页：服务器连接分组
// - 是否启用（默认不启用）
// - 链接服务器输入框 + 测试链接按钮
class LIBGLOWNOTEWIDGETS_TESTS_EXPORT SyncConnectionWidget : public ConfigGroupInterface
{
    Q_OBJECT
public:
    explicit SyncConnectionWidget(QWidget *parent = nullptr);

    void save() override;
    void load() override;

Q_SIGNALS:
    void syncEnabledChanged(bool enabled);
    // 链接测试结束（ok 表示是否通过）
    void connectionTested(bool ok);
    // 链接服务器输入框内容变化（设置页中尚未保存的编辑值）
    void serverUrlEdited(const QString &url);

private Q_SLOTS:
    void slotEnableChanged();
    void slotTestConnection();
    void slotConnectionTestFinished(bool ok, const QString &error);
    void slotConnectionStateChanged();

private:
    void updateStatus();

    QCheckBox *const m_enabled;
    QLineEdit *const m_url;
    QPushButton *const m_testButton;
    QLabel *const m_statusLabel;
};
