// SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QHBoxLayout>
#include <QWidget>
class QAction;
class ActionManager;
class UIContext;
class TopLeftWidgets : public QWidget
{
    Q_OBJECT
public:
    explicit TopLeftWidgets(ActionManager *actionManager, UIContext *uiContext, QWidget *parent = nullptr);

private:
    QHBoxLayout *const m_layout;
    // the generated kcfg setters only assign members (they never emit
    // configChanged), so theme switches must persist via save() and trigger
    // UIContext::slotThemeChanged() explicitly
    UIContext *const m_uiContext;
    // two-mode theme entries (Light / Dark), matching Appearance.ThemeMode;
    // the KColorSchemeMenu scheme list was replaced deliberately: the app
    // offers exactly these two modes instead of every installed Plasma scheme.
    // Direct checkable menu items (no submenu) for reliable popups.
    QAction *mLightAction{nullptr};
    QAction *mDarkAction{nullptr};
};
