// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "libglownotewidgets_private_export.h"
#include <QMouseEvent>
#include <QNativeGestureEvent>
#include <QObject>
#include <QPixmap>
#include <QPointF>
#include <QSet>
#include <memory>

#include "tools/tool.hpp"
class ApplicationContext;
class Item;
class QTouchEvent;

class LIBGLOWNOTEWIDGETS_TESTS_EXPORT Controller : public QObject
{
    Q_OBJECT

public:
    explicit Controller(ApplicationContext *context, QObject *parent = nullptr);
    ~Controller() override;

    void mousePressed(QMouseEvent *event);
    void mouseMoved(QMouseEvent *event);
    void mouseReleased(QMouseEvent *event);
    void mouseDoubleClick(QMouseEvent *event);
    void mouseTripleClick(QMouseEvent *event);
    void keyPressed(QKeyEvent *event);
    void keyReleased(QKeyEvent *event);
    void inputMethodInvoked(QInputMethodEvent *event);
    void inputMethodQueryInvoked(Qt::InputMethodQuery query, QVariant *value);
    void tablet(QTabletEvent *event);
    void wheel(QWheelEvent *event);
    void nativeGesture(QNativeGestureEvent *event);
    void leave(QEvent *event);
    void dragEnter(QDragEnterEvent *event);
    void dragMove(QDragMoveEvent *event);
    void dragLeave();
    void drop();
    void applicationStateChanged(Qt::ApplicationState state);

protected:
    // Application-wide event filter: observes raw touch events (which the
    // platform delivers even though no widget accepts them) to drive the
    // two-finger pan/zoom gesture, and drops the touch-emulated mouse events
    // while that gesture is running.
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void renderZoom();
    void zoomAt(const QPoint &pos, int delta);
    bool handleTouchEvent(QTouchEvent *event);
    void applyTwoFingerPinchResult();
    void resetTwoFingerGesture();
    [[nodiscard]] static bool isTouchEmulatedMouse(const QMouseEvent &event);
    ApplicationContext *const m_context;
    qint64 m_lastTime{};
    qint64 m_lastClickTime{};
    int m_clickCount{}; // for double/triple clicks

    QTimer *const m_zoomTimer;
    QPixmap m_zoomPixmap{};
    QPointF m_zoomPixmapOffsetPos{};
    QPointF m_zoomLastPos{};
    int m_zoomDelta{0};

    QList<std::shared_ptr<Item>> m_droppedItems;

    bool m_mouseMoved{false};
    bool m_movingWithMiddleClick{false};
    bool m_spacePanActive{false};
    Tool::Type m_spacePanPreviousTool{Tool::Type::Selection};

    bool m_usingStylusEraser{false};
    Tool::Type m_stashedTool{Tool::Type::Eraser};

    bool m_zoomInProgress{false};
    qreal m_pinchAccumulator{0.0};

    // Two-finger touch gesture (pan + pinch zoom) state. Many platforms do not
    // emit QEvent::NativeGesture for touch screen pinches (notably Windows),
    // so the gesture is derived from the raw touch points instead: while two
    // or more fingers are over the canvas, the viewport is panned by the
    // midpoint movement and zoomed by the finger distance ratio, displayed as
    // a transformed snapshot of the canvas start state until the gesture ends
    // (then the real tiles are re-rendered once, like the wheel zoom does).
    bool m_twoFingerGesture{false}; // sequence active: suppress touch-emulated mouse events
    bool m_pinchActive{false};      // two fingers over the canvas: pan/zoom is being applied
    bool m_pinchReanchor{false};    // anchors were just (re)picked: skip motion for this frame
    int m_pinchAnchorId1{-1};
    int m_pinchAnchorId2{-1};
    QSet<int> m_activeTouchIds;
    QPointF m_pinchLastMid{}; // previous midpoint, view coordinates (device px)
    qreal m_pinchLastDist{0}; // previous finger distance, view coordinates (device px)
    qreal m_pinchZoom{1};     // gesture's current target zoom factor
    QPointF m_pinchOffset{};  // gesture's current target offset
    qreal m_pinchBaseZoom{1}; // zoom factor when the gesture started (snapshot space)
    QPointF m_pinchBaseOffset{};
    QPixmap m_pinchPixmap{}; // canvas snapshot taken when the gesture started
    qint64 m_lastNativeGestureTime{0}; // guard against double-applying touch and native gestures
};
