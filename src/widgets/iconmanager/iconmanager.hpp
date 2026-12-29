// SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QHash>
#include <QObject>
class QAction;
class QAbstractButton;
class QIcon;
class QString;

class IconManager : public QObject
{
    Q_OBJECT
public:
    static IconManager &instance();
    explicit IconManager();

    // Theme-adaptive icon for system icon-theme names (the replacement for
    // QIcon::fromTheme() across the UI).
    //
    // Theme icons (Breeze & co.) carry colors tuned for light backgrounds, so
    // on the app's dark HUD panels, menus and popups they turn into dark
    // glyphs that are nearly invisible. This wrapper re-colors the icon to
    // the application palette's window-text color at paint time: dark mode
    // gets light glyphs, light mode keeps dark ones. Because the color is
    // resolved while painting, runtime theme switches pick up automatically
    // without re-registering every widget.
    static QIcon uiIcon(const QString &themeName);

    void setIcon(QAction *action, const QString &iconName);
    void setIcon(QAbstractButton *button, const QString &iconName);
    void slotUpdateIcons(bool isDarkTheme);

Q_SIGNALS:
    void requestIconUpdate();

private:
    QHash<QAction *, QString> m_actionMap;
    QHash<QAbstractButton *, QString> m_buttonMap;
};
