# SPDX-FileCopyrightText: 2025-2026 Laurent Montel <montel@kde.org>
#
# SPDX-License-Identifier: BSD-2-Clause

add_library(libglownotewidgets)

include_directories(${CMAKE_CURRENT_BINARY_DIR})

target_sources(
    libglownotewidgets
    PRIVATE
        item/itemcache/itemcache.cpp
        item/itemcache/itemcache.hpp
        canvas/canvas.cpp
        canvas/canvas.hpp
        command/commandhistory.cpp
        command/commandhistory.hpp
        command/deselectcommand.cpp
        command/deselectcommand.hpp
        command/groupcommand.cpp
        command/groupcommand.hpp
        command/insertitemcommand.cpp
        command/insertitemcommand.hpp
        command/itemcommand.cpp
        command/itemcommand.hpp
        command/moveitemcommand.cpp
        command/moveitemcommand.hpp
        command/resizeitemcommand.cpp
        command/resizeitemcommand.hpp
        command/lineresizeitemcommand.cpp
        command/lineresizeitemcommand.hpp
        command/rotateitemcommand.cpp
        command/rotateitemcommand.hpp
        command/removeitemcommand.cpp
        command/removeitemcommand.hpp
        command/selectcommand.cpp
        command/selectcommand.hpp
        command/ungroupcommand.cpp
        command/ungroupcommand.hpp
        command/updatepropertycommand.cpp
        command/updatepropertycommand.hpp
        command/alignitemcommand.hpp
        command/alignitemcommand.cpp
        command/lockcommand.hpp
        command/lockcommand.cpp
        command/zordercommand.hpp
        command/zordercommand.cpp
        command/commandbase.hpp
        command/commandbase.cpp
        components/bottomleftwidgets.cpp
        components/bottomleftwidgets.hpp
        components/propertybar.cpp
        components/propertybar.hpp
        components/toolbar.cpp
        components/toolbar.hpp
        components/frame.cpp
        components/frame.hpp
        components/topwidgets.cpp
        components/topwidgets.hpp
        components/topleftwidgets.cpp
        components/topleftwidgets.hpp
        components/toolbuttonselectplugin.hpp
        components/toolbuttonselectplugin.cpp
        components/flowlayout.hpp
        components/flowlayout.cpp
        components/toolbuttonspluginwidget.hpp
        components/toolbuttonspluginwidget.cpp
        components/toolbuttonplugin.hpp
        components/toolbuttonplugin.cpp
        context/applicationcontext.cpp
        context/applicationcontext.hpp
        context/coordinatetransformer.cpp
        context/coordinatetransformer.hpp
        context/renderingcontext.cpp
        context/renderingcontext.hpp
        context/selectioncontext.cpp
        context/selectioncontext.hpp
        context/spatialcontext.cpp
        context/spatialcontext.hpp
        context/uicontext.cpp
        context/uicontext.hpp
        context/aboutdata.hpp
        context/aboutdata.cpp

        controller/controller.cpp
        controller/controller.hpp
        data-structures/cachegrid.cpp
        data-structures/cachegrid.hpp
        data-structures/orderedlist.cpp
        data-structures/orderedlist.hpp
        data-structures/quadtree.cpp
        data-structures/quadtree.hpp
        data-structures/quadtree.ipp
        event/event.cpp
        event/event.hpp
        keybindings/actionmanager.cpp
        keybindings/actionmanager.hpp
        keybindings/keybindmanager.cpp
        keybindings/keybindmanager.hpp
        properties/widgets/actionswidget.cpp
        properties/widgets/actionswidget.hpp
        properties/widgets/erasersizewidget.cpp
        properties/widgets/erasersizewidget.hpp
        properties/widgets/arrowtypewidget.cpp
        properties/widgets/arrowtypewidget.hpp
        properties/widgets/startarrowtypewidget.cpp
        properties/widgets/startarrowtypewidget.hpp
        properties/widgets/endarrowtypewidget.cpp
        properties/widgets/endarrowtypewidget.hpp
        properties/widgets/fontfamilywidget.cpp
        properties/widgets/fontfamilywidget.hpp
        properties/widgets/fontsizewidget.cpp
        properties/widgets/fontsizewidget.hpp
        properties/widgets/fontstylewidget.cpp
        properties/widgets/fontstylewidget.hpp
        properties/widgets/propertymanager.cpp
        properties/widgets/propertymanager.hpp
        properties/widgets/propertywidget.cpp
        properties/widgets/propertywidget.hpp
        properties/widgets/backgroundcolorwidget.cpp
        properties/widgets/backgroundcolorwidget.hpp
        properties/widgets/strokecolorwidget.cpp
        properties/widgets/strokecolorwidget.hpp
        properties/widgets/colorwidgetbase.cpp
        properties/widgets/colorwidgetbase.hpp
        properties/widgets/strokewidthwidget.cpp
        properties/widgets/strokewidthwidget.hpp
        properties/widgets/buttonactionswidget.hpp
        properties/widgets/buttonactionswidget.cpp
        properties/widgets/stokestylewidget.hpp
        properties/widgets/stokestylewidget.cpp
        properties/widgets/opacitywidget.hpp
        properties/widgets/opacitywidget.cpp
        properties/widgets/alignmentwidget.hpp
        properties/widgets/alignmentwidget.cpp
        properties/widgets/zorderwidget.hpp
        properties/widgets/zorderwidget.cpp
        properties/widgets/backgroundstylewidget.cpp
        properties/widgets/backgroundstylewidget.hpp
        properties/widgets/backgroundstyleactionswidget.h
        properties/widgets/backgroundstyleactionswidget.cpp
        properties/widgets/strokestyleactionswidget.hpp
        properties/widgets/strokestyleactionswidget.cpp
        properties/widgets/textalignmentwidget.hpp
        properties/widgets/textalignmentwidget.cpp
        properties/widgets/liststylewidget.hpp
        properties/widgets/liststylewidget.cpp
        properties/widgets/texthighlightwidget.hpp
        properties/widgets/texthighlightwidget.cpp
        properties/widgets/cornerrectangletypewidget.hpp
        properties/widgets/cornerrectangletypewidget.cpp
        tools/arrowtool.cpp
        tools/arrowtool.hpp
        tools/drawingtool.cpp
        tools/drawingtool.hpp
        tools/ellipsetool.cpp
        tools/ellipsetool.hpp
        tools/erasertool.cpp
        tools/erasertool.hpp
        tools/freeformtool.cpp
        tools/freeformtool.hpp
        tools/linetool.cpp
        tools/linetool.hpp
        tools/movetool.cpp
        tools/movetool.hpp
        tools/linedrawingtool.cpp
        tools/linedrawingtool.hpp
        tools/polygondrawingtool.cpp
        tools/polygondrawingtool.hpp
        tools/rectangletool.cpp
        tools/rectangletool.hpp
        tools/diamondtool.cpp
        tools/diamondtool.hpp
        tools/selectiontool/selectiontool.cpp
        tools/selectiontool/selectiontool.hpp
        tools/texttool.cpp
        tools/texttool.hpp
        tools/tool.cpp
        tools/tool.hpp
        tools/customtool.hpp
        tools/customtool.cpp
        tools/imagetool.cpp
        tools/imagetool.hpp
        transformhandler/transformhandler.hpp
        transformhandler/transformhandler.cpp
        transformhandler/linemovetransformhandler.hpp
        transformhandler/linemovetransformhandler.cpp
        transformhandler/lineresizetransformhandler.hpp
        transformhandler/lineresizetransformhandler.cpp
        transformhandler/movetransformhandler.hpp
        transformhandler/movetransformhandler.cpp
        transformhandler/resizetransformhandler.hpp
        transformhandler/resizetransformhandler.cpp
        transformhandler/rotatetransformhandler.hpp
        transformhandler/rotatetransformhandler.cpp
        window/boardlayout.cpp
        window/boardlayout.hpp
        window/window.cpp
        window/window.hpp
        resources/res.qrc
        glownotecommandlineparser.hpp
        glownotecommandlineparser.cpp
        jobs/serializejob.hpp
        jobs/serializejob.cpp
        jobs/saveasjob.cpp
        jobs/saveasjob.hpp
        jobs/deserializejob.hpp
        jobs/deserializejob.cpp
        jobs/loadjob.hpp
        jobs/loadjob.cpp
        jobs/autosavejob.hpp
        jobs/autosavejob.cpp
        jobs/autosavejobutil.hpp
        jobs/autosavejobutil.cpp
        jobs/restoreautosavejob.hpp
        jobs/restoreautosavejob.cpp
        jobs/loadjobutil.hpp
        jobs/loadjobutil.cpp
        dialog/configuresettingsdialog.cpp
        dialog/configuresettingsdialog.hpp
        dialog/configgroupinterface.cpp
        dialog/configgroupinterface.hpp
        dialog/general/configuregeneralwidget.hpp
        dialog/general/configuregeneralwidget.cpp
        dialog/general/autosavewidget.hpp
        dialog/general/autosavewidget.cpp
        dialog/general/canvascolorwidget.hpp
        dialog/general/canvascolorwidget.cpp
        dialog/general/referencebaselinewidget.hpp
        dialog/general/referencebaselinewidget.cpp
        dialog/general/ruledlineswidget.hpp
        dialog/general/ruledlineswidget.cpp
        dialog/general/defaultcolorswidget.hpp
        dialog/general/defaultcolorswidget.cpp
        dialog/misc/configuremiscwidget.hpp
        dialog/misc/configuremiscwidget.cpp
        dialog/misc/powermanagerwidget.hpp
        dialog/misc/powermanagerwidget.cpp
        dialog/input/configureinputwidget.hpp
        dialog/input/configureinputwidget.cpp
        dialog/input/freehandsettingswidget.hpp
        dialog/input/freehandsettingswidget.cpp
        dialog/input/selectionsettingswidget.hpp
        dialog/input/selectionsettingswidget.cpp
        dialog/sync/configuresyncwidget.hpp
        dialog/sync/configuresyncwidget.cpp
        dialog/sync/syncconnectionwidget.hpp
        dialog/sync/syncconnectionwidget.cpp
        dialog/sync/syncfileswidget.hpp
        dialog/sync/syncfileswidget.cpp
        sync/syncmanager.hpp
        sync/syncmanager.cpp
        iconmanager/iconmanager.hpp
        iconmanager/iconmanager.cpp
        mime/glownotemimehandler.cpp
        mime/glownotemimehandler.hpp
        mime/textmimehandler.cpp
        mime/textmimehandler.hpp
        mime/svgmimehandler.cpp
        mime/svgmimehandler.hpp
        mime/imagemimehandler.cpp
        mime/imagemimehandler.hpp
        mime/rendermimehandler.cpp
        mime/rendermimehandler.hpp
        mime/mimehandler.cpp
        mime/mimehandler.hpp
        mime/mimemanager.cpp
        mime/mimemanager.hpp
        debug/debugdialog.hpp
        debug/debugdialog.cpp
        libglownotewidgets_private_export.h
        common/renderitems.cpp
        common/renderitems.hpp
        customelementswidget/customelementswidget.hpp
        customelementswidget/customelementswidget.cpp
        customelementswidget/customelementslistview.hpp
        customelementswidget/customelementslistview.cpp
        customelementswidget/customelementslistviewdelegate.hpp
        customelementswidget/customelementslistviewdelegate.cpp
        page/page.hpp
        page/page.cpp
        page/pagemanager.hpp
        page/pagemanager.cpp
        page/pagemodel.hpp
        page/pagemodel.cpp
        page/pageslistview.hpp
        page/pageslistview.cpp
        page/pageswidget.hpp
        page/pageswidget.cpp
)

