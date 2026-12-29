// SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "iconmanager.hpp"
#include <QAbstractButton>
#include <QGuiApplication>
#include <QIcon>
#include <QIconEngine>
#include <QPainter>
#include <QPalette>
#include <QPixmap>

using namespace Qt::StringLiterals;

namespace
{
// Re-colors a monochrome system theme icon to the current application
// palette. The base icon is rendered into a temporary pixmap, then painted
// over with CompositionMode_SourceIn so the glyph keeps its alpha shape but
// takes the palette color (light glyphs on the dark theme, dark glyphs on
// the light theme). Disabled entries get a translucent glyph instead.
class PaletteAdaptedIconEngine : public QIconEngine
{
public:
    explicit PaletteAdaptedIconEngine(const QString &themeName)
        : m_themeName{themeName}
    {
    }

    PaletteAdaptedIconEngine *clone() const override
    {
        return new PaletteAdaptedIconEngine{m_themeName};
    }

    void paint(QPainter *painter, const QRect &rect, QIcon::Mode mode, QIcon::State state) override
    {
        const QIcon base{QIcon::fromTheme(m_themeName)};
        if (base.isNull()) {
            return;
        }

        const qreal scale{painter->device() ? painter->device()->devicePixelRatioF() : 1.0};
        QPixmap pixmap{rect.size()};
        pixmap.setDevicePixelRatio(scale);
        pixmap.fill(Qt::transparent);
        {
            QPainter p{&pixmap};
            base.paint(&p, rect, Qt::AlignCenter, QIcon::Normal, QIcon::Off);
        }

        const QColor color{glyphColor(mode)};
        if (color.isValid()) {
            QPainter p{&pixmap};
            p.setCompositionMode(QPainter::CompositionMode_SourceIn);
            p.fillRect(pixmap.rect(), color);
        }

        painter->drawPixmap(rect, pixmap);
    }

    QPixmap pixmap(const QSize &size, QIcon::Mode mode, QIcon::State state) override
    {
        QPixmap pixmap{size};
        pixmap.setDevicePixelRatio(qGuiApp->devicePixelRatio());
        pixmap.fill(Qt::transparent);
        QPainter p{&pixmap};
        paint(&p, QRect{QPoint{0, 0}, size}, mode, state);
        return pixmap;
    }

    bool isNull() override
    {
        return QIcon::fromTheme(m_themeName).isNull();
    }

private:
    static QColor glyphColor(const QIcon::Mode mode)
    {
        QColor color{qGuiApp->palette().color(QPalette::Active, QPalette::WindowText)};
        if (mode == QIcon::Disabled) {
            color.setAlphaF(0.45);
        }
        return color;
    }

    QString m_themeName;
};
} // namespace

IconManager::IconManager() = default;

void IconManager::setIcon(QAction *action, const QString &iconName)
{
    m_actionMap[action] = iconName;

    Q_EMIT requestIconUpdate();
}

void IconManager::setIcon(QAbstractButton *button, const QString &iconName)
{
    m_buttonMap[button] = iconName;

    Q_EMIT requestIconUpdate();
}

IconManager &IconManager::instance()
{
    static IconManager iconManager;

    return iconManager;
}

void IconManager::slotUpdateIcons(bool isDarkTheme)
{
    const auto themeString{isDarkTheme ? u"dark/"_s : u"light/"_s};

    for (auto iterator{m_actionMap.begin()}; iterator != m_actionMap.end(); iterator++) {
        iterator.key()->setIcon(QIcon(u":/icons/"_s + themeString + iterator.value()));
    }

    for (auto iterator{m_buttonMap.begin()}; iterator != m_buttonMap.end(); iterator++) {
        iterator.key()->setIcon(QIcon(u":/icons/"_s + themeString + iterator.value()));
    }
}

QIcon IconManager::uiIcon(const QString &themeName)
{
    if (themeName.isEmpty()) {
        return {};
    }
    return QIcon{new PaletteAdaptedIconEngine{themeName}};
}

#include "moc_iconmanager.cpp"
