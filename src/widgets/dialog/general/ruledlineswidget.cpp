// SPDX-FileCopyrightText: 2026 The Drawy Project contributors
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ruledlineswidget.hpp"
#include "drawyglobalconfig.h"

#include <KColorButton>
#include <KLocalizedString>
#include <QCheckBox>
#include <QFormLayout>
#include <QSpinBox>

RuledLinesWidget::RuledLinesWidget(QWidget *parent)
    : ConfigGroupInterface{parent, i18n("Ruled lines")}
    , m_enabled{new QCheckBox{this}}
    , m_spacing{new QSpinBox{this}}
    , m_thickness{new QSpinBox{this}}
    , m_color{new KColorButton{DrawyGlobalConfig::ruledLineColor(), this}}
    , m_opacity{new QSpinBox{this}}
{
    const auto widget{new QWidget{this}};
    const auto layout{new QFormLayout{widget}};
    layout->setContentsMargins(0, 0, 0, 0);

    m_enabled->setChecked(DrawyGlobalConfig::ruledLinesEnabled());

    m_spacing->setRange(0, 100);
    m_spacing->setValue(DrawyGlobalConfig::ruledLineSpacing());

    m_thickness->setRange(0, 10);
    m_thickness->setValue(DrawyGlobalConfig::ruledLineWidth());

    m_opacity->setRange(0, 100);
    m_opacity->setValue(DrawyGlobalConfig::ruledLineOpacity());

    layout->addRow(i18n("Enable ruled lines"), m_enabled);
    layout->addRow(i18n("Line spacing (px)"), m_spacing);
    layout->addRow(i18n("Line thickness (px)"), m_thickness);
    layout->addRow(i18n("Line color"), m_color);
    layout->addRow(i18n("Line opacity (%)"), m_opacity);

    m_layout->addWidget(widget);
}

void RuledLinesWidget::save()
{
    DrawyGlobalConfig::setRuledLinesEnabled(m_enabled->isChecked());
    DrawyGlobalConfig::setRuledLineSpacing(m_spacing->value());
    DrawyGlobalConfig::setRuledLineWidth(m_thickness->value());
    DrawyGlobalConfig::setRuledLineColor(m_color->color());
    DrawyGlobalConfig::setRuledLineOpacity(m_opacity->value());
    DrawyGlobalConfig::self()->save();
}

void RuledLinesWidget::load()
{
    m_enabled->setChecked(DrawyGlobalConfig::ruledLinesEnabled());
    m_spacing->setValue(DrawyGlobalConfig::ruledLineSpacing());
    m_thickness->setValue(DrawyGlobalConfig::ruledLineWidth());
    m_color->setColor(DrawyGlobalConfig::ruledLineColor());
    m_opacity->setValue(DrawyGlobalConfig::ruledLineOpacity());
}

#include "moc_ruledlineswidget.cpp"