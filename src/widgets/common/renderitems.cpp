// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "renderitems.hpp"

#include <QPen>
#include <QPointF>
#include <QRectF>
#include <QSize>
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
    // just like the canvas background color.
    {
        const QPointF originInView{transformer.worldToView(QPointF{0, 0})};
        const QSize viewSize{canvas->dimensions()};
        const qreal viewWidth{static_cast<qreal>(viewSize.width())};
        const qreal viewHeight{static_cast<qreal>(viewSize.height())};
        const qreal edgeOffset{static_cast<qreal>(GlowNoteGlobalConfig::baselineEdgeOffset())};
        const QColor baselineColor{UIContext::isDarkTheme() ? GlowNoteGlobalConfig::baselineColorDark()
                                                            : GlowNoteGlobalConfig::baselineColorLight()};

        canvas->paintCanvas([&](QPainter &painter) {
            painter.setPen(QPen{baselineColor, Common::referenceBaselineWidth});

            const qreal x{originInView.x()};
            if (x >= 0 && x <= viewWidth) {
                const qreal drawX{qMax(x, edgeOffset)};
                painter.drawLine(QPointF{drawX, 0}, QPointF{drawX, viewHeight});
            }

            const qreal y{originInView.y()};
            if (y >= 0 && y <= viewHeight) {
                const qreal drawY{qMax(y, edgeOffset)};
                painter.drawLine(QPointF{0, drawY}, QPointF{viewWidth, drawY});
            }
        });
    }

    context->selectionContext()->renderHandles();
}
