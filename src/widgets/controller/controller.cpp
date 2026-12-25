// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "controller.hpp"

#include <QApplication>
#include <QDateTime>
#include <QLineF>
#include <QPainter>
#include <QPointingDevice>
#include <QTouchEvent>
#include <QWheelEvent>

#include "canvas/canvas.hpp"
#include "command/commandhistory.hpp"
#include "command/insertitemcommand.hpp"
#include "common/constants.hpp"
#include "components/toolbar.hpp"
#include "context/applicationcontext.hpp"
#include "context/coordinatetransformer.hpp"
#include "context/renderingcontext.hpp"
#include "context/selectioncontext.hpp"
#include "context/spatialcontext.hpp"
#include "context/uicontext.hpp"
#include "data-structures/cachegrid.hpp"
#include "glownote_debug.h"
#include "event/event.hpp"
#include "item/item.hpp"
#include "item/itemcache/itemcache.hpp"
#include "mime/mimemanager.hpp"
#include "tools/texttool.hpp"

Controller::Controller(ApplicationContext *context, QObject *parent)
    : QObject{parent}
    , m_context{context}
    , m_zoomTimer{new QTimer{this}}
{
    connect(m_zoomTimer, &QTimer::timeout, this, &Controller::renderZoom);
    connect(qApp, &QGuiApplication::applicationStateChanged, this, &Controller::applicationStateChanged);
    // Watch all events to observe raw touch events and suppress the
    // touch-emulated mouse events while a two-finger gesture is running.
    qApp->installEventFilter(this);
}

Controller::~Controller()
{
    qApp->removeEventFilter(this);
    qCDebug(GLOWNOTE_LOG) << "Object deleted: Controller";
}

void Controller::mousePressed(QMouseEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    // No on really clicks in this corner (0, 0) and this solves a
    // bug on Hyprland where it would register a mouse press in this corner
    if (event->pos() == QPoint{0, 0}) {
        return;
    }

    const qint64 lastTime{m_lastClickTime};
    m_lastClickTime = QDateTime::currentMSecsSinceEpoch();
    if (m_lastClickTime - lastTime <= Common::doubleClickInterval && !m_mouseMoved) {
        m_clickCount++;

        if (m_clickCount == 2) {
            mouseDoubleClick(event);
        } else if (m_clickCount == 3) {
            mouseTripleClick(event);
        }
        return;
    } else {
        m_clickCount = 1;
        m_mouseMoved = false;
    }

    auto contextEvent{m_context->uiContext()->appEvent()};
    auto toolBar{m_context->uiContext()->toolBar()};
    auto canvas{m_context->renderingContext()->canvas()};
    contextEvent->setPos(event->pos(), canvas->scale());
    contextEvent->setButton(event->button());
    contextEvent->setModifiers(event->modifiers());

    if (event->button() == Qt::MiddleButton) {
        m_movingWithMiddleClick = true;
        toolBar->curTool().cleanup();
        toolBar->tool(Tool::Type::Move).mousePressed(m_context);
        return;
    }

    toolBar->curTool().mousePressed(m_context);

    if (event->type() != QEvent::TabletPress) {
        contextEvent->setPressure(1.0);
    }
}

void Controller::mouseDoubleClick(QMouseEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    auto contextEvent{m_context->uiContext()->appEvent()};
    auto toolBar{m_context->uiContext()->toolBar()};
    auto canvas{m_context->renderingContext()->canvas()};

    contextEvent->setPos(event->pos(), canvas->scale());
    contextEvent->setButton(event->button());
    contextEvent->setModifiers(event->modifiers());

    toolBar->curTool().mouseDoubleClick(m_context);
}

void Controller::mouseTripleClick(QMouseEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    auto contextEvent{m_context->uiContext()->appEvent()};
    auto toolBar{m_context->uiContext()->toolBar()};
    auto canvas{m_context->renderingContext()->canvas()};

    contextEvent->setPos(event->pos(), canvas->scale());
    contextEvent->setButton(event->button());
    contextEvent->setModifiers(event->modifiers());

    toolBar->curTool().mouseTripleClick(m_context);
}

