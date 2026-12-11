// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "propertybar.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPolygonF>
#include <QScrollArea>
#include <QStyle>
#include <QToolButton>
#include <QVariantAnimation>

#include <KLocalizedString>

#include "context/applicationcontext.hpp"
#include "context/selectioncontext.hpp"
#include "context/uicontext.hpp"
#include "frame.hpp"
#include "item/item.hpp"
#include "properties/widgets/propertymanager.hpp"
#include "properties/widgets/propertywidget.hpp"
#include "toolbar.hpp"
#include "tools/tool.hpp"

namespace
{
constexpr int buttonSpacing{6}; // gap between the panel and the toggle button
constexpr int buttonExtent{28};
constexpr int collapseDuration{200};
constexpr qreal arrowPenWidth{2.4};
constexpr qreal arrowHalfWidth{3.5};
constexpr qreal arrowHalfHeight{6.5};
}

// Small toggle button which paints a thick chevron instead of a text glyph
class PropertyBarToggleButton : public QToolButton
{
public:
    explicit PropertyBarToggleButton(QWidget *parent = nullptr)
        : QToolButton{parent}
    {
    }

    void setPointsRight(bool pointsRight)
    {
        if (m_pointsRight == pointsRight) {
            return;
        }
        m_pointsRight = pointsRight;
        update();
    }

protected:
    void paintEvent(QPaintEvent *event) override
    {
        QToolButton::paintEvent(event);

        QPainter painter{this};
        painter.setRenderHint(QPainter::Antialiasing);

        QPen pen{palette().color(QPalette::ButtonText)};
        pen.setWidthF(arrowPenWidth);
        pen.setCapStyle(Qt::RoundCap);
        pen.setJoinStyle(Qt::RoundJoin);
        painter.setPen(pen);

        // Use the floating point rect so the chevron is centred on the exact middle
        const QPointF center{QRectF{rect()}.center()};
        const qreal direction{m_pointsRight ? 1.0 : -1.0};

        QPolygonF arrow;
        arrow << QPointF{center.x() - direction * arrowHalfWidth, center.y() - arrowHalfHeight}
              << QPointF{center.x() + direction * arrowHalfWidth, center.y()}
              << QPointF{center.x() - direction * arrowHalfWidth, center.y() + arrowHalfHeight};
        painter.drawPolyline(arrow);
    }

private:
    bool m_pointsRight{false};
};

PropertyBar::PropertyBar(ApplicationContext *context, QWidget *parent)
    : QWidget{parent}
    , m_panel{new Frame{this}}
    , m_contentWidget{new QWidget(m_panel)}
    , m_layout{new QVBoxLayout(m_contentWidget)}
    , m_context{context}
{
    const int margins{style()->pixelMetric(QStyle::PM_ToolBarItemMargin) * 2};
    m_layout->setContentsMargins(margins, margins, margins, margins);

    m_layout->setAlignment(Qt::AlignTop);

    m_scrollArea = new QScrollArea(m_panel);
    m_scrollArea->setWidget(m_contentWidget);

    m_scrollArea->setWidgetResizable(true);

    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    m_scrollArea->setFrameShape(QFrame::NoFrame);

    auto panelLayout{new QVBoxLayout(m_panel)};
    panelLayout->setContentsMargins(0, 0, 0, 0);
    panelLayout->addWidget(m_scrollArea);

    // Small toggle below the panel, aligned with its left edge
    m_collapseButton = new PropertyBarToggleButton(this);
    m_collapseButton->setFocusPolicy(Qt::NoFocus);
    m_collapseButton->setCursor(Qt::PointingHandCursor);
    m_collapseButton->setFixedSize(buttonExtent, buttonExtent);
    connect(m_collapseButton, &QToolButton::clicked, this, &PropertyBar::toggleCollapsed);

    auto buttonLayout{new QHBoxLayout};
    buttonLayout->setContentsMargins(0, 0, 0, 0);
    buttonLayout->setSpacing(0);
    buttonLayout->addWidget(m_collapseButton);
    buttonLayout->addStretch(1);

    auto mainLayout{new QVBoxLayout(this)};
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(buttonSpacing);
    mainLayout->addWidget(m_panel);
    mainLayout->addLayout(buttonLayout);

    m_animation = new QVariantAnimation(this);
    m_animation->setDuration(collapseDuration);
    m_animation->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_animation, &QVariantAnimation::valueChanged, this, [this](const QVariant &value) {
        m_collapseProgress = value.toReal();
        applyCollapseProgress();
    });
    connect(m_animation, &QVariantAnimation::finished, this, [this]() {
        m_animationPanelHeight = 0;
        applyCollapseProgress();
    });

    const QString toolTip{i18nc("@info:tooltip", "Hide properties panel")};
    m_collapseButton->setToolTip(toolTip);
    m_collapseButton->setAccessibleName(toolTip);

    applyCollapseProgress();
}

