/*
 * SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "syncmanager.hpp"

#include "glownote_debug.h"
#include "glownoteglobalconfig.h"

#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>

using namespace Qt::StringLiterals;

namespace
{
// 规范化服务器地址：补全 http:// 前缀、去除尾部斜杠；空地址返回空串
QString normalizeServerUrl(const QString &rawUrl)
{
    QString url = rawUrl.trimmed();
    if (url.isEmpty()) {
        return QString();
    }
    if (!url.startsWith(u"http://"_s) && !url.startsWith(u"https://"_s)) {
        url.prepend(u"http://"_s);
    }
    while (url.endsWith(u'/')) {
        url.chop(1);
    }
    return url;
}
}

SyncManager *SyncManager::self()
{
    static SyncManager s_instance;
    return &s_instance;
}

SyncManager::SyncManager(QObject *parent)
    : QObject{parent}
    , m_networkAccessManager{new QNetworkAccessManager(this)}
{
}

QString SyncManager::normalizedServerUrl() const
{
    return normalizeServerUrl(GlowNoteGlobalConfig::self()->syncServerUrl());
}

QString SyncManager::effectiveUrl(const QString &urlOverride) const
{
    return urlOverride.trimmed().isEmpty() ? normalizedServerUrl() : normalizeServerUrl(urlOverride);
}

QString SyncManager::serverUrl() const
{
    return normalizedServerUrl();
}

bool SyncManager::isConnectionVerified() const
{
    return m_connectionVerified;
}

bool SyncManager::isSyncReady() const
{
    return GlowNoteGlobalConfig::self()->syncEnabled()
        && m_connectionVerified
        && !normalizedServerUrl().isEmpty();
}

void SyncManager::setConnectionVerified(bool verified)
{
    if (m_connectionVerified != verified) {
        m_connectionVerified = verified;
        Q_EMIT connectionStateChanged();
    }
}

void SyncManager::requestConnectionTest(const QString &urlOverride)
{
    const QString baseUrl = effectiveUrl(urlOverride);
    if (baseUrl.isEmpty()) {
        setConnectionVerified(false);
        Q_EMIT connectionTestFinished(false, QStringLiteral("server url is not configured"));
        return;
    }
    if (m_connectionTestInProgress) {
        return;
    }
    m_connectionTestInProgress = true;

    QNetworkRequest request{QUrl(baseUrl + u"/api/status"_s)};
    request.setTransferTimeout(5000);
    QNetworkReply *reply = m_networkAccessManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        m_connectionTestInProgress = false;

        if (reply->error() != QNetworkReply::NoError) {
            setConnectionVerified(false);
            Q_EMIT connectionTestFinished(false, reply->errorString());
            return;
        }

        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        const bool ok = doc.isObject() && doc.object().value(u"status"_s).toString() == u"ok"_s;
        setConnectionVerified(ok);
        Q_EMIT connectionTestFinished(ok, ok ? QString() : QStringLiteral("invalid server response"));
    });
}

void SyncManager::requestFileList(const QString &urlOverride)
{
    const QString baseUrl = effectiveUrl(urlOverride);
    if (baseUrl.isEmpty()) {
        Q_EMIT fileListReceived(QJsonArray(), QStringLiteral("server url is not configured"));
        return;
    }

    QNetworkRequest request{QUrl(baseUrl + u"/api/files"_s)};
    request.setTransferTimeout(10000);
    QNetworkReply *reply = m_networkAccessManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            Q_EMIT fileListReceived(QJsonArray(), reply->errorString());
            return;
        }

        const QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        if (!doc.isObject()) {
            Q_EMIT fileListReceived(QJsonArray(), QStringLiteral("invalid server response"));
            return;
        }
        Q_EMIT fileListReceived(doc.object().value(u"files"_s).toArray(), QString());
    });
}

void SyncManager::downloadFile(const QString &fileName, const QString &urlOverride)
{
    const QString baseUrl = effectiveUrl(urlOverride);
    if (baseUrl.isEmpty()) {
        Q_EMIT downloadFinished(fileName, QByteArray(), QStringLiteral("server url is not configured"));
        return;
    }

    const QString encodedName = QString::fromUtf8(QUrl::toPercentEncoding(fileName));
    const QUrl url(baseUrl + u"/api/files/download?name="_s + encodedName);
    QNetworkRequest request{url};
    request.setTransferTimeout(30000);
    QNetworkReply *reply = m_networkAccessManager->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply, fileName]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            Q_EMIT downloadFinished(fileName, QByteArray(), reply->errorString());
            return;
        }
        Q_EMIT downloadFinished(fileName, reply->readAll(), QString());
    });
}

void SyncManager::notifyFileSaved(const QString &filePath)
{
    if (!isSyncReady()) {
        qCDebug(GLOWNOTE_LOG) << "Sync not ready (enabled/verified/url), skip uploading:" << filePath;
        return;
    }

    QFile file{filePath};
    if (!file.open(QIODevice::ReadOnly)) {
        qCWarning(GLOWNOTE_LOG) << "Sync: cannot read saved file" << filePath;
        return;
    }
    const QByteArray data = file.readAll();
    file.close();

    sendUpload(filePath, data);
}

void SyncManager::sendUpload(const QString &filePath, const QByteArray &data)
{
    const QString fileName = QFileInfo(filePath).fileName();
    const QString encodedName = QString::fromUtf8(QUrl::toPercentEncoding(fileName));
    const QUrl url(normalizedServerUrl() + u"/api/files/upload?name="_s + encodedName);

    QNetworkRequest request{url};
    request.setTransferTimeout(30000);
    request.setHeader(QNetworkRequest::ContentTypeHeader, u"application/octet-stream"_s);

    QNetworkReply *reply = m_networkAccessManager->post(request, data);
    connect(reply, &QNetworkReply::finished, this, [this, reply, fileName]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            // 上传失败说明连接已失效：清除「测试通过」状态，需重新通过链接测试后才会继续同步
            qCWarning(GLOWNOTE_LOG) << "Sync upload failed:" << fileName << reply->errorString();
            setConnectionVerified(false);
            Q_EMIT uploadFailed(fileName, reply->errorString());
            return;
        }

        qCDebug(GLOWNOTE_LOG) << "Sync upload ok:" << fileName;
        Q_EMIT fileUploaded(fileName);
    });
}

#include "moc_syncmanager.cpp"
