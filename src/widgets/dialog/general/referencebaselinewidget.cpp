// SPDX-FileCopyrightText: 2026 The Drawy Project contributors
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "referencebaselinewidget.hpp"
#include "drawyglobalconfig.h"

#include <KColorButton>
#include <KLocalizedString>
#include <QFormLayout>
#include <QSpinBox>

ReferenceBaselineWidget::ReferenceBaselineWidget(QWidget *parent)
    : ConfigGroupInterface{parent, i18n("Reference baseline")}
    , m_lightThemeColor{new KColorButton{DrawyGlobalConfig::baselineColorLight(), this}}
    , m_darkThemeColor{new KColorButton{DrawyGlobalConfig::baselineColorDark(), this}}
    , m_edgeOffset{new QSpinBox{this}}
{
    const auto widget{new QWidget{this}};
    const auto layout{new QFormLayout{widget}};
    layout->setContentsMargins(0, 0, 0, 0);

    m_edgeOffset->setRange(0, 50);
    m_edgeOffset->setValue(DrawyGlobalConfig::baselineEdgeOffset());

    layout->addRow(i18n("Light baseline color"), m_lightThemeColor);
    layout->addRow(i18n("Dark baseline color"), m_darkThemeColor);
    layout->addRow(i18n("Edge margin (px)"), m_edgeOffset);

    m_layout->addWidget(widget);
}

void ReferenceBaselineWidget::save()
{
    DrawyGlobalConfig::setBaselineColorLight(m_lightThemeColor->color());
    DrawyGlobalConfig::setBaselineColorDark(m_darkThemeColor->color());
    DrawyGlobalConfig::setBaselineEdgeOffset(m_edgeOffset->value());
    DrawyGlobalConfig::self()->save();
}

void ReferenceBaselineWidget::load()
{
    m_lightThemeColor->setColor(DrawyGlobalConfig::baselineColorLight());
    m_darkThemeColor->setColor(DrawyGlobalConfig::baselineColorDark());
    m_edgeOffset->setValue(DrawyGlobalConfig::baselineEdgeOffset());
}

#include "moc_referencebaselinewidget.cpp"