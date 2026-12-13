// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QPointF>
#include <QRect>
#include <QTimer>
#include <QVariantAnimation>

class Canvas;
class ApplicationContext;
class CacheGrid;
class ItemCache;

class RenderingContext : public QObject
{
    Q_OBJECT
public:
    explicit RenderingContext(ApplicationContext *context);
    ~RenderingContext() override;

    [[nodiscard]] Canvas *canvas() const;
    CacheGrid &cacheGrid() const;
    ItemCache &itemCache() const;

    void markForRender();
    void markForUpdate();
    void markForUpdate(const QRect &region);

    [[nodiscard]] qreal zoomFactor() const;
    void setZoomFactor(qreal newValue);
    void updateZoomFactor(qreal newValue, QPoint center = {-1, -1});
    void zoomIn();
    void zoomOut();
    [[nodiscard]] bool canZoomIn() const;
    [[nodiscard]] bool canZoomOut() const;

    [[nodiscard]] int fps() const;

    void setCanvasBackground(const QColor &color);
    void reset();

    // Reference-baseline coordinate label hover effect: the mouse position in
    // view (canvas pixmap) coordinates, plus a smoothed 0..1 progress that
    // fades the labels between 90% transparent (idle) and fully opaque
    // (hovered).
    void setMouseViewPos(const QPointF &pos);
    void clearMouseViewPos();
    [[nodiscard]] QPointF mouseViewPos() const; // x < 0 when outside the canvas

    void setBaselineLabelsHovered(bool hovered);
    [[nodiscard]] qreal baselineLabelHoverProgress() const;

Q_SIGNALS:
    void zoomFactorChanged(qreal newZoomFactor);
    void canvasRendered();
    void canvasUpdated();

private:
    void canvasResized();
    Canvas *m_canvas{nullptr};

    QTimer m_frameTimer;

    bool m_needsReRender{false};
    bool m_needsUpdate{false};
    QRect m_updateRegion;

    std::unique_ptr<CacheGrid> m_cacheGrid{nullptr};
    std::unique_ptr<ItemCache> m_itemCache{nullptr};
    ApplicationContext *const m_applicationContext;

    QPointF m_mouseViewPos{-1, -1}; // invalid (-1, -1) while outside the canvas
    QVariantAnimation m_baselineLabelHoverAnim;
    qreal m_baselineLabelHoverProgress{0.0};
    bool m_baselineLabelsHovered{false};
};