void Controller::mouseMoved(QMouseEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    m_mouseMoved = true;

    auto contextEvent{m_context->uiContext()->appEvent()};
    auto toolBar{m_context->uiContext()->toolBar()};
    auto canvas{m_context->renderingContext()->canvas()};

    contextEvent->setPos(event->pos(), canvas->scale());
    contextEvent->setButton(event->button());
    contextEvent->setModifiers(event->modifiers());

    // Track the mouse in view coordinates so the reference-baseline
    // coordinate labels can react to hover (fade to full opacity).
    m_context->renderingContext()->setMouseViewPos(QPointF{event->pos()} * canvas->scale());
    m_context->renderingContext()->markForRender();

    if (m_movingWithMiddleClick) {
        toolBar->tool(Tool::Type::Move).mouseMoved(m_context);
        return;
    }

    toolBar->curTool().mouseMoved(m_context);
}

void Controller::mouseReleased(QMouseEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    auto contextEvent{m_context->uiContext()->appEvent()};
    auto toolBar{m_context->uiContext()->toolBar()};
    auto canvas{m_context->renderingContext()->canvas()};

    contextEvent->setPos(event->pos(), canvas->scale());
    contextEvent->setButton(event->button());
    contextEvent->setModifiers(event->modifiers());

    if (event->button() == Qt::MiddleButton) {
        m_movingWithMiddleClick = false;
        toolBar->tool(Tool::Type::Move).mouseReleased(m_context);
        canvas->setCursor(toolBar->curTool().cursor());
        return;
    }

    toolBar->curTool().mouseReleased(m_context);
}

void Controller::tablet(QTabletEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    auto ev{m_context->uiContext()->appEvent()};
    auto toolBar{m_context->uiContext()->toolBar()};

    if (!m_usingStylusEraser && event->pointerType() == QPointingDevice::PointerType::Eraser) {
        m_usingStylusEraser = true;
        toolBar->curTool().cleanup();

        const Tool::Type oldTool = toolBar->curTool().type();
        toolBar->changeTool(m_stashedTool);
        m_stashedTool = oldTool;
    }

    if (m_usingStylusEraser && event->pointerType() != QPointingDevice::PointerType::Eraser) {
        m_usingStylusEraser = false;
        toolBar->curTool().cleanup();

        const Tool::Type oldTool = toolBar->curTool().type();
        toolBar->changeTool(m_stashedTool);
        m_stashedTool = oldTool;
    }

    constexpr qreal targetRangeStart{0};
    constexpr qreal targetRangeEnd{1.0};

    // transform the pressure to fit within this range
    ev->setPressure(event->pressure() * (targetRangeEnd - targetRangeStart) + targetRangeStart);

    toolBar->curTool().tablet(m_context);
}

void Controller::keyPressed(QKeyEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    auto contextEvent{m_context->uiContext()->appEvent()};
    auto toolBar{m_context->uiContext()->toolBar()};

    contextEvent->setKey(event->key());
    contextEvent->setModifiers(event->modifiers());
    contextEvent->setText(event->text());

    if (event->key() == Qt::Key_Space && !event->isAutoRepeat() && !m_spacePanActive) {
        bool shouldActivateSpacePan{true};
        Tool &curTool{toolBar->curTool()};
        if (curTool.type() == Tool::Type::Text) {
            auto *textTool{dynamic_cast<TextTool *>(&curTool)};
            const std::shared_ptr<TextItem> curItem{textTool == nullptr ? nullptr : textTool->curItem()};

            // we don't want to handle it in case the user is editing text
            if (curItem && curItem->mode() == TextItem::Mode::Edit) {
                shouldActivateSpacePan = false;
            }
        }

        if (shouldActivateSpacePan) {
            m_spacePanPreviousTool = curTool.type();
            m_spacePanActive = true;
            toolBar->changeTool(Tool::Type::Move);
            return;
        }
    }

    toolBar->curTool().keyPressed(m_context);
}

void Controller::keyReleased(QKeyEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    auto contextEvent{m_context->uiContext()->appEvent()};
    auto toolBar{m_context->uiContext()->toolBar()};

    contextEvent->setKey(event->key());
    contextEvent->setModifiers(event->modifiers());
    contextEvent->setText(event->text());

    if (event->key() == Qt::Key_Space && !event->isAutoRepeat() && m_spacePanActive) {
        m_spacePanActive = false;
        toolBar->changeTool(m_spacePanPreviousTool);
        return;
    }

    toolBar->curTool().keyReleased(m_context);
}

void Controller::inputMethodInvoked(QInputMethodEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }
    auto contextEvent{m_context->uiContext()->appEvent()};
    auto toolBar{m_context->uiContext()->toolBar()};

    contextEvent->setPreeditString(event->preeditString(), event->attributes());
    contextEvent->setCommitString(event->commitString(), event->replacementStart(), event->replacementLength());

    toolBar->curTool().inputMethodInvoked(m_context);
}

void Controller::inputMethodQueryInvoked(Qt::InputMethodQuery query, QVariant *value)
{
    if (m_zoomInProgress) {
        return;
    }
    auto toolBar{m_context->uiContext()->toolBar()};
    *value = toolBar->curTool().inputMethodQueryInvoked(m_context, query);
}

void Controller::leave([[maybe_unused]] QEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    auto toolBar{m_context->uiContext()->toolBar()};

    // The mouse left the canvas: fade the coordinate labels back to idle.
    m_context->renderingContext()->clearMouseViewPos();

    toolBar->curTool().leave(m_context);
}

void Controller::dragEnter(QDragEnterEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    m_droppedItems = m_context->mimeManager()->readData(*event->mimeData());

    if (m_droppedItems.isEmpty()) {
        return;
    }

    event->acceptProposedAction();

    m_context->renderingContext()->canvas()->setOverlayBg(Qt::transparent);
    dragMove(event);
}

void Controller::dragMove(QDragMoveEvent *event)
{
    if (m_zoomInProgress) {
        return;
    }

    auto *canvas{m_context->renderingContext()->canvas()};

    auto contextEvent{m_context->uiContext()->appEvent()};
    contextEvent->setPos(event->position().toPoint(), canvas->scale());
    contextEvent->setModifiers(event->modifiers());

    const QPointF offsetPos{m_context->spatialContext()->offsetPos()};
    const qreal zoom{m_context->renderingContext()->zoomFactor()};

    canvas->paintOverlay([&](QPainter &painter) -> void {
        painter.scale(zoom, zoom);

        for (const auto &item : std::as_const(m_droppedItems)) {
            item->erase(painter, offsetPos);
        }
    });

    QRectF boundingBox;

    for (const auto &item : std::as_const(m_droppedItems)) {
        boundingBox |= item->boundingBox();
    }

    auto transformer{m_context->spatialContext()->coordinateTransformer()};

    for (const auto &item : std::as_const(m_droppedItems)) {
        const auto transform{item->transformObj().inverted()};

        const auto localInitialPos{transform.map(boundingBox.center())};
        const auto localFinalPos{transform.map(transformer.viewToWorld(contextEvent->pos()))};

        const auto localDelta{localFinalPos - localInitialPos};

        item->translate(localDelta);
    }

    canvas->paintOverlay([&](QPainter &painter) -> void {
        painter.scale(zoom, zoom);

        painter.translate(-offsetPos);

        for (const auto &item : std::as_const(m_droppedItems)) {
            painter.save();
            painter.setTransform(item->transformObj(), true);
            item->draw(painter, QPointF{0, 0});
            painter.restore();
        }
    });

    m_context->renderingContext()->markForUpdate();
}

void Controller::dragLeave()
{
    if (m_zoomInProgress) {
        return;
    }

    auto *canvas{m_context->renderingContext()->canvas()};

    const QPointF offsetPos{m_context->spatialContext()->offsetPos()};
    const qreal zoom{m_context->renderingContext()->zoomFactor()};

    canvas->paintOverlay([&](QPainter &painter) -> void {
        painter.scale(zoom, zoom);

        for (const auto &item : std::as_const(m_droppedItems)) {
            item->erase(painter, offsetPos);
        }
    });

    m_droppedItems = {};

    m_context->renderingContext()->markForUpdate();
}

