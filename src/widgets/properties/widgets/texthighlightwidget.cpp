// SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "texthighlightwidget.hpp"

#include "properties/property.hpp"
#include <KLocalizedString>
#include <QButtonGroup>
#include <QHBoxLayout>
#include <QIcon>
#include <QPainter>
#include <QPixmap>
#include <QToolButton>
using namespace Qt::Literals::StringLiterals;

namespace
{
// red diagonal slash: makes the "no highlight" state self-explanatory on the
// translucent HUD panel, where a transparent swatch is otherwise invisible
QIcon noHighlightIcon()
{
    QPixmap pixmap{16, 16};
    pixmap.fill(Qt::transparent);
    QPainter painter{&pixmap};
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen{QColor{190, 60, 60}, 2});
    painter.drawLine(3, 13, 13, 3);
    return QIcon{pixmap};
}
} // namespace

TextHighlightWidget::TextHighlightWidget(QWidget *parent)
    : PropertyWidget{parent}
{
    m_widget = new QWidget{parent};
    auto layout{new QHBoxLayout{m_widget}};
    layout->setContentsMargins({});
    // keep the two swatches packed to the left like the other color rows
    layout->setAlignment(Qt::AlignLeft);

    // same footprint as the stroke-color swatches above (28x28)
    constexpr int swatchExtent{28};

    m_noneButton = new QToolButton{m_widget};
    m_noneButton->setCheckable(true);
    m_noneButton->setFixedSize(swatchExtent, swatchExtent);
    m_noneButton->setToolTip(i18n("No Highlight"));
    m_noneButton->setIcon(noHighlightIcon());
    m_noneButton->setStyleSheet(u"background-color: transparent; border: 1px solid rgba(0, 0, 0, 80);"_s);

    m_yellowButton = new QToolButton{m_widget};
    m_yellowButton->setCheckable(true);
    m_yellowButton->setFixedSize(swatchExtent, swatchExtent);
    m_yellowButton->setStyleSheet(u"background-color: #ffff00; border: 1px solid rgba(0, 0, 0, 80);"_s);

    m_group = new QButtonGroup{m_widget};
    m_group->addButton(m_noneButton);
    m_group->addButton(m_yellowButton);

    // every click applies the highlight to the current selection, even when
    // the stored color did not change (the selection itself may be new)
    connect(m_group, &QButtonGroup::idClicked, this, [this]() { Q_EMIT changed(value()); });

    layout->addWidget(m_noneButton);
    layout->addWidget(m_yellowButton);
    m_widget->hide();
    m_noneButton->setChecked(true);
}

QString TextHighlightWidget::name() const
{
    return i18n("Text Highlight");
}

Property TextHighlightWidget::value() const
{
    const QColor color{m_yellowButton->isChecked() ? QColor{Qt::yellow} : QColor{0, 0, 0, 0}};
    return Property{color, Property::Type::TextHighlight};
}

void TextHighlightWidget::setValue(const QVariant &val)
{
    const QColor color{val.value<QColor>()};
    m_yellowButton->setChecked(color == QColor{Qt::yellow});
    m_noneButton->setChecked(!m_yellowButton->isChecked());
}

#include "moc_texthighlightwidget.cpp"