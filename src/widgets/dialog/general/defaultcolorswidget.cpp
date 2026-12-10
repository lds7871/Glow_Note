// SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "defaultcolorswidget.hpp"
#include "glownoteglobalconfig.h"
#include <KColorButton>
#include <KLocalizedString>
#include <QFormLayout>

DefaultColorsWidget::DefaultColorsWidget(QWidget *parent)
    : ConfigGroupInterface{parent, i18n("Color Palette")}
    , m_lightForegroundColor{new KColorButton{GlowNoteGlobalConfig::foregroundColorLight(), this}}
    , m_darkForegroundColor{new KColorButton{GlowNoteGlobalConfig::foregroundColorDark(), this}}
    , m_lightFirstColor{new KColorButton{GlowNoteGlobalConfig::firstColorLight(), this}}
    , m_lightSecondColor{new KColorButton{GlowNoteGlobalConfig::secondColorLight(), this}}
    , m_lightThirdColor{new KColorButton{GlowNoteGlobalConfig::thirdColorLight(), this}}
    , m_lightFourthColor{new KColorButton{GlowNoteGlobalConfig::fourthColorLight(), this}}
    , m_darkFirstColor{new KColorButton{GlowNoteGlobalConfig::firstColorDark(), this}}
    , m_darkSecondColor{new KColorButton{GlowNoteGlobalConfig::secondColorDark(), this}}
    , m_darkThirdColor{new KColorButton{GlowNoteGlobalConfig::thirdColorDark(), this}}
    , m_darkFourthColor{new KColorButton{GlowNoteGlobalConfig::fourthColorDark(), this}}
{
    const auto widget = new QWidget{this};
    const auto layout = new QFormLayout{widget};
    layout->setContentsMargins(0, 0, 0, 0);

    auto makeRow = [](std::initializer_list<QWidget *> widgets) -> QWidget * {
        auto container = new QWidget;
        auto h = new QHBoxLayout{container};
        h->setContentsMargins(0, 0, 0, 0);

        for (auto w : widgets) {
            h->addWidget(w);
        }

        h->addStretch();
        return container;
    };

    // Light row
    layout->addRow(i18n("Light Mode"), makeRow({m_lightForegroundColor, m_lightFirstColor, m_lightSecondColor, m_lightThirdColor, m_lightFourthColor}));

    // Dark row
    layout->addRow(i18n("Dark Mode"), makeRow({m_darkForegroundColor, m_darkFirstColor, m_darkSecondColor, m_darkThirdColor, m_darkFourthColor}));

    m_layout->addWidget(widget);
}

void DefaultColorsWidget::save()
{
    GlowNoteGlobalConfig::setForegroundColorLight(m_lightForegroundColor->color());
    GlowNoteGlobalConfig::setForegroundColorDark(m_darkForegroundColor->color());

    GlowNoteGlobalConfig::setFirstColorLight(m_lightFirstColor->color());
    GlowNoteGlobalConfig::setSecondColorLight(m_lightSecondColor->color());
    GlowNoteGlobalConfig::setThirdColorLight(m_lightThirdColor->color());
    GlowNoteGlobalConfig::setFourthColorLight(m_lightFourthColor->color());

    GlowNoteGlobalConfig::setFirstColorDark(m_darkFirstColor->color());
    GlowNoteGlobalConfig::setSecondColorDark(m_darkSecondColor->color());
    GlowNoteGlobalConfig::setThirdColorDark(m_darkThirdColor->color());
    GlowNoteGlobalConfig::setFourthColorDark(m_darkFourthColor->color());

    GlowNoteGlobalConfig::self()->save();
}

void DefaultColorsWidget::load()
{
    m_lightForegroundColor->setColor(GlowNoteGlobalConfig::foregroundColorLight());
    m_darkForegroundColor->setColor(GlowNoteGlobalConfig::foregroundColorDark());

    m_lightFirstColor->setColor(GlowNoteGlobalConfig::firstColorLight());
    m_lightSecondColor->setColor(GlowNoteGlobalConfig::secondColorLight());
    m_lightThirdColor->setColor(GlowNoteGlobalConfig::thirdColorLight());
    m_lightFourthColor->setColor(GlowNoteGlobalConfig::fourthColorLight());

    m_darkFirstColor->setColor(GlowNoteGlobalConfig::firstColorDark());
    m_darkSecondColor->setColor(GlowNoteGlobalConfig::secondColorDark());
    m_darkThirdColor->setColor(GlowNoteGlobalConfig::thirdColorDark());
    m_darkFourthColor->setColor(GlowNoteGlobalConfig::fourthColorDark());
}

#include "moc_defaultcolorswidget.cpp"
