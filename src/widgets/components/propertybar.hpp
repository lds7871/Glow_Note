// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "properties/property.hpp"
#include <QVBoxLayout>
#include <QWidget>

class QScrollArea;
class QToolButton;
class QVariantAnimation;
class PropertyBarToggleButton;
class Tool;
class PropertyManager;
class PropertyWidget;
class ApplicationContext;

class PropertyBar : public QWidget
{
    Q_OBJECT
public:
    explicit PropertyBar(ApplicationContext *context, QWidget *parent = nullptr);

    void setPropertyManager(PropertyManager *manager);
    void updateToolProperties();
    void updateProperties(Tool &);

    [[nodiscard]] QSize sizeHint() const override;

private Q_SLOTS:
    void toggleCollapsed();

private:
    void assignPropertyValue(Property::Type property, PropertyWidget *widget);
    void setCollapsed(bool collapsed, bool animated = true);
    void applyCollapseProgress();
    [[nodiscard]] int expandedPanelHeight() const;

    QWidget *m_panel = nullptr; // panel frame which holds the property widgets
    QWidget *m_contentWidget = nullptr; // Added container widget
    QVBoxLayout *const m_layout;
    QScrollArea *m_scrollArea = nullptr;
    PropertyBarToggleButton *m_collapseButton = nullptr;
    QVariantAnimation *m_animation = nullptr;
    PropertyManager *m_propertyManager = nullptr;
    ApplicationContext *const m_context;

    bool m_updateInProgress{false};
    bool m_collapsed{false};
    qreal m_collapseProgress{0.0}; // 0 = expanded, 1 = collapsed
    int m_animationPanelHeight{0}; // panel height when the running animation started
};
