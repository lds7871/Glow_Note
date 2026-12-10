/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "jobs/loadjobutil.hpp"
#include "libglownotewidgets_private_export.h"
#include <QJsonObject>
#include <QObject>
#include <QPointF>
class LIBGLOWNOTEWIDGETS_TESTS_EXPORT DeserializeJob : public QObject
{
    Q_OBJECT
public:
    explicit DeserializeJob(QObject *parent = nullptr);
    ~DeserializeJob() override;

    [[nodiscard]] bool canStart() const;

    void start();
    [[nodiscard]] QJsonObject jsonObject() const;
    void setJsonObject(const QJsonObject &newJsonObject);

Q_SIGNALS:
    void deserializeDone(const LoadJobUtil::DeserializeInfo &info);
    void deserializeFailed();

private:
    LIBGLOWNOTEWIDGETS_NO_EXPORT void deserializeItems();
    LIBGLOWNOTEWIDGETS_NO_EXPORT void deserializePages();
    QJsonObject mJsonObject;
};