if(USE_DBUS)
    target_sources(
        libglownotewidgets
        PRIVATE
            dbus/managepowermanagement.hpp
            dbus/managepowermanagement.cpp
    )
endif()

if(TARGET KF6::TextAddonsWidgets)
    target_link_libraries(libglownotewidgets PUBLIC KF6::TextAddonsWidgets)
endif()

# precompiled headers support
if(ENABLE_PCH)
    target_precompile_headers(
        libglownotewidgets
        PRIVATE
            <QObject>
            <QDebug>
    )
endif()

generate_export_header(libglownotewidgets BASE_NAME libglownotewidgets)

if(COMPILE_WITH_UNITY_CMAKE_SUPPORT)
    set_target_properties(
        libglownotewidgets
        PROPERTIES
            UNITY_BUILD
                ON
    )
endif()

target_link_libraries(
    libglownotewidgets
    PUBLIC
        libglownotegui
    PRIVATE
        Qt::Widgets
        Qt::Network
        KF6::WidgetsAddons
        KF6::ConfigWidgets
        KF6::XmlGui
        KF6::I18n
        KF6::SyntaxHighlighting
        glownoteconfig
)

if(USE_DBUS)
    target_link_libraries(libglownotewidgets PRIVATE Qt::DBus)
endif()

# kconfig_add_kcfg_files(libglownotewidgets settings/glownoteglobalconfig.kcfgc)

