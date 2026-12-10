// SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "dialog/configgroupinterface.hpp"
#include "libglownotewidgets_private_export.h"
class KColorButton;
class QCheckBox;
class QSpinBox;

class LIBGLOWNOTEWIDGETS_TESTS_EXPORT RuledLinesWidget : public ConfigGroupInterface
{
    Q_OBJECT
public:
    explicit RuledLinesWidget(QWidget *parent = nullptr);

    void save() override;
    void load() override;

private:
    QCheckBox *const m_enabled;
    QSpinBox *const m_spacing;
    QSpinBox *const m_thickness;
    KColorButton *const m_color;
    QSpinBox *const m_opacity;
};