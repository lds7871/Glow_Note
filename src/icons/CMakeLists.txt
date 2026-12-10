# SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-2-Clause
set(icons
    16-apps-glownote.png
    32-apps-glownote.png
    # 48-apps-glownote.png remove temporarily as it causes the icon to look blurry in apps.kde.org/glownote
    64-apps-glownote.png
    128-apps-glownote.png
    256-apps-glownote.png
    sc-apps-glownote.svg
    32-mimetypes-application-x-glownote.png
    64-mimetypes-application-x-glownote.png
)

set(all_icons ${icons})

ecm_install_icons(ICONS ${all_icons}
    DESTINATION ${KDE_INSTALL_ICONDIR}
    THEME hicolor
)
