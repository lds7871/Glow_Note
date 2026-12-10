/*
 * SPDX-FileCopyrightText: 2026 Abdelhadi Wael <waelhadi380@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "selectionsettingswidget.hpp"
#include "glownoteglobalconfig.h"
#include <KLocalizedString>
#include <QButtonGroup>
#include <QRadioButton>

SelectionSettingsWidget::SelectionSettingsWidget(QWidget *parent)
    : ConfigGroupInterface{parent, i18n("Selection Settings")}
    , m_fullyContained{new QRadioButton(i18nc("@option:radio", "Select items fully contained"), this)}
    , m_mostlyContained{new QRadioButton(i18nc("@option:radio", "Select items mostly contained"), this)}
    , m_overlap{new QRadioButton(i18nc("@option:radio", "Select items on overlap"), this)}
{
    m_fullyContained->setToolTip(i18nc("@info:tooltip", "Only items completely inside the selection box will be selected"));
    m_mostlyContained->setToolTip(i18nc("@info:tooltip", "Items mostly in the selection box will be selected"));
    m_overlap->setToolTip(i18nc("@info:tooltip", "Any item touching the selection box will be selected"));

    m_layout->addWidget(m_fullyContained);
    m_layout->addWidget(m_mostlyContained);
    m_layout->addWidget(m_overlap);

    const auto buttonGroup = new QButtonGroup(this);
    buttonGroup->addButton(m_fullyContained);
    buttonGroup->addButton(m_mostlyContained);
    buttonGroup->addButton(m_overlap);
}

void SelectionSettingsWidget::save()
{
    if (m_overlap->isChecked()) {
        GlowNoteGlobalConfig::self()->setSelectionMode(GlowNoteGlobalConfig::EnumSelectionMode::Overlap);
    } else if (m_mostlyContained->isChecked()) {
        GlowNoteGlobalConfig::self()->setSelectionMode(GlowNoteGlobalConfig::EnumSelectionMode::MostlyContained);
    } else {
        GlowNoteGlobalConfig::self()->setSelectionMode(GlowNoteGlobalConfig::EnumSelectionMode::FullyContained);
    }
    GlowNoteGlobalConfig::self()->save();
}

void SelectionSettingsWidget::load()
{
    if (GlowNoteGlobalConfig::self()->selectionMode() == GlowNoteGlobalConfig::EnumSelectionMode::Overlap) {
        m_overlap->setChecked(true);
    } else if (GlowNoteGlobalConfig::self()->selectionMode() == GlowNoteGlobalConfig::EnumSelectionMode::MostlyContained) {
        m_mostlyContained->setChecked(true);
    } else {
        m_fullyContained->setChecked(true);
    }
}

#include "moc_selectionsettingswidget.cpp"