void Controller::drop()
{
    if (m_zoomInProgress) {
        return;
    }

    auto commandHistory{m_context->spatialContext()->commandHistory()};
    commandHistory->push(std::make_shared<InsertItemCommand>(m_droppedItems));

    m_context->selectionContext()->setSelectedItems(m_droppedItems.begin(), m_droppedItems.end());

    dragLeave();

    m_context->renderingContext()->markForRender();
    m_context->renderingContext()->markForUpdate();
}

void Controller::applicationStateChanged(const Qt::ApplicationState state)
{
    if (state == Qt::ApplicationInactive || state == Qt::ApplicationSuspended) {
        QGuiApplication::inputMethod()->reset();

        const QList<QInputMethodEvent::Attribute> attributes;
        QInputMethodEvent event(QString(), attributes);
        inputMethodInvoked(&event);
    }
}

void Controller::renderZoom()
{
    if (m_zoomDelta == 0) {
        return;
    }

    auto renderingContext{m_context->renderingContext()};
    auto spatialContext{m_context->spatialContext()};

    const qreal oldZoomFactor{renderingContext->zoomFactor()};
    const qreal relFactor{std::pow(Common::zoomMultiplier, m_zoomDelta)};
    const qreal newZoomFactor{oldZoomFactor * relFactor};

    renderingContext->setZoomFactor(newZoomFactor);
    spatialContext->setOffsetPos(m_zoomPixmapOffsetPos / oldZoomFactor + spatialContext->offsetPos());

    renderingContext->cacheGrid().markAllDirty();
    renderingContext->itemCache().clear();
    renderingContext->markForRender();
    renderingContext->markForUpdate();

    connect(
        renderingContext,
        &RenderingContext::canvasRendered,
        this,
        [this]() -> void {
            m_zoomInProgress = false;
        },
        Qt::SingleShotConnection);

    m_zoomDelta = 0;
    m_zoomPixmap = QPixmap{};
    m_zoomPixmapOffsetPos = QPointF{0, 0};
    m_pinchAccumulator = 0.0;
}

void Controller::zoomAt(const QPoint &pos, const int delta)
{
    if (delta == 0) {
        return;
    }

    auto canvas{m_context->renderingContext()->canvas()};
    auto contextEvent{m_context->uiContext()->appEvent()};

    contextEvent->setPos(pos, canvas->scale());

    if (canvas->overlayDirty()) {
        canvas->setOverlayBg(canvas->overlayBg());
    }

    if (m_zoomPixmap.isNull()) {
        m_zoomPixmap = canvas->canvasPixmap();
    }

    const int curDelta{delta > 0 ? 1 : -1};
    const qreal oldZoomFactor{std::pow(Common::zoomMultiplier, m_zoomDelta)};
    const qreal newZoomFactor{std::pow(Common::zoomMultiplier, m_zoomDelta + curDelta)};
    const qreal prevZoomFactor{m_context->renderingContext()->zoomFactor() * oldZoomFactor};

    if (curDelta < 0 && prevZoomFactor - Common::zoomOutLimit <= 1e-9) {
        return;
    }

    if (curDelta > 0 && Common::zoomInLimit - prevZoomFactor <= 1e-9) {
        return;
    }

    m_zoomDelta += curDelta;
    const QPointF &cursor{contextEvent->pos() / oldZoomFactor + m_zoomPixmapOffsetPos}; // converting to pixmap coordinates

    // calculate new offset position based on cursor position
    m_zoomPixmapOffsetPos.setX(cursor.x() - (cursor.x() - m_zoomPixmapOffsetPos.x()) * oldZoomFactor / newZoomFactor);
    m_zoomPixmapOffsetPos.setY(cursor.y() - (cursor.y() - m_zoomPixmapOffsetPos.y()) * oldZoomFactor / newZoomFactor);

    canvas->setCanvasBg(canvas->canvasBg());
    canvas->paintCanvas([&](QPainter &painter) -> void {
        painter.scale(newZoomFactor, newZoomFactor);
        painter.drawPixmap(-m_zoomPixmapOffsetPos, m_zoomPixmap);
    });

    m_context->renderingContext()->markForUpdate();

    m_zoomInProgress = true;
    m_zoomTimer->start(Common::zoomRenderWaitTime);
}

