// SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "propertywidget.hpp"

class QButtonGroup;
class QToolButton;

// Property row for the text tool: highlights the background of the selected
// text range inside a text item (Property::Type::TextHighlight).
// Fixed two-state highlighter: transparent (no highlight) and bright yellow.
// No shared palette and no custom color dialog on purpose.
class TextHighlightWidget : public PropertyWidget
{
    Q_OBJECT
public:
    explicit TextHighlightWidget(QWidget *parent = nullptr);

    [[nodiscard]] QString name() const override;
    [[nodiscard]] Property value() const override;
    void setValue(const QVariant &val) override;

private:
    QButtonGroup *m_group{nullptr};
    QToolButton *m_noneButton{nullptr};
    QToolButton *m_yellowButton{nullptr};
};