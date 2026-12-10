/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "libglownotewidgets_private_export.h"
#include <QListView>
class ActionManager;
class LIBGLOWNOTEWIDGETS_TESTS_EXPORT PagesListView : public QListView
{
    Q_OBJECT
public:
    explicit PagesListView(ActionManager *actionManager, QWidget *parent = nullptr);
    ~PagesListView() override;

    void setModel(QAbstractItemModel *model) override;

    [[nodiscard]] QSize sizeHint() const override;
    [[nodiscard]] QSize minimumSizeHint() const override;

protected:
    void contextMenuEvent(QContextMenuEvent *event) override;

private:
    LIBGLOWNOTEWIDGETS_NO_EXPORT void slotSelectCurrentPage();
    LIBGLOWNOTEWIDGETS_NO_EXPORT void slotCurrentRowChanged(const QModelIndex &current);
    LIBGLOWNOTEWIDGETS_NO_EXPORT void movePage(int row, int destinationRow);
    ActionManager *const mActionManager;
};