void Controller::wheel(QWheelEvent *event)
{
    if (m_twoFingerGesture) {
        // A two-finger touch gesture is driving the viewport right now.
        return;
    }

    const QPointF &offsetPos{m_context->spatialContext()->offsetPos()};
    auto canvas{m_context->renderingContext()->canvas()};
    auto contextEvent{m_context->uiContext()->appEvent()};
    const qreal zoomFactor{m_context->renderingContext()->zoomFactor()};

    contextEvent->setPos(event->position().toPoint(), canvas->scale());
    contextEvent->setModifiers(event->modifiers());

    if (event->modifiers() & Qt::ControlModifier) {
        const int curDelta{event->angleDelta().y() > 0 ? 1 : -1};
        zoomAt(event->position().toPoint(), curDelta);
        return;
    }

    if (m_zoomInProgress) {
        return;
    }

    if (canvas->overlayDirty()) {
        canvas->setOverlayBg(canvas->overlayBg());
    }

    // temporary fix for adding shift modifier as horizontal modifier until shift as the horizontal modifier is not added as kde's defaults
    if (event->modifiers() & Qt::ShiftModifier) {
        const QPoint &angleDelta{event->angleDelta()};
        const QPointF scrollDelta{angleDelta.y() != 0 ? QPointF{static_cast<qreal>(angleDelta.y()), 0.0} : QPointF{angleDelta}};

        m_context->spatialContext()->setOffsetPos(offsetPos - scrollDelta / zoomFactor);
        m_context->renderingContext()->markForRender();
        m_context->renderingContext()->markForUpdate();

        QGuiApplication::inputMethod()->update(Qt::ImQueryInput);
        return;
    }

    // Smooth wheel scrolling: accumulate the wheel delta into an eased run
    // instead of jumping the viewport in a single step. The easing run marks
    // itself for render/update on every tick.
    const QPointF wheelDelta{static_cast<qreal>(event->angleDelta().x()), static_cast<qreal>(event->angleDelta().y())};
    m_context->spatialContext()->smoothScrollBy(-wheelDelta / zoomFactor);

    QGuiApplication::inputMethod()->update(Qt::ImQueryInput);
}

void Controller::nativeGesture(QNativeGestureEvent *event)
{
    // Remember that the platform is emitting native gestures: the two-finger
    // touch handler suppresses itself for a short while afterwards so the same
    // physical pinch is not applied twice (pan/zoom from touch points on top
    // of the native gesture zoom).
    m_lastNativeGestureTime = QDateTime::currentMSecsSinceEpoch();

    if (event->gestureType() != Qt::ZoomNativeGesture) {
        return;
    }

    m_pinchAccumulator += event->value();

    constexpr qreal pinchThreshold{0.05};
    if (m_pinchAccumulator >= pinchThreshold) {
        while (m_pinchAccumulator >= pinchThreshold) {
            zoomAt(event->position().toPoint(), 1);
            m_pinchAccumulator -= pinchThreshold;
        }
    } else if (m_pinchAccumulator <= -pinchThreshold) {
        while (m_pinchAccumulator <= -pinchThreshold) {
            zoomAt(event->position().toPoint(), -1);
            m_pinchAccumulator += pinchThreshold;
        }
    }
}

