# SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
#
# SPDX-License-Identifier: BSD-2-Clause
set(GLOWNOTE_LIB_SOVERSION "0")
add_subdirectory(config)
add_subdirectory(gui)
add_subdirectory(widgets)
add_subdirectory(apps)
add_subdirectory(icons)
add_subdirectory(data)
add_subdirectory(plugins)

# Set bundle properties for macOS / iOS.
if(APPLE)
    set_target_properties(
        glownote
        PROPERTIES
            MACOSX_BUNDLE_DISPLAY_NAME
                "GlowNote"
            MACOSX_BUNDLE_BUNDLE_NAME
                "GlowNote"
            MACOSX_BUNDLE_LONG_VERSION_STRING
                "GlowNote ${PROJECT_VERSION}"
            MACOSX_BUNDLE_SHORT_VERSION_STRING
                "${PROJECT_VERSION}"
            MACOSX_BUNDLE_BUNDLE_VERSION
                "${PROJECT_VERSION}"
            MACOSX_BUNDLE_GUI_IDENTIFIER
                "org.kde.glownote"
            MACOSX_BUNDLE_COPYRIGHT
                "2025-2026 The GlowNote Developers"
    )
endif()
