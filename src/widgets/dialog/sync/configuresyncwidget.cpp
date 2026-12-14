/*
 * SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "configuresyncwidget.hpp"

#include "glownoteglobalconfig.h"
#include "syncconnectionwidget.hpp"
#include "syncfileswidget.hpp"

#include <QVBoxLayout>

using namespace Qt::StringLiterals;

ConfigureSyncWidget::ConfigureSyncWidget(QWidget *parent)
    : QWidget{parent}
    , m_connectionWidget{new SyncConnectionWidget{this}}
    , m_filesWidget{new SyncFilesWidget{this}}
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);

    mainLayout->addWidget(m_connectionWidget);
    mainLayout->addWidget(m_filesWidget);
    mainLayout->addStretch(0);

    m_connectionWidget->setObjectName(u"m_connectionWidget"_s);
    m_filesWidget->setObjectName(u"m_filesWidget"_s);

    // 链接测试通过后刷新文件列表
    connect(m_connectionWidget, &SyncConnectionWidget::connectionTested, this, [this](bool ok) {
        if (ok) {
            m_filesWidget->refreshFiles();
        }
    });

    // 勾选启用后加载文件列表
    connect(m_connectionWidget, &SyncConnectionWidget::syncEnabledChanged, this, [this](bool enabled) {
        if (enabled) {
            m_filesWidget->load();
        }
    });

    // 链接服务器输入框编辑时，同步给文件列表部件（列表/下载使用当前编辑地址）
    connect(m_connectionWidget, &SyncConnectionWidget::serverUrlEdited, m_filesWidget, [this](const QString &url) {
        m_filesWidget->setDialogServerUrl(url);
    });
}

ConfigureSyncWidget::~ConfigureSyncWidget() = default;

void ConfigureSyncWidget::save()
{
    m_connectionWidget->save();
    m_filesWidget->save();
}

void ConfigureSyncWidget::load()
{
    m_connectionWidget->load();
    m_filesWidget->load();
}

void ConfigureSyncWidget::restoreToDefaults()
{
    const bool bUseDefaults = GlowNoteGlobalConfig::self()->useDefaults(true);
    m_connectionWidget->load();
    m_filesWidget->load();
    GlowNoteGlobalConfig::self()->useDefaults(bUseDefaults);
}
