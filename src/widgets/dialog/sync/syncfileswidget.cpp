/*
 * SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "iconmanager/iconmanager.hpp"
#include "syncfileswidget.hpp"

#include "glownoteglobalconfig.h"
#include "sync/syncmanager.hpp"

#include <KLocalizedString>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QIcon>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QStandardPaths>
#include <QTableWidget>
#include <QTableWidgetItem>

using namespace Qt::StringLiterals;

namespace
{
QString formatFileSize(qint64 size)
{
    if (size < 1024) {
        return QStringLiteral("%1 B").arg(size);
    }

    double value = size / 1024.0;
    const char *unit = "KB";
    if (value >= 1024.0) {
        value /= 1024.0;
        unit = "MB";
    }
    if (value >= 1024.0) {
        value /= 1024.0;
        unit = "GB";
    }
    return QStringLiteral("%1 %2").arg(value, 0, 'f', 1).arg(QLatin1String(unit));
}
}

SyncFilesWidget::SyncFilesWidget(QWidget *parent)
    : ConfigGroupInterface{parent, i18n("Synced Files")}
    , m_table{new QTableWidget{this}}
    , m_refreshButton{new QPushButton{this}}
    , m_downloadButton{new QPushButton{this}}
    , m_statusLabel{new QLabel{this}}
{
    m_table->setColumnCount(3);
    m_table->setHorizontalHeaderLabels({i18n("File name"), i18n("Size"), i18n("Modified")});
    m_table->verticalHeader()->setVisible(false);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setMinimumHeight(160);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);

    m_refreshButton->setText(i18n("Refresh"));
    m_refreshButton->setIcon(IconManager::uiIcon(u"view-refresh-symbolic"_s));
    connect(m_refreshButton, &QPushButton::clicked, this, &SyncFilesWidget::refreshFiles);

    m_downloadButton->setText(i18n("Download"));
    m_downloadButton->setIcon(IconManager::uiIcon(u"document-save-symbolic"_s));
    m_downloadButton->setEnabled(false);
    connect(m_downloadButton, &QPushButton::clicked, this, &SyncFilesWidget::slotDownloadSelected);

    connect(m_table, &QTableWidget::itemSelectionChanged, this, [this]() {
        m_downloadButton->setEnabled(m_table->currentRow() >= 0);
    });
    connect(m_table, &QTableWidget::cellDoubleClicked, this, [this](int, int) {
        slotDownloadSelected();
    });

    auto buttonsLayout = new QHBoxLayout;
    buttonsLayout->setContentsMargins(0, 0, 0, 0);
    buttonsLayout->addWidget(m_refreshButton);
    buttonsLayout->addWidget(m_downloadButton);
    buttonsLayout->addStretch(0);

    m_statusLabel->setWordWrap(true);

    m_layout->addWidget(m_table);
    m_layout->addLayout(buttonsLayout);
    m_layout->addWidget(m_statusLabel);

    connect(SyncManager::self(), &SyncManager::fileListReceived, this, &SyncFilesWidget::slotFileListReceived);
    connect(SyncManager::self(), &SyncManager::downloadFinished, this, &SyncFilesWidget::slotDownloadFinished);
    connect(SyncManager::self(), &SyncManager::fileUploaded, this, &SyncFilesWidget::slotFileUploaded);

    // for tests
    m_table->setObjectName(u"m_table"_s);
    m_refreshButton->setObjectName(u"m_refreshButton"_s);
    m_downloadButton->setObjectName(u"m_downloadButton"_s);
    m_statusLabel->setObjectName(u"m_statusLabel"_s);
}

void SyncFilesWidget::save()
{
    // 文件列表无持久化设置
}

void SyncFilesWidget::load()
{
    m_dialogServerUrl = GlowNoteGlobalConfig::self()->syncServerUrl();
    if (!GlowNoteGlobalConfig::self()->syncEnabled()) {
        m_statusLabel->setText(i18n("Data synchronization is not enabled"));
        return;
    }
    refreshFiles();
}

void SyncFilesWidget::setDialogServerUrl(const QString &url)
{
    m_dialogServerUrl = url;
}

void SyncFilesWidget::refreshFiles()
{
    const QString url = m_dialogServerUrl.trimmed().isEmpty() ? SyncManager::self()->serverUrl() : m_dialogServerUrl;
    if (url.trimmed().isEmpty()) {
        m_statusLabel->setText(i18n("No server URL configured"));
        return;
    }

    m_statusLabel->setText(i18n("Loading file list..."));
    m_refreshButton->setEnabled(false);
    SyncManager::self()->requestFileList(url);
}

void SyncFilesWidget::slotFileListReceived(const QJsonArray &files, const QString &error)
{
    m_refreshButton->setEnabled(true);

    if (!error.isEmpty()) {
        m_statusLabel->setText(i18n("Failed to load file list: %1", error));
        return;
    }

    m_table->setRowCount(0);
    for (const QJsonValue &value : files) {
        const QJsonObject fileObject = value.toObject();
        const QString name = fileObject.value(u"name"_s).toString();
        const qint64 size = static_cast<qint64>(fileObject.value(u"size"_s).toDouble());
        const QString modified = fileObject.value(u"modified"_s).toString();

        const int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(name));
        m_table->setItem(row, 1, new QTableWidgetItem(formatFileSize(size)));

        const QDateTime modifiedDateTime = QDateTime::fromString(modified, Qt::ISODate);
        m_table->setItem(row, 2, new QTableWidgetItem(modifiedDateTime.isValid()
                                                         ? modifiedDateTime.toLocalTime().toString(u"yyyy-MM-dd HH:mm"_s)
                                                         : modified));
    }

    m_statusLabel->setText(files.isEmpty()
                             ? i18n("No synced files on the server yet")
                             : i18n("Server files: %1", files.count()));
}

void SyncFilesWidget::slotDownloadSelected()
{
    const int row = m_table->currentRow();
    if (row < 0) {
        return;
    }

    const QString fileName = m_table->item(row, 0)->text();
    if (fileName.isEmpty()) {
        return;
    }

    m_statusLabel->setText(i18n("Downloading %1 ...", fileName));
    m_downloadButton->setEnabled(false);
    SyncManager::self()->downloadFile(fileName, m_dialogServerUrl);
}

void SyncFilesWidget::slotDownloadFinished(const QString &fileName, const QByteArray &data, const QString &error)
{
    m_downloadButton->setEnabled(m_table->currentRow() >= 0);

    if (!error.isEmpty()) {
        m_statusLabel->setText(i18n("Download failed: %1", error));
        return;
    }

    const QString defaultDirectory = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);
    const QString filePath = QFileDialog::getSaveFileName(this,
                                                          i18n("Download File"),
                                                          QDir(defaultDirectory).filePath(fileName));
    if (filePath.isEmpty()) {
        // 用户取消保存
        m_statusLabel->setText(QString());
        return;
    }

    QFile file{filePath};
    if (!file.open(QIODevice::WriteOnly)) {
        m_statusLabel->setText(i18n("Download failed: cannot write %1", filePath));
        return;
    }
    file.write(data);
    file.close();

    m_statusLabel->setText(i18n("Download complete: %1", filePath));
}

void SyncFilesWidget::slotFileUploaded(const QString &fileName)
{
    Q_UNUSED(fileName);

    // 保存后自动上传成功：若设置页正打开则刷新列表
    if (isVisible()) {
        refreshFiles();
    }
}

#include "moc_syncfileswidget.cpp"
