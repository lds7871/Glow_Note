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

        const QPointF center{rect().center()};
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

    applyCollapsedState();
}

QSize PropertyBar::sizeHint() const
{
    // Collapsed: only the toggle button is left
    if (m_collapsed) {
        return m_collapseButton->size();
    }

    QSize size = m_contentWidget->sizeHint();
    size.setWidth(size.width() + style()->pixelMetric(QStyle::PM_ScrollBarExtent));
    size.rheight() += buttonSpacing + m_collapseButton->height();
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

    update();

    m_updateInProgress = false;
}

void PropertyBar::toggleCollapsed()
{
    m_collapsed = !m_collapsed;
    applyCollapsedState();
}

void PropertyBar::applyCollapsedState()
{
    m_panel->setVisible(!m_collapsed);

    m_collapseButton->setPointsRight(m_collapsed);

    const QString toolTip{m_collapsed ? i18nc("@info:tooltip", "Show properties panel") : i18nc("@info:tooltip", "Hide properties panel")};
    m_collapseButton->setToolTip(toolTip);
    m_collapseButton->setAccessibleName(toolTip);

    updateGeometry();
    update();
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
