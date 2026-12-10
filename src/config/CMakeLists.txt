# SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
#
# SPDX-License-Identifier: BSD-2-Clause

include(GenerateExportHeader)

add_library(glownoteconfig SHARED)

target_link_libraries(
    glownoteconfig
    PUBLIC
        Qt6::Core
        KF6::ConfigCore
        KF6::ConfigWidgets
)

kconfig_add_kcfg_files(glownoteconfig glownoteglobalconfig.kcfgc)

generate_export_header(glownoteconfig BASE_NAME GLOWNOTECONFIG)

target_include_directories(glownoteconfig PUBLIC "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>")

install(FILES glownoteglobalconfig.kcfg DESTINATION ${KDE_INSTALL_KCFGDIR})

install(
    TARGETS
        glownoteconfig
        ${KDE_INSTALL_TARGETS_DEFAULT_ARGS}
)
