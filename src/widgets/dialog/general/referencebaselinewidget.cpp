// SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "referencebaselinewidget.hpp"
#include "glownoteglobalconfig.h"

#include <KColorButton>
#include <KLocalizedString>
#include <QCheckBox>
#include <QFormLayout>
#include <QSpinBox>

ReferenceBaselineWidget::ReferenceBaselineWidget(QWidget *parent)
    : ConfigGroupInterface{parent, i18n("Reference baseline")}
    , m_lightThemeColor{new KColorButton{GlowNoteGlobalConfig::baselineColorLight(), this}}
    , m_darkThemeColor{new KColorButton{GlowNoteGlobalConfig::baselineColorDark(), this}}
    , m_edgeOffset{new QSpinBox{this}}
    , m_labelsAlwaysOpaque{new QCheckBox{this}}
{
    const auto widget{new QWidget{this}};
    const auto layout{new QFormLayout{widget}};
    layout->setContentsMargins(0, 0, 0, 0);

    m_edgeOffset->setRange(0, 50);
    m_edgeOffset->setValue(GlowNoteGlobalConfig::baselineEdgeOffset());
    m_labelsAlwaysOpaque->setChecked(GlowNoteGlobalConfig::baselineLabelsAlwaysOpaque());

    layout->addRow(i18n("Light baseline color"), m_lightThemeColor);
    layout->addRow(i18n("Dark baseline color"), m_darkThemeColor);
    layout->addRow(i18n("Edge margin (px)"), m_edgeOffset);
    layout->addRow(i18n("Always show coordinate numbers"), m_labelsAlwaysOpaque);

    m_layout->addWidget(widget);
}

void ReferenceBaselineWidget::save()
{
    GlowNoteGlobalConfig::setBaselineColorLight(m_lightThemeColor->color());
    GlowNoteGlobalConfig::setBaselineColorDark(m_darkThemeColor->color());
    GlowNoteGlobalConfig::setBaselineEdgeOffset(m_edgeOffset->value());
    GlowNoteGlobalConfig::setBaselineLabelsAlwaysOpaque(m_labelsAlwaysOpaque->isChecked());
    GlowNoteGlobalConfig::self()->save();
}

void ReferenceBaselineWidget::load()
{
    m_lightThemeColor->setColor(GlowNoteGlobalConfig::baselineColorLight());
    m_darkThemeColor->setColor(GlowNoteGlobalConfig::baselineColorDark());
    m_edgeOffset->setValue(GlowNoteGlobalConfig::baselineEdgeOffset());
    m_labelsAlwaysOpaque->setChecked(GlowNoteGlobalConfig::baselineLabelsAlwaysOpaque());
}

#include "moc_referencebaselinewidget.cpp"