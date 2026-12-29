// SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "iconmanager/iconmanager.hpp"
#include "topleftwidgets.hpp"
#include "context/uicontext.hpp"
#include "glownoteglobalconfig.h"
#include "frame.hpp"
#include "keybindings/actionmanager.hpp"
#include <KLocalizedString>
#include <QAction>
#include <QActionGroup>
#include <QMenu>
#include <QStyle>
#include <QToolButton>

using namespace Qt::StringLiterals;
TopLeftWidgets::TopLeftWidgets(ActionManager *actionManager, UIContext *uiContext, QWidget *parent)
    : QWidget{parent}
    , m_layout{new QHBoxLayout{this}}
    , m_uiContext{uiContext}
{
    m_layout->setContentsMargins(0, 0, 0, 0);

    // menu button
    auto menuFrame{new Frame{this}};
    auto menuFrameLayout = new QHBoxLayout{menuFrame};

    const int iconWidth{style()->pixelMetric(QStyle::PM_ToolBarIconSize)};
    const QSize iconSize{iconWidth, iconWidth};

    auto menuButton{new QToolButton{menuFrame}};
    menuButton->setIcon(IconManager::uiIcon(u"application-menu"_s));
    menuButton->setAutoRaise(true);
    menuButton->setIconSize(iconSize);
    menuButton->setToolTip(i18nc("@info:tooltip", "Open Menu"));
    menuButton->setPopupMode(QToolButton::InstantPopup);

    auto menu{new QMenu{this}};
    menuButton->setMenu(menu);

    // Add more actions as required (built once; the action pointers are stable)
    menu->addAction(actionManager->action(KStandardActions::New));
    menu->addAction(actionManager->action(KStandardAction::OpenRecent));
    menu->addAction(actionManager->action(KStandardActions::Open));
    menu->addAction(actionManager->action(KStandardActions::Save));
    menu->addAction(actionManager->action(KStandardActions::SaveAs));
    menu->addAction(actionManager->action(ActionManager::Action::ExportAsImage));
    menu->addSeparator();
    menu->addAction(actionManager->action(ActionManager::Action::Clear));
    menu->addSeparator();

    // two-mode theme entries: Light / Dark, wired to Appearance.ThemeMode.
    // Deliberately direct checkable items instead of a submenu: submenu
    // popups proved unreliable in this app's popup environment.
    auto themeGroup{new QActionGroup{this}};
    mLightAction = new QAction{i18n("Light Mode"), menu};
    mLightAction->setCheckable(true);
    mDarkAction = new QAction{i18n("Dark Mode"), menu};
    mDarkAction->setCheckable(true);
    themeGroup->addAction(mLightAction);
    themeGroup->addAction(mDarkAction);
    menu->addAction(mLightAction);
    menu->addAction(mDarkAction);

    const auto syncThemeChecks = [this]() {
        const bool isDark{GlowNoteGlobalConfig::self()->themeMode() == GlowNoteGlobalConfig::EnumThemeMode::Dark};
        mDarkAction->setChecked(isDark);
        mLightAction->setChecked(!isDark);
    };
    // kcfg setters are silent (they never emit configChanged), so persist
    // with save() and drive the whole theme refresh (app palette, canvas
    // background, icons, property swatches) via UIContext::slotThemeChanged()
    const auto applyThemeMode = [this, syncThemeChecks](int mode) {
        GlowNoteGlobalConfig::self()->setThemeMode(mode);
        GlowNoteGlobalConfig::self()->save();
        syncThemeChecks();
        m_uiContext->slotThemeChanged();
    };
    connect(mLightAction, &QAction::triggered, this, [applyThemeMode]() {
        applyThemeMode(GlowNoteGlobalConfig::EnumThemeMode::Light);
    });
    connect(mDarkAction, &QAction::triggered, this, [applyThemeMode]() {
        applyThemeMode(GlowNoteGlobalConfig::EnumThemeMode::Dark);
    });
    connect(GlowNoteGlobalConfig::self(), &GlowNoteGlobalConfig::configChanged, this, syncThemeChecks);
    syncThemeChecks();

    menu->addAction(actionManager->action(KStandardActions::KeyBindings));
    menu->addAction(actionManager->action(KStandardActions::Preferences));
    menu->addSeparator();
    menu->addAction(actionManager->action(KStandardActions::Quit));

    // separator
    auto vLine{new QFrame{menuFrame}};
    vLine->setFrameShape(QFrame::VLine);
    vLine->setFixedHeight(menuButton->height());

    // save controls
    auto saveButton{new QToolButton{menuFrame}};
    saveButton->setAutoRaise(true);
    saveButton->setIconSize(iconSize);
    saveButton->setDefaultAction(actionManager->action(KStandardActions::Save));

    auto loadButton{new QToolButton{menuFrame}};
    loadButton->setAutoRaise(true);
    loadButton->setIconSize(iconSize);
    loadButton->setDefaultAction(actionManager->action(KStandardActions::Open));

    menuFrameLayout->addWidget(menuButton);
    menuFrameLayout->addWidget(vLine);
    menuFrameLayout->addWidget(saveButton);
    menuFrameLayout->addWidget(loadButton);

    m_layout->addWidget(menuFrame);
}

#include "moc_topleftwidgets.cpp"