bool Controller::eventFilter(QObject *watched, QEvent *event)
{
    // Note: this filter is installed on qApp, so it observes every event of
    // the application; `watched` is the event's receiver (a window widget for
    // touch input), not qApp. Attribution to the canvas is decided per touch
    // point below (widgetAt), so events aimed at other windows are ignored.
    switch (event->type()) {
    case QEvent::TouchBegin:
    case QEvent::TouchUpdate:
    case QEvent::TouchEnd:
    case QEvent::TouchCancel:
        if (handleTouchEvent(static_cast<QTouchEvent *>(event))) {
            return true; // the gesture consumed the event
        }
        break;
    case QEvent::MouseMove:
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonRelease:
    case QEvent::MouseButtonDblClick:
        // While a two-finger gesture sequence is running, the fingers
        // drive the viewport: drop the mouse events emulated from touch
        // so the first finger does not keep drawing/panning meanwhile.
        // Real mouse input (MouseEventNotSynthesized) passes through.
        if (m_twoFingerGesture && isTouchEmulatedMouse(*static_cast<QMouseEvent *>(event))) {
            return true;
        }
        break;
    default:
        break;
    }
    return QObject::eventFilter(watched, event);
}

bool Controller::handleTouchEvent(QTouchEvent *event)
{
    if (event->type() == QEvent::TouchCancel) {
        if (m_pinchActive) {
            applyTwoFingerPinchResult();
        }
        resetTwoFingerGesture();
        return false;
    }

    // Track the finger set: released points leave, everything else stays.
    for (const QEventPoint &point : event->points()) {
        if (point.state() == QEventPoint::State::Released) {
            m_activeTouchIds.remove(point.id());
        } else {
            m_activeTouchIds.insert(point.id());
        }
    }

    if (m_activeTouchIds.size() < 2) {
        // The pinch is over: commit whatever the gesture accumulated so far
        // (the canvas currently shows the snapshot, not the real tiles).
        if (m_pinchActive) {
            applyTwoFingerPinchResult();
        }
        if (m_activeTouchIds.isEmpty()) {
            resetTwoFingerGesture(); // the whole sequence is done
        }
        return false;
    }

    // Two or more fingers are down: this is a two-finger gesture sequence.
    m_twoFingerGesture = true;

    if (m_zoomInProgress) {
        // A wheel zoom burst is still rendering; do not interleave.
        return false;
    }

    // Platforms that emit native gestures for the same physical pinch
    // (macOS/Wayland trackpads) are already driving the zoom through
    // nativeGesture(): do not apply the touch-derived gesture on top of it.
    if (m_lastNativeGestureTime != 0
        && QDateTime::currentMSecsSinceEpoch() - m_lastNativeGestureTime < 500) {
        return false;
    }

    auto *renderingContext{m_context->renderingContext()};
    auto *canvas{renderingContext->canvas()};
    auto *spatialContext{m_context->spatialContext()};

    // Gesture participants: fingers directly over the canvas (touch on
    // toolbars, dialogs or other windows does not count). Positions are
    // converted to view coordinates (device px), like the mouse path does.
    QHash<int, QPointF> candidates;
    for (const QEventPoint &point : event->points()) {
        if (point.state() == QEventPoint::State::Released) {
            continue;
        }
        if (QApplication::widgetAt(point.globalPosition().toPoint()) != canvas) {
            continue;
        }
        const QPoint local{canvas->mapFromGlobal(point.globalPosition().toPoint())};
        candidates.insert(point.id(), QPointF{local} * canvas->scale());
    }

    if (candidates.size() < 2) {
        return false;
    }

    // Pick stable anchors: keep the previous pair while both are still over
    // the canvas, otherwise (re)anchor on two candidates without applying
    // motion for this frame (avoids a jump when fingers are picked up or
    // swapped).
    QPointF p1;
    QPointF p2;
    if (m_pinchAnchorId1 != m_pinchAnchorId2
        && candidates.contains(m_pinchAnchorId1)
        && candidates.contains(m_pinchAnchorId2)) {
        p1 = candidates.value(m_pinchAnchorId1);
        p2 = candidates.value(m_pinchAnchorId2);
    } else {
        auto it = candidates.constBegin();
        p1 = it.value();
        m_pinchAnchorId1 = it.key();
        ++it;
        p2 = it.value();
        m_pinchAnchorId2 = it.key();
        m_pinchReanchor = true;
    }

    if (!m_pinchActive) {
        // Start the gesture: snapshot the canvas, interrupt whatever tool
        // operation was in progress (same pattern as the middle-button pan
        // and the stylus-eraser tool switch).
        m_pinchActive = true;
        m_pinchBaseZoom = renderingContext->zoomFactor();
        m_pinchBaseOffset = spatialContext->offsetPos();
        m_pinchZoom = m_pinchBaseZoom;
        m_pinchOffset = m_pinchBaseOffset;
        m_pinchPixmap = canvas->canvasPixmap();
        m_context->uiContext()->toolBar()->curTool().cleanup();
    }

    const QPointF mid{(p1 + p2) / 2};
    const qreal dist{QLineF{p1, p2}.length()};

    if (m_pinchReanchor) {
        m_pinchReanchor = false;
    } else if (m_pinchLastDist > qreal{1} && dist > qreal{1}) {
        // 1) Pan: keep the world point under the moving midpoint fixed.
        QPointF newOffset{m_pinchOffset + (m_pinchLastMid - mid) / m_pinchZoom};
        // 2) Pinch zoom around the current midpoint.
        const qreal ratio{dist / m_pinchLastDist};
        const qreal newZoom{qBound(Common::zoomOutLimit, m_pinchZoom * ratio, Common::zoomInLimit)};
        const QPointF worldUnderMid{mid / m_pinchZoom + newOffset};
        newOffset = worldUnderMid - mid / newZoom;

        // The page anchors the world origin at the viewport's top-left corner,
        // so the offset can never go negative (Page::setOffsetPos enforces the
        // same). Clamp here as well so the displayed snapshot and the state
        // committed at the end of the gesture stay consistent.
        m_pinchOffset = {qMax(qreal{0}, newOffset.x()), qMax(qreal{0}, newOffset.y())};
        m_pinchZoom = newZoom;
    }
    m_pinchLastMid = mid;
    m_pinchLastDist = dist;

    // Show the gesture result as a transformed snapshot of the canvas start
    // state (same idea as the wheel-zoom intermediate rendering): a world
    // point w was at v0 = (w - baseOffset) * baseZoom in the snapshot and
    // belongs at v1 = (w - offset) * zoom now, i.e. v1 = v0 * (zoom /
    // baseZoom) + (baseOffset - offset) * baseZoom after scaling.
    const qreal scale{m_pinchZoom / m_pinchBaseZoom};
    const QPointF snapshotTranslation{(m_pinchBaseOffset - m_pinchOffset) * m_pinchBaseZoom};

    canvas->setCanvasBg(canvas->canvasBg());
    canvas->paintCanvas([&](QPainter &painter) -> void {
        painter.scale(scale, scale);
        painter.translate(snapshotTranslation);
        painter.drawPixmap(0, 0, m_pinchPixmap);
    });
    renderingContext->markForUpdate();

    return true;
}

