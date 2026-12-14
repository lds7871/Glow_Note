/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "autosavejob.hpp"
#include "context/applicationcontext.hpp"
#include "glownote_autosave_debug.h"
#include "glownoteglobalconfig.h"
#include "jobs/saveasjob.hpp"
#include "page/pagemanager.hpp"
#include "serializer/serializerutils.hpp"
#include "sync/syncmanager.hpp"
#include <QTimer>

AutoSaveJob::AutoSaveJob(ApplicationContext *context, QObject *parent)
    : QObject{parent}
    , mApplicationContext(context)
{
}

AutoSaveJob::~AutoSaveJob() = default;

void AutoSaveJob::start() const
{
    constexpr int mseconds = 60 * 1000;
    QTimer::singleShot(GlowNoteGlobalConfig::self()->delay() * mseconds, this, &AutoSaveJob::saveFile);
}

void AutoSaveJob::saveFile()
{
    const QString fileName = GlowNoteGlobalConfig::self()->path();
    auto saveAsJob = new SaveAsJob(mApplicationContext, this);

    const SaveAsJob::SaveAsInfo info{
        .filePath = fileName,
        .pages = mApplicationContext->pageManager()->pages(),
        .currentPage = mApplicationContext->pageManager()->currentPage(),
        .isAutoSave = true,
    };

    saveAsJob->setSaveAsInfo(info);
    connect(saveAsJob, &SaveAsJob::saveFileDone, this, [fileName, this](const QJsonObject &obj) {
        SerializerUtils::saveInFile(obj, fileName);
        qCDebug(GLOWNOTE_AUTOSAVE_LOG) << "Autosave file done: " << fileName;

        // 数据同步：满足同步条件（已启用且链接测试通过）时自动上传已保存文件
        SyncManager::self()->notifyFileSaved(fileName);

        // Restart timer
        start();
    });

    saveAsJob->start();
}

#include "moc_autosavejob.cpp"