QSize PropertyBar::sizeHint() const
{
    const QSize buttonSize{m_collapseButton->size()};

    // Fully collapsed: only the toggle button is left
    if (m_collapseProgress >= 1.0) {
        return buttonSize;
    }

    const qreal remaining{1.0 - m_collapseProgress};
    const int panelHeight{qRound(expandedPanelHeight() * remaining)};
    const int spacing{qRound(buttonSpacing * remaining)};

    QSize size = m_contentWidget->sizeHint();
    size.setWidth(size.width() + style()->pixelMetric(QStyle::PM_ScrollBarExtent));
    size.setHeight(panelHeight + spacing + buttonSize.height());
    return size;
}

void PropertyBar::setPropertyManager(PropertyManager *manager)
{
    m_propertyManager = manager;
}

void PropertyBar::updateToolProperties()
{
    updateProperties(m_context->uiContext()->toolBar()->curTool());
}

void PropertyBar::updateProperties(Tool &tool)
{
    if (m_updateInProgress) {
        return;
    }

    m_updateInProgress = true;

    hide();

    // remove existing widgets
    const QLayoutItem *curItem = nullptr;
    while ((curItem = m_layout->takeAt(0)) != nullptr) {
        QWidget *widget = curItem->widget();
        if (widget) {
            widget->hide();
            widget->setParent(nullptr);

            // this is the property label
            if (qobject_cast<QLabel *>(widget) != nullptr) {
                widget->deleteLater();
            }
        }
        delete curItem;
    }

    QList<Property::Type> properties{tool.properties()};

    std::sort(properties.begin(), properties.end(), [](const auto first, const auto second) -> bool {
        return Property::propertyPriority(first) < Property::propertyPriority(second);
    });

    for (const Property::Type property : properties) {
        try {
            PropertyWidget *const widget{m_propertyManager->widget(property)};

            auto widgetLabel{new QLabel{widget->name(), m_contentWidget}};

            m_layout->addWidget(widgetLabel);
            m_layout->addWidget(widget->widget());

            widget->widget()->show();
            assignPropertyValue(property, widget);
        } catch (const std::logic_error &) { // NOLINT(bugprone-empty-catch)
            // ignore since the item does not support this property
        }
    }

    if (properties.empty()) {
        hide();
    } else {
        show();
    }

    applyCollapseProgress();

    update();

    m_updateInProgress = false;
}

void PropertyBar::toggleCollapsed()
{
    setCollapsed(!m_collapsed);
}

void PropertyBar::setCollapsed(bool collapsed, bool animated)
{
    if (m_collapsed == collapsed) {
        return;
    }

    m_collapsed = collapsed;
    m_collapseButton->setPointsRight(collapsed);

    const QString toolTip{collapsed ? i18nc("@info:tooltip", "Show properties panel") : i18nc("@info:tooltip", "Hide properties panel")};
    m_collapseButton->setToolTip(toolTip);
    m_collapseButton->setAccessibleName(toolTip);

    m_animation->stop();

    // The panel height which the running animation starts from
    m_animationPanelHeight = m_panel->height() > 0 ? m_panel->height() : m_contentWidget->sizeHint().height();

    const qreal target{collapsed ? 1.0 : 0.0};

    if (!animated) {
        m_collapseProgress = target;
        m_animationPanelHeight = 0;
        applyCollapseProgress();
        return;
    }

    m_animation->setStartValue(m_collapseProgress);
    m_animation->setEndValue(target);
    m_animation->start();
}

void PropertyBar::applyCollapseProgress()
{
    const int panelHeight{qRound(expandedPanelHeight() * (1.0 - m_collapseProgress))};

    if (m_collapseProgress <= 0.0) {
        m_panel->setMaximumHeight(QWIDGETSIZE_MAX);
    } else {
        m_panel->setMaximumHeight(panelHeight);
    }

    m_panel->setVisible(m_collapseProgress < 1.0);

    // No scrollbar while the panel height is animated, it would flicker
    const auto scrollBarPolicy{m_collapseProgress > 0.0 ? Qt::ScrollBarAlwaysOff : Qt::ScrollBarAsNeeded};
    if (m_scrollArea->verticalScrollBarPolicy() != scrollBarPolicy) {
        m_scrollArea->setVerticalScrollBarPolicy(scrollBarPolicy);
    }

    updateGeometry();
    m_panel->update();
}

int PropertyBar::expandedPanelHeight() const
{
    if (m_animationPanelHeight > 0) {
        return m_animationPanelHeight;
    }

    return m_contentWidget->sizeHint().height();
}

void PropertyBar::assignPropertyValue(Property::Type property, PropertyWidget *widget)
{
    const auto &selectedItems{m_context->selectionContext()->selectedItems()};
    QVariant propertyValue;
    for (const auto &item : selectedItems) {
        if (item->hasProperty(property)) {
            if (propertyValue.isValid() && (propertyValue != item->property(property).variant())) {
                return;
            }
            propertyValue = item->property(property).variant();
        }
    }

    if (propertyValue.isValid()) {
        widget->setValue(propertyValue);
    }
}

#include "moc_propertybar.cpp"
