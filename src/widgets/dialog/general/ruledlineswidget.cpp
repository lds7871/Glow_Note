// SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ruledlineswidget.hpp"
#include "glownoteglobalconfig.h"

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
    , m_color{new KColorButton{GlowNoteGlobalConfig::ruledLineColor(), this}}
    , m_opacity{new QSpinBox{this}}
{
    const auto widget{new QWidget{this}};
    const auto layout{new QFormLayout{widget}};
    layout->setContentsMargins(0, 0, 0, 0);

    m_enabled->setChecked(GlowNoteGlobalConfig::ruledLinesEnabled());

    m_spacing->setRange(0, 100);
    m_spacing->setValue(GlowNoteGlobalConfig::ruledLineSpacing());

    m_thickness->setRange(0, 10);
    m_thickness->setValue(GlowNoteGlobalConfig::ruledLineWidth());

    m_opacity->setRange(0, 100);
    m_opacity->setValue(GlowNoteGlobalConfig::ruledLineOpacity());

    layout->addRow(i18n("Enable ruled lines"), m_enabled);
    layout->addRow(i18n("Line spacing (px)"), m_spacing);
    layout->addRow(i18n("Line thickness (px)"), m_thickness);
    layout->addRow(i18n("Line color"), m_color);
    layout->addRow(i18n("Line opacity (%)"), m_opacity);

    m_layout->addWidget(widget);
}

void RuledLinesWidget::save()
{
    GlowNoteGlobalConfig::setRuledLinesEnabled(m_enabled->isChecked());
    GlowNoteGlobalConfig::setRuledLineSpacing(m_spacing->value());
    GlowNoteGlobalConfig::setRuledLineWidth(m_thickness->value());
    GlowNoteGlobalConfig::setRuledLineColor(m_color->color());
    GlowNoteGlobalConfig::setRuledLineOpacity(m_opacity->value());
    GlowNoteGlobalConfig::self()->save();
}

void RuledLinesWidget::load()
{
    m_enabled->setChecked(GlowNoteGlobalConfig::ruledLinesEnabled());
    m_spacing->setValue(GlowNoteGlobalConfig::ruledLineSpacing());
    m_thickness->setValue(GlowNoteGlobalConfig::ruledLineWidth());
    m_color->setColor(GlowNoteGlobalConfig::ruledLineColor());
    m_opacity->setValue(GlowNoteGlobalConfig::ruledLineOpacity());
}

#include "moc_ruledlineswidget.cpp"