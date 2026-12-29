/*
 * SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "iconmanager/iconmanager.hpp"
#include "syncconnectionwidget.hpp"

#include "glownoteglobalconfig.h"
#include "sync/syncmanager.hpp"

#include <KLocalizedString>
#include <QCheckBox>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

using namespace Qt::StringLiterals;

SyncConnectionWidget::SyncConnectionWidget(QWidget *parent)
    : ConfigGroupInterface{parent, i18n("Server Connection")}
    , m_enabled{new QCheckBox{this}}
    , m_url{new QLineEdit{this}}
    , m_testButton{new QPushButton{this}}
    , m_statusLabel{new QLabel{this}}
{
    // 是否启用
    m_enabled->setText(i18n("Enable data synchronization"));
    connect(m_enabled, &QCheckBox::checkStateChanged, this, &SyncConnectionWidget::slotEnableChanged);

    // 链接服务器
    auto urlLabel = new QLabel(i18n("Server URL"), this);
    m_url->setPlaceholderText(QStringLiteral("http://localhost:5000"));
    m_url->setClearButtonEnabled(true);

    m_testButton->setText(i18n("Test Connection"));
    m_testButton->setIcon(IconManager::uiIcon(u"network-connectivity-indicator-symbolic"_s));
    connect(m_testButton, &QPushButton::clicked, this, &SyncConnectionWidget::slotTestConnection);

    connect(m_url, &QLineEdit::textChanged, this, &SyncConnectionWidget::serverUrlEdited);

    auto urlLayout = new QHBoxLayout;
    urlLayout->setContentsMargins(0, 0, 0, 0);
    urlLayout->addWidget(m_url);
    urlLayout->addWidget(m_testButton);

    m_statusLabel->setWordWrap(true);

    m_layout->addWidget(m_enabled);
    m_layout->addWidget(urlLabel);
    m_layout->addLayout(urlLayout);
    m_layout->addWidget(m_statusLabel);

    connect(SyncManager::self(), &SyncManager::connectionStateChanged, this, &SyncConnectionWidget::slotConnectionStateChanged);
    // 测试结束信号必须单独连接：重复测试（验证态不变）时 connectionStateChanged 不会发射
    connect(SyncManager::self(), &SyncManager::connectionTestFinished, this, &SyncConnectionWidget::slotConnectionTestFinished);

    // for tests
    m_enabled->setObjectName(u"m_enabled"_s);
    m_url->setObjectName(u"m_url"_s);
    m_testButton->setObjectName(u"m_testButton"_s);
    m_statusLabel->setObjectName(u"m_statusLabel"_s);
}

void SyncConnectionWidget::save()
{
    GlowNoteGlobalConfig::self()->setSyncEnabled(m_enabled->isChecked());
    GlowNoteGlobalConfig::self()->setSyncServerUrl(m_url->text().trimmed());
    GlowNoteGlobalConfig::self()->save();
}

void SyncConnectionWidget::load()
{
    m_url->setText(GlowNoteGlobalConfig::self()->syncServerUrl());
    m_enabled->setChecked(GlowNoteGlobalConfig::self()->syncEnabled());
    updateStatus();

    // 已启用但连接尚未验证时，后台静默测试一次（通过后方可自动同步）
    if (m_enabled->isChecked() && !SyncManager::self()->serverUrl().isEmpty() && !SyncManager::self()->isConnectionVerified()) {
        SyncManager::self()->requestConnectionTest(m_url->text());
    }
}

void SyncConnectionWidget::slotEnableChanged()
{
    const bool enabled = m_enabled->isChecked();
    updateStatus();
    Q_EMIT syncEnabledChanged(enabled);

    if (enabled && !SyncManager::self()->serverUrl().isEmpty()) {
        SyncManager::self()->requestConnectionTest(m_url->text());
    }
}

void SyncConnectionWidget::slotTestConnection()
{
    m_testButton->setEnabled(false);
    m_statusLabel->setText(i18n("Testing connection..."));
    // 使用输入框中当前编辑的地址（可能尚未保存）
    SyncManager::self()->requestConnectionTest(m_url->text());
}

void SyncConnectionWidget::slotConnectionTestFinished(bool ok, const QString &error)
{
    m_testButton->setEnabled(m_enabled->isChecked());

    if (ok) {
        m_statusLabel->setText(i18n("Connection successful. Files will be synchronized automatically on save."));
    } else {
        m_statusLabel->setText(i18n("Connection failed: %1", error));
    }

    Q_EMIT connectionTested(ok);
}

void SyncConnectionWidget::slotConnectionStateChanged()
{
    // 例如：保存时上传失败导致连接失效，需要同步刷新状态文本
    updateStatus();
}

void SyncConnectionWidget::updateStatus()
{
    const bool enabled = m_enabled->isChecked();
    m_url->setEnabled(enabled);
    m_testButton->setEnabled(enabled);

    if (!enabled) {
        m_statusLabel->setText(i18n("Data synchronization is not enabled"));
    } else if (!SyncManager::self()->isConnectionVerified()) {
        m_statusLabel->setText(i18n("Connection not verified. Please test the connection first."));
    } else {
        m_statusLabel->setText(i18n("Connected. Files will be synchronized automatically on save."));
    }
}

#include "moc_syncconnectionwidget.cpp"
