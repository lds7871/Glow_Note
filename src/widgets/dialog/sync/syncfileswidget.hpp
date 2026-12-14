/*
 * SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "dialog/configgroupinterface.hpp"
#include "libglownotewidgets_private_export.h"

#include <QJsonArray>

class QLabel;
class QPushButton;
class QTableWidget;

// 「数据同步」设置页：已同步文件分组
// 显示同步服务器上已经同步的文件，可选择后下载到本地
class LIBGLOWNOTEWIDGETS_TESTS_EXPORT SyncFilesWidget : public ConfigGroupInterface
{
    Q_OBJECT
public:
    explicit SyncFilesWidget(QWidget *parent = nullptr);

    void save() override;
    void load() override;

    // 从服务器重新获取文件列表
    void refreshFiles();
    // 设置页中当前编辑（可能尚未保存）的服务器地址
    void setDialogServerUrl(const QString &url);

private Q_SLOTS:
    void slotFileListReceived(const QJsonArray &files, const QString &error);
    void slotDownloadSelected();
    void slotDownloadFinished(const QString &fileName, const QByteArray &data, const QString &error);
    void slotFileUploaded(const QString &fileName);

private:
    QTableWidget *const m_table;
    QPushButton *const m_refreshButton;
    QPushButton *const m_downloadButton;
    QLabel *const m_statusLabel;
    QString m_dialogServerUrl;
};
