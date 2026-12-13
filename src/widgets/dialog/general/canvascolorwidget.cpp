// SPDX-FileCopyrightText: 2026 Abdelhadi Wael <waelhadi380@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "canvascolorwidget.hpp"
#include "glownoteglobalconfig.h"

#include <KColorButton>
#include <KLocalizedString>
#include <QFormLayout>
#include <QSpinBox>

CanvasColorWidget::CanvasColorWidget(QWidget *parent)
    : ConfigGroupInterface{parent, i18n("Canvas")}
    , m_lightThemeColor{new KColorButton{GlowNoteGlobalConfig::backgroundColorLight(), this}}
    , m_darkThemeColor{new KColorButton{GlowNoteGlobalConfig::backgroundColorDark(), this}}
    , m_hudOpacity{new QSpinBox{this}}
{
    const auto widget{new QWidget{this}};
    const auto layout{new QFormLayout{widget}};
    layout->setContentsMargins(0, 0, 0, 0);

    m_hudOpacity->setRange(0, 100);
    m_hudOpacity->setValue(GlowNoteGlobalConfig::hudBackgroundOpacity());

    layout->addRow(i18n("Light background color"), m_lightThemeColor);
    layout->addRow(i18n("Dark background color"), m_darkThemeColor);
    layout->addRow(i18n("HUD background opacity"), m_hudOpacity);

    m_layout->addWidget(widget);
}

void CanvasColorWidget::save()
{
    GlowNoteGlobalConfig::setBackgroundColorLight(m_lightThemeColor->color());
    GlowNoteGlobalConfig::setBackgroundColorDark(m_darkThemeColor->color());
    GlowNoteGlobalConfig::setHudBackgroundOpacity(m_hudOpacity->value());
    GlowNoteGlobalConfig::self()->save();
}

void CanvasColorWidget::load()
{
    m_lightThemeColor->setColor(GlowNoteGlobalConfig::backgroundColorLight());
    m_darkThemeColor->setColor(GlowNoteGlobalConfig::backgroundColorDark());
    m_hudOpacity->setValue(GlowNoteGlobalConfig::hudBackgroundOpacity());
}

#include "moc_canvascolorwidget.cpp"