ecm_qt_declare_logging_category(libglownotewidgets HEADER glownote_debug.h IDENTIFIER GLOWNOTE_LOG
    CATEGORY_NAME org.kde.glownote DESCRIPTION "glownote" EXPORT GLOWNOTE
)

ecm_qt_declare_logging_category(libglownotewidgets HEADER glownote_command_debug.h IDENTIFIER GLOWNOTE_COMMAND_LOG
    CATEGORY_NAME org.kde.glownote_command DESCRIPTION "glownote (command)" EXPORT GLOWNOTE
)

ecm_qt_declare_logging_category(libglownotewidgets HEADER glownote_autosave_debug.h IDENTIFIER GLOWNOTE_AUTOSAVE_LOG
    CATEGORY_NAME org.kde.glownote_autosave DESCRIPTION "glownote (autosave job)" EXPORT GLOWNOTE
)

ecm_qt_declare_logging_category(libglownotewidgets HEADER glownote_powermanager_debug.h IDENTIFIER GLOWNOTE_POWERMANAGER_LOG
    CATEGORY_NAME org.kde.glownote_powermanager DESCRIPTION "glownote (powermanager)" EXPORT GLOWNOTE
)

ecm_qt_declare_logging_category(libglownotewidgets HEADER glownote_resize_debug.h IDENTIFIER GLOWNOTE_RESIZE_LOG
    CATEGORY_NAME org.kde.glownote_resize DESCRIPTION "glownote (resize)" EXPORT GLOWNOTE
)

ecm_qt_declare_logging_category(libglownotewidgets HEADER glownote_page_debug.h IDENTIFIER GLOWNOTE_PAGE_LOG
    CATEGORY_NAME org.kde.glownote_page DESCRIPTION "glownote (page)" EXPORT GLOWNOTE
)

# install(FILES settings/glownoteglobalconfig.kcfg DESTINATION ${KDE_INSTALL_KCFGDIR})

set_target_properties(
    libglownotewidgets
    PROPERTIES
        OUTPUT_NAME
            glownotewidgets
        VERSION
            ${GLOWNOTE_LIB_VERSION}
        SOVERSION
            ${GLOWNOTE_LIB_SOVERSION}
)

install(
    TARGETS
        libglownotewidgets
        ${KDE_INSTALL_TARGETS_DEFAULT_ARGS}
    LIBRARY
        NAMELINK_SKIP
)

if(BUILD_TESTING)
    add_subdirectory(autotests)
endif()
