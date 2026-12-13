// SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "dialog/configgroupinterface.hpp"
#include "libglownotewidgets_private_export.h"
class KColorButton;
class QCheckBox;
class QSpinBox;

class LIBGLOWNOTEWIDGETS_TESTS_EXPORT ReferenceBaselineWidget : public ConfigGroupInterface
{
    Q_OBJECT
public:
    explicit ReferenceBaselineWidget(QWidget *parent = nullptr);

    void save() override;
    void load() override;

private:
    KColorButton *const m_lightThemeColor;
    KColorButton *const m_darkThemeColor;
    QSpinBox *const m_edgeOffset;
    QCheckBox *const m_labelsAlwaysOpaque;
};