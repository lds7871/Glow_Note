# SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
#
# SPDX-License-Identifier: BSD-2-Clause

add_executable(
    glownote
    main.cpp
    glownote.qrc
)

target_link_libraries(
    glownote
    KF6::Crash
    KF6::CoreAddons
    KF6::IconThemes
    KF6::ConfigWidgets
    Qt::Widgets
    libglownotewidgets
    glownoteconfig
)

file(GLOB_RECURSE GLOWNOTE_ICONS "${PROJECT_SOURCE_DIR}/src/icons/*-apps-glownote.png")
set(appIcons)
ecm_add_app_icon(appIcons ICONS "${GLOWNOTE_ICONS}")
target_sources(glownote PRIVATE ${appIcons})

install(
    TARGETS
        glownote
        ${KDE_INSTALL_TARGETS_DEFAULT_ARGS}
)
if(BUILD_TESTING)
    add_subdirectory(autotests)
endif()
