# SPDX-FileCopyrightText: 2025 Laurent Montel <montel@kde.org>
# SPDX-License-Identifier: BSD-3-Clause

add_definitions(-DGLOWNOTE_DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")
add_definitions(-DGLOWNOTE_BINARY_DATA_DIR="${CMAKE_CURRENT_BINARY_DIR}/data")

if(ENABLE_PCH)
    file(GENERATE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/empty_pch.cpp CONTENT "/*empty file*/")
    file(
        GENERATE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/libglownotewidgets_pch.h
        CONTENT
            "#pragma once\n
        #include <QObject>\n
        #include <QTest>\n
        #include <QJsonDocument>\n
        #include <QJsonObject>\n
        #include <QSignalSpy>\n"
    )
    add_library(libglownotewidgets_test_pch STATIC ${CMAKE_CURRENT_BINARY_DIR}/empty_pch.cpp)
    target_precompile_headers(libglownotewidgets_test_pch PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/libglownotewidgets_pch.h)
    target_link_libraries(
        libglownotewidgets_test_pch
        libglownotewidgets
        glownotewidgetshelper
        Qt::Test
    )
endif()

add_library(glownotewidgetshelper STATIC)
target_sources(
    glownotewidgetshelper
    PRIVATE
        glownote_autotest_helper.cpp
        glownote_autotest_helper.hpp
)
target_link_libraries(
    glownotewidgetshelper
    Qt::Test
    Qt::Core
)

macro(add_glownote_unittest _source)
    get_filename_component(_name ${_source} NAME_WE)
    ecm_add_test(${_source} ${_name}.hpp TEST_NAME ${_name}
        LINK_LIBRARIES Qt::Test libglownotewidgets Qt::Widgets glownotewidgetshelper
    )
endmacro()

add_glownote_unittest(glownotecommandlineparsertest.cpp)
add_glownote_unittest(saveasjobtest.cpp)
add_glownote_unittest(serializejobtest.cpp)
add_glownote_unittest(buttonactionswidgettest.cpp)
add_glownote_unittest(stokestylewidgettest.cpp)
add_glownote_unittest(opacitywidgettest.cpp)
add_glownote_unittest(propertymanagertest.cpp)
add_glownote_unittest(rectangletooltest.cpp)
add_glownote_unittest(arrowtooltest.cpp)
add_glownote_unittest(ellipsetooltest.cpp)
add_glownote_unittest(linetooltest.cpp)
add_glownote_unittest(diamondtooltest.cpp)
add_glownote_unittest(alignmentwidgettest.cpp)
add_glownote_unittest(textalignmentwidgettest.cpp)
add_glownote_unittest(liststylewidgettest.cpp)
add_glownote_unittest(autosavejobutiltest.cpp)
add_glownote_unittest(fontstylewidgettest.cpp)
add_glownote_unittest(restoreautosavejobtest.cpp)
add_glownote_unittest(configuregeneralwidgettest.cpp)
add_glownote_unittest(selectiontooltest.cpp)
add_glownote_unittest(backgroundstylewidgettest.cpp)
add_glownote_unittest(fontfamilywidgettest.cpp)
add_glownote_unittest(commandhistorytest.cpp)
add_glownote_unittest(orderedlisttest.cpp)
add_glownote_unittest(svgexporttest.cpp)
add_glownote_unittest(imagetooltest.cpp)
add_glownote_unittest(pagetest.cpp)
add_glownote_unittest(pagemanagertest.cpp)
add_glownote_unittest(pagemodeltest.cpp)
add_glownote_unittest(touchgesturetest.cpp)
set_tests_properties(
    svgexporttest
    PROPERTIES
        ENVIRONMENT
            "LSAN_OPTIONS=suppressions=${CMAKE_SOURCE_DIR}/sanitizers.supp"
)

add_glownote_unittest(cornerrectangletypewidgettest.cpp)
add_glownote_unittest(customelementswidgettest.cpp)
add_glownote_unittest(customelementslistviewtest.cpp)
add_glownote_unittest(syncwidgettest.cpp)