void Controller::applyTwoFingerPinchResult()
{
    auto *renderingContext{m_context->renderingContext()};
    auto *spatialContext{m_context->spatialContext()};

    renderingContext->setZoomFactor(m_pinchZoom);
    spatialContext->setOffsetPos(m_pinchOffset);
    renderingContext->cacheGrid().markAllDirty();
    renderingContext->itemCache().clear();
    renderingContext->markForRender();
    renderingContext->markForUpdate();

    m_pinchActive = false;
    m_pinchPixmap = QPixmap{};
    m_pinchAnchorId1 = -1;
    m_pinchAnchorId2 = -1;
    m_pinchReanchor = false;
}

void Controller::resetTwoFingerGesture()
{
    m_twoFingerGesture = false;
    m_pinchActive = false;
    m_pinchReanchor = false;
    m_pinchAnchorId1 = -1;
    m_pinchAnchorId2 = -1;
    m_pinchLastDist = 0;
    m_activeTouchIds.clear();
    m_pinchPixmap = QPixmap{};
}

bool Controller::isTouchEmulatedMouse(const QMouseEvent &event)
{
    const auto source{event.source()};
    return source == Qt::MouseEventSynthesizedByQt || source == Qt::MouseEventSynthesizedBySystem;
}

#include "moc_controller.cpp"
