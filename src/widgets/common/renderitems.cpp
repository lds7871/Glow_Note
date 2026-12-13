// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "renderitems.hpp"

#include <QFont>
#include <QPen>
#include <QPointF>
#include <QRectF>
#include <QSize>
#include <QString>
#include <QVector>
#include <cmath>
#include <utility>

#include "canvas/canvas.hpp"
#include "common/constants.hpp"
#include "context/applicationcontext.hpp"
#include "context/coordinatetransformer.hpp"
#include "context/renderingcontext.hpp"
#include "context/selectioncontext.hpp"
#include "context/spatialcontext.hpp"
#include "context/uicontext.hpp"
#include "glownoteglobalconfig.h"
#include "data-structures/cachegrid.hpp"
#include "data-structures/quadtree.hpp"
#include "item/itemcache/itemcache.hpp"

void Common::renderCanvas(ApplicationContext *context)
{
    auto &spatial{*context->spatialContext()};
    auto &rendering{*context->renderingContext()};
    auto &transformer{spatial.coordinateTransformer()};
    auto *canvas{rendering.canvas()};

    const QPointF offsetPos{spatial.offsetPos()};
    canvas->setCanvasBg(canvas->canvasBg());

    // Ruled writing lines (notebook style): horizontal lines anchored to the
    // world origin so they scroll with the content like paper. They are drawn
    // on top of the canvas background but below all user content, so content
    // is never covered.
    {
        const qreal spacing{static_cast<qreal>(GlowNoteGlobalConfig::ruledLineSpacing())};
        const qreal thickness{static_cast<qreal>(GlowNoteGlobalConfig::ruledLineWidth())};
        const int opacity{GlowNoteGlobalConfig::ruledLineOpacity()};

        if (GlowNoteGlobalConfig::ruledLinesEnabled() && spacing > 0 && thickness > 0 && opacity > 0) {
            const qreal zoom{rendering.zoomFactor()};
            const QSize viewSize{canvas->dimensions()};
            const qreal viewWidth{static_cast<qreal>(viewSize.width())};
            const qreal viewHeight{static_cast<qreal>(viewSize.height())};

            QColor lineColor{GlowNoteGlobalConfig::ruledLineColor()};
            lineColor.setAlphaF(opacity / 100.0);

            // the canvas starts at world y = 0, so only rows at y >= 0 exist
            const qreal firstRow{std::ceil(offsetPos.y() / spacing)};
            const qreal lastRow{std::floor((offsetPos.y() + viewHeight / zoom) / spacing)};

            canvas->paintCanvas([&](QPainter &painter) {
                painter.setPen(QPen{lineColor, thickness * zoom});
                for (qreal row = firstRow; row <= lastRow; ++row) {
                    const qreal y{(row * spacing - offsetPos.y()) * zoom};
                    painter.drawLine(QPointF{0, y}, QPointF{viewWidth, y});
                }
            });
        }
    }

    const QPointF gridOffset{transformer.worldToGrid(offsetPos)};
    const QRectF gridViewport{gridOffset, transformer.viewToGrid(canvas->dimensions())};

    const auto visibleCells{rendering.cacheGrid().queryCells(transformer.round(gridViewport))};

    for (const auto &cell : std::as_const(visibleCells)) {
        // DEBUG VISUALIZATION
        // canvas->paintCanvas([&](QPainter &painter) {
        //     painter.setPen(QPen{Qt::white});
        //     painter.drawRect(transformer.gridToView(cell->rect()));
        // });

        if (cell->dirty()) {
            cell->pixmap().fill(Qt::transparent);
            cell->setDirty(false);

            const auto intersectingItems{spatial.quadtree().queryItems(transformer.gridToWorld(cell->rect()), [](auto &, auto &) {
                return true;
            })};

            if (intersectingItems.empty()) {
                continue;
            }

            const qreal zoom{rendering.zoomFactor()};
            const QRectF cellRectF{cell->rect().toRectF()};
            const QPointF topLeft{transformer.gridToWorld(cellRectF.topLeft())};

            cell->paint([&](QPainter &painter) {
                for (const auto &item : std::as_const(intersectingItems)) {
                    if (item->needsCaching()) {
                        rendering.itemCache().drawCached(painter, item, transformer.gridToWorld(cellRectF), cellRectF.topLeft());
                    } else {
                        painter.save();
                        painter.scale(zoom, zoom);

                        QTransform cell;
                        cell.translate(topLeft.x(), topLeft.y());
                        painter.setTransform(cell.inverted(), true);

                        painter.setTransform(item->transformObj(), true);
                        item->draw(painter, QPointF{0, 0});
                        painter.restore();
                    }
                }
            });
        }

        canvas->paintCanvas([&](QPainter &painter) {
            painter.drawPixmap(transformer.round(transformer.gridToView(cell->rect())), cell->pixmap());
        });
    }

    // The canvas is anchored at the world origin (its top-left corner) and
    // extends only towards the right and downwards, so draw reference
    // baseline lines at the left-most (x = 0) and top-most (y = 0) edges.
    // The viewport can never go beyond the origin, hence the lines are always
    // at or outside the viewport edges; when they sit exactly on an edge they
    // are drawn the configured margin inside it. Color and margin come from
    // the settings (ReferenceBaseline group); the color follows the theme,
    // just like the canvas background color. Each line also carries reference
    // coordinate ticks and labels every Common::referenceCoordinateStep world
    // px (500 by default), so positions can be read off the lines directly.
    // The lines and ticks are always drawn fully opaque; only the coordinate
    // numbers idle at 90% transparency (10% opacity) and switch instantly to
    // fully opaque while the mouse hovers over them, so they stay
    // unobtrusive until needed. The "always show coordinate numbers" setting
    // (ReferenceBaseline group) keeps them opaque at all times.
    {
        const QPointF originInView{transformer.worldToView(QPointF{0, 0})};
        const QSize viewSize{canvas->dimensions()};
        const qreal viewWidth{static_cast<qreal>(viewSize.width())};
        const qreal viewHeight{static_cast<qreal>(viewSize.height())};
        const qreal edgeOffset{static_cast<qreal>(GlowNoteGlobalConfig::baselineEdgeOffset())};
        const QColor baselineColor{UIContext::isDarkTheme() ? GlowNoteGlobalConfig::baselineColorDark()
                                                            : GlowNoteGlobalConfig::baselineColorLight()};
        constexpr int step{Common::referenceCoordinateStep};
        constexpr qreal tickHalf{Common::referenceCoordinateTickHalf};
        constexpr qreal labelBoxWidth{60};
        constexpr qreal labelBoxHeight{16};

        const qreal x{originInView.x()};
        const qreal y{originInView.y()};
        const bool verticalVisible{x >= 0 && x <= viewWidth};
        const bool horizontalVisible{y >= 0 && y <= viewHeight};
        const qreal drawX{qMax(x, edgeOffset)};
        const qreal drawY{qMax(y, edgeOffset)};

        // Collect the label data first (pure geometry, no painter needed) so
        // it can be hit-tested against the mouse position before painting.
        struct CoordinateLabel {
            QRectF rect;  // text box
            QPointF tick; // tick center on the baseline
            int value;    // world coordinate value
        };
        QVector<CoordinateLabel> verticalLabels;
        QVector<CoordinateLabel> horizontalLabels;

        // Vertical baseline at world x = 0: label world y coordinates. Start
        // at the first multiple of step at or below the top viewport edge, but
        // at least one step past the origin.
        if (verticalVisible) {
            const qreal topWorldY{transformer.viewToWorld(QPointF{0, 0}).y()};
            for (int k{std::max(1, static_cast<int>(std::ceil(topWorldY / step)))}; ; ++k) {
                const QPointF p{transformer.worldToView(QPointF{0, static_cast<qreal>(k * step)})};
                if (p.y() > viewHeight) {
                    break;
                }
                verticalLabels.append(CoordinateLabel{
                    QRectF{drawX + tickHalf + 4, qMax(p.y() - labelBoxHeight / 2, 0.0),
                           labelBoxWidth, labelBoxHeight},
                    QPointF{drawX, p.y()},
                    k * step});
            }
        }

        // Horizontal baseline at world y = 0: label world x coordinates, same
        // stepping as above. The numbers sit centered below their tick; when
        // the line is too close to the bottom edge for that, they flip above
        // it so they are never clipped away.
        if (horizontalVisible) {
            const qreal leftWorldX{transformer.viewToWorld(QPointF{0, 0}).x()};
            const qreal below{drawY + tickHalf + 2};
            const qreal labelY{below + labelBoxHeight <= viewHeight
                                   ? below
                                   : drawY - tickHalf - 2 - labelBoxHeight};
            for (int k{std::max(1, static_cast<int>(std::ceil(leftWorldX / step)))}; ; ++k) {
                const QPointF p{transformer.worldToView(QPointF{static_cast<qreal>(k * step), 0})};
                if (p.x() > viewWidth) {
                    break;
                }
                horizontalLabels.append(CoordinateLabel{
                    QRectF{p.x() - labelBoxWidth / 2, labelY, labelBoxWidth, labelBoxHeight},
                    QPointF{p.x(), drawY},
                    k * step});
            }
        }

        // Hover detection: the mouse counts as hovering when it is over one of
        // the label boxes (with a little padding).
        const QPointF mousePos{rendering.mouseViewPos()};
        bool hovered{false};
        if (mousePos.x() >= 0 && mousePos.y() >= 0) {
            const QRectF padded{mousePos, QSize{8, 8}};
            const auto hits{[&](const QVector<CoordinateLabel> &labels) {
                for (const auto &label : std::as_const(labels)) {
                    if (label.rect.adjusted(-4, -4, 4, 4).intersects(padded)) {
                        return true;
                    }
                }
                return false;
            }};
            hovered = hits(verticalLabels) || hits(horizontalLabels);
        }
        rendering.setBaselineLabelsHovered(hovered);

        // The numbers idle at 90% transparent (10% opacity) and switch
        // instantly to fully opaque while hovered; the setting keeps them
        // opaque all the time. Lines and ticks always use the full color.
        const bool labelsAlwaysOpaque{GlowNoteGlobalConfig::baselineLabelsAlwaysOpaque()};
        QColor labelColor{baselineColor};
        labelColor.setAlphaF(labelsAlwaysOpaque || hovered ? 1.0 : 0.1);

        canvas->paintCanvas([&](QPainter &painter) {
            const QPen baselinePen{baselineColor, Common::referenceBaselineWidth};
            painter.setPen(baselinePen);

            QFont labelFont{painter.font()};
            labelFont.setPixelSize(11);
            painter.setFont(labelFont);

            const QPen labelPen{labelColor, 1}; // pen width is irrelevant for text

            if (verticalVisible) {
                painter.drawLine(QPointF{drawX, 0}, QPointF{drawX, viewHeight});
                for (const auto &label : std::as_const(verticalLabels)) {
                    painter.setPen(baselinePen);
                    painter.drawLine(QPointF{drawX - tickHalf, label.tick.y()},
                                     QPointF{drawX + tickHalf, label.tick.y()});
                    painter.setPen(labelPen);
                    painter.drawText(label.rect, Qt::AlignLeft | Qt::AlignVCenter,
                                     QString::number(label.value));
                }
            }

            if (horizontalVisible) {
                // Set the pen explicitly: the vertical loop above may have
                // left the faded label pen active.
                painter.setPen(baselinePen);
                painter.drawLine(QPointF{0, drawY}, QPointF{viewWidth, drawY});
                for (const auto &label : std::as_const(horizontalLabels)) {
                    painter.setPen(baselinePen);
                    painter.drawLine(QPointF{label.tick.x(), drawY - tickHalf},
                                     QPointF{label.tick.x(), drawY + tickHalf});
                    painter.setPen(labelPen);
                    painter.drawText(label.rect, Qt::AlignHCenter | Qt::AlignVCenter,
                                     QString::number(label.value));
                }
            }
        });
    }

    context->selectionContext()->renderHandles();
}
