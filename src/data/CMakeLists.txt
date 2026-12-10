# SPDX-FileCopyrightText: 2025-2026 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-2-Clause
install(PROGRAMS org.kde.glownote.desktop DESTINATION ${KDE_INSTALL_APPDIR})
install(FILES org.kde.glownote.metainfo.xml DESTINATION ${KDE_INSTALL_METAINFODIR})
install(FILES application-x-glownote.xml DESTINATION ${KDE_INSTALL_MIMEDIR})
update_xdg_mimetypes(${KDE_INSTALL_MIMEDIR})
