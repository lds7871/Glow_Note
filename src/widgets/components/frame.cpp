// SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "frame.hpp"
#include <QEvent>
#include <QPainter>
#include <QStyle>

#include "canvas/canvas.hpp"
#include "glownoteglobalconfig.h"

using namespace Qt::Literals::StringLiterals;
Frame::Frame(QWidget *parent)
    : QFrame(parent)
{
    setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Minimum);
    setFrameShape(QFrame::NoFrame);
    setAutoFillBackground(false);

    setAttribute(Qt::WA_Hover, true);
    setFocusPolicy(Qt::StrongFocus);

    // Repaint when the HUD background opacity (or any other setting) changes
    // so the translucent background updates immediately.
    connect(GlowNoteGlobalConfig::self(), &GlowNoteGlobalConfig::configChanged, this, [this]() {
        update();
    });
}

void Frame::paintEvent([[maybe_unused]] QPaintEvent *event)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const QPalette pal = palette();

    QColor background = pal.color(QPalette::Window);
    // HUD background opacity (0-100 %) from the settings; the border stays
    // fully opaque.
    background.setAlphaF(background.alphaF() * static_cast<qreal>(GlowNoteGlobalConfig::hudBackgroundOpacity()) / 100.0);
    const bool isLightBackground = background.lightnessF() > 0.5;
    const QColor borderColor = isLightBackground ? pal.color(QPalette::Dark) : pal.color(QPalette::Light);

    const int radius = style()->pixelMetric(QStyle::PM_ToolBarItemMargin, nullptr, this);

    QRectF r = rect();

    // High-DPI 1-physical-pixel border
    const qreal dpr = devicePixelRatioF();
    const qreal penWidth = 1.0 / dpr;

    r.adjust(penWidth / 2.0, penWidth / 2.0, -penWidth / 2.0, -penWidth / 2.0);

    // Reproduce the canvas content behind this widget so the translucent
    // background blends against it even when the canvas itself did not
    // repaint in this pass; without this base, repeated HUD repaints would
    // compound the alpha and slowly turn the panel opaque again.
    if (Canvas *canvas = canvasWidget()) {
        // The HUD frames are siblings of the canvas in the board layout, not
        // descendants. QWidget::mapTo() is only defined between widgets in a
        // parent-child relation; for unrelated widgets it degenerates to
        // global coordinates, which drags the window's screen offset into
        // the source rect and misaligns the translucent background. Map
        // through global coordinates instead -- valid for any two widgets.
        const QPoint inCanvas{canvas->mapFromGlobal(mapToGlobal(QPoint{0, 0}))};
        const qreal scale{canvas->scale()};
        const QRectF source{inCanvas.x() * scale, inCanvas.y() * scale,
                            rect().width() * scale, rect().height() * scale};
        p.drawPixmap(rect(), canvas->canvasPixmap(), source);
    }

    // Background
    p.setPen(Qt::NoPen);
    p.setBrush(background);
    p.drawRoundedRect(r, radius, radius);

    // Border
    QPen pen(borderColor);
    pen.setWidthF(penWidth);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(r, radius, radius);
}

Canvas *Frame::canvasWidget() const
{
    if (!m_canvas) {
        for (QWidget *w{parentWidget()}; w; w = w->parentWidget()) {
            m_canvas = w->findChild<Canvas *>();
            if (m_canvas) {
                break;
            }
        }
    }
    return m_canvas;
}

void Frame::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::PaletteChange || event->type() == QEvent::StyleChange) {
        update();
    }

    QFrame::changeEvent(event);
}
#include "moc_frame.cpp"
