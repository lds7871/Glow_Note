/*
 * SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "libglownotewidgets_private_export.h"
#include <QJsonArray>
#include <QObject>
#include <QString>

class QNetworkAccessManager;

// 数据同步管理器（单例）：集中负责与同步服务器的全部通信。
//
// 同步条件：配置「Sync/Enabled」已启用 且 链接测试已通过（isConnectionVerified）。
// 条件满足时，每次保存文件后（notifyFileSaved）自动把该文件上传到服务器；
// 上传失败视为连接已失效，会清除「测试通过」状态，需重新通过链接测试。
class LIBGLOWNOTEWIDGETS_TESTS_EXPORT SyncManager : public QObject
{
    Q_OBJECT
public:
    static SyncManager *self();

    // 同步是否就绪：已启用 + 连接已验证 + 服务器地址有效
    bool isSyncReady() const;
    bool isConnectionVerified() const;
    // 规范化后的服务器地址（补全 http:// 前缀、去除尾部斜杠）；未配置时为空
    QString serverUrl() const;
    void setConnectionVerified(bool verified);

    // 文件保存完成后调用：满足同步条件时自动上传该文件
    void notifyFileSaved(const QString &filePath);

public Q_SLOTS:
    // urlOverride 非空时优先使用（设置页中尚未保存的编辑值），否则使用配置中的服务器地址
    void requestConnectionTest(const QString &urlOverride = QString());
    void requestFileList(const QString &urlOverride = QString());
    void downloadFile(const QString &fileName, const QString &urlOverride = QString());

Q_SIGNALS:
    // 连接验证状态变化（测试通过/失败、上传失败失效等）
    void connectionStateChanged();
    // error 在成功时为空
    void connectionTestFinished(bool ok, const QString &error);
    void fileListReceived(const QJsonArray &files, const QString &error);
    void downloadFinished(const QString &fileName, const QByteArray &data, const QString &error);
    void fileUploaded(const QString &fileName);
    void uploadFailed(const QString &fileName, const QString &error);

private:
    explicit SyncManager(QObject *parent = nullptr);

    QString normalizedServerUrl() const;
    QString effectiveUrl(const QString &urlOverride) const;
    void sendUpload(const QString &filePath, const QByteArray &data);

    QNetworkAccessManager *const m_networkAccessManager;
    bool m_connectionVerified = false;
    bool m_connectionTestInProgress = false;
};
