/*
 * SPDX-FileCopyrightText: 2026 GlowNote contributors
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include <QObject>
#include <QPoint>
#include <QPointF>
#include <QTouchEvent>

class ApplicationContext;
class Canvas;
class Controller;
class QPointingDevice;

// Integration tests for the two-finger touch gesture (pan + pinch zoom) in
// Controller: synthetic QTouchEvents are sent to the canvas the same way the
// platform delivers them, and the resulting viewport state is verified.
class TouchGestureTest : public QObject
{
    Q_OBJECT
public:
    explicit TouchGestureTest(QObject *parent = nullptr);
    ~TouchGestureTest() override = default;

private Q_SLOTS:
    void init();
    void cleanup();
    void testSingleFingerLeavesViewportAlone();
    void testTwoFingerPan();
    void testPinchZoomIn();
    void testPinchZoomOutReturnsToStart();
    void testPanTowardsOriginClamps();
    void testGestureStateResetsBetweenSequences();
    void testTouchEmulatedMouseSuppressedDuringGesture();
    void testRealMousePassesDuringGesture();

private:
    [[nodiscard]] QPointF toGlobal(const QPointF &localPos) const;
    [[nodiscard]] QList<QEventPoint> makeTouchPoints(const QList<QPointF> &localPositions,
                                                     QEventPoint::State state) const;
    bool sendTouch(QEvent::Type type, const QList<QPointF> &localPositions, QEventPoint::State state);

    ApplicationContext *m_context{nullptr};
    Controller *m_controller{nullptr};
    Canvas *m_canvas{nullptr};
    QPointingDevice *m_device{nullptr};
    QPoint m_canvasOrigin{}; // global position of the canvas top-left corner
    qreal m_baseZoom{1};
    QPointF m_baseOffset{};
};