/*
 * SPDX-FileCopyrightText: 2026 GlowNote contributors
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "touchgesturetest.hpp"

#include "canvas/canvas.hpp"
#include "context/applicationcontext.hpp"
#include "context/renderingcontext.hpp"
#include "context/spatialcontext.hpp"
#include "controller/controller.hpp"

#include <QApplication>
#include <QMouseEvent>
#include <QPointingDevice>
#include <QTest>

using namespace Qt::Literals::StringLiterals;

QTEST_MAIN(TouchGestureTest)

TouchGestureTest::TouchGestureTest(QObject *parent)
    : QObject{parent}
{
}

void TouchGestureTest::init()
{
    m_context = new ApplicationContext{nullptr};
    m_canvas = m_context->renderingContext()->canvas();
    // Canvas hides QWidget::resize with its own backing-store resize(): call
    // the base class explicitly to set the widget size.
    m_canvas->QWidget::resize(800, 600);
    m_canvas->show();
    QApplication::processEvents();
    m_canvasOrigin = m_canvas->mapToGlobal(QPoint{0, 0});

    m_device = new QPointingDevice{u"touchgesturetest"_s,
                                   42,
                                   QInputDevice::DeviceType::TouchScreen,
                                   QPointingDevice::PointerType::Finger,
                                   QInputDevice::Capabilities{},
                                   2,
                                   0,
                                   QString{},
                                   QPointingDeviceUniqueId{},
                                   this};

    m_controller = new Controller{m_context};

    m_baseZoom = m_context->renderingContext()->zoomFactor();
    m_baseOffset = m_context->spatialContext()->offsetPos();
}

void TouchGestureTest::cleanup()
{
    delete m_controller;
    m_controller = nullptr;
    delete m_context;
    m_context = nullptr;
    m_canvas = nullptr;
}

QPointF TouchGestureTest::toGlobal(const QPointF &localPos) const
{
    return m_canvasOrigin + localPos.toPoint();
}

QList<QEventPoint> TouchGestureTest::makeTouchPoints(const QList<QPointF> &localPositions,
                                                     QEventPoint::State state) const
{
    QList<QEventPoint> points;
    points.reserve(localPositions.size());
    for (qsizetype i = 0; i < localPositions.size(); ++i) {
        points.append(QEventPoint{static_cast<int>(i + 1), state, QPointF{}, toGlobal(localPositions.at(i))});
    }
    return points;
}

bool TouchGestureTest::sendTouch(QEvent::Type type, const QList<QPointF> &localPositions, QEventPoint::State state)
{
    QTouchEvent event{type, m_device, Qt::NoModifier, makeTouchPoints(localPositions, state)};
    // The events are sent to qApp instead of the canvas: application event
    // filters run for every receiver (see QCoreApplicationPrivate::
    // notify_helper), and a non-widget receiver avoids the platform-window
    // forwarding path in QApplication::notify, which only applies to real
    // QWindows and would swallow synthesized non-spontaneous events.
    return QApplication::sendEvent(qApp, &event);
}

void TouchGestureTest::testSingleFingerLeavesViewportAlone()
{
    // A single finger must not trigger the gesture: it is ordinary input.
    sendTouch(QEvent::TouchBegin, {QPointF{200, 300}}, QEventPoint::State::Pressed);
    sendTouch(QEvent::TouchUpdate, {QPointF{260, 340}}, QEventPoint::State::Updated);
    sendTouch(QEvent::TouchEnd, {QPointF{260, 340}}, QEventPoint::State::Released);

    QCOMPARE(m_context->renderingContext()->zoomFactor(), m_baseZoom);
    QCOMPARE(m_context->spatialContext()->offsetPos(), m_baseOffset);
}

void TouchGestureTest::testTwoFingerPan()
{
    const QPointF p1{250, 250};
    const QPointF p2{450, 250}; // distance 200, midpoint (350, 250)

    // First frame: the fingers are only anchored, no motion is applied yet.
    sendTouch(QEvent::TouchBegin, {p1, p2}, QEventPoint::State::Pressed);
    QCOMPARE(m_context->spatialContext()->offsetPos(), m_baseOffset);
    QCOMPARE(m_context->renderingContext()->zoomFactor(), m_baseZoom);

    // Second frame: both fingers move 50px to the left -> the viewport pans.
    sendTouch(QEvent::TouchUpdate, {p1 - QPointF{50, 0}, p2 - QPointF{50, 0}}, QEventPoint::State::Updated);

    // Third frame: both fingers lift -> the gesture result is committed.
    sendTouch(QEvent::TouchEnd, {p1 - QPointF{50, 0}, p2 - QPointF{50, 0}}, QEventPoint::State::Released);

    // The offset moves opposite to the midpoint movement, divided by zoom.
    const QPointF expectedOffset{m_baseOffset + QPointF{50, 0} / m_baseZoom};
    QCOMPARE(m_context->spatialContext()->offsetPos(), expectedOffset);
    QCOMPARE(m_context->renderingContext()->zoomFactor(), m_baseZoom);

    // The world point that was under the initial midpoint is now under the
    // final midpoint (a pure pan keeps the grabbed content under the fingers).
    const QPointF worldUnderMid1{QPointF{350, 250} / m_baseZoom + m_baseOffset};
    const QPointF viewAfter{(worldUnderMid1 - m_context->spatialContext()->offsetPos())
                            * m_context->renderingContext()->zoomFactor()};
    QCOMPARE(viewAfter, (QPointF{300, 250}));
}

void TouchGestureTest::testPinchZoomIn()
{
    const QPointF mid{400, 300};

    sendTouch(QEvent::TouchBegin, {QPointF{300, 300}, QPointF{500, 300}}, QEventPoint::State::Pressed);
    // Fingers move apart: distance 200 -> 400 around a fixed midpoint.
    sendTouch(QEvent::TouchUpdate, {mid - QPointF{200, 0}, mid + QPointF{200, 0}}, QEventPoint::State::Updated);
    sendTouch(QEvent::TouchEnd, {mid - QPointF{200, 0}, mid + QPointF{200, 0}}, QEventPoint::State::Released);

    QVERIFY(m_baseZoom * 2 < 30); // the expected zoom stays within the limits
    const qreal expectedZoom{m_baseZoom * 2};
    QCOMPARE(m_context->renderingContext()->zoomFactor(), expectedZoom);

    // The world point under the (fixed) midpoint stays under the midpoint.
    const QPointF worldUnderMid{mid / m_baseZoom + m_baseOffset};
    const QPointF expectedOffset{worldUnderMid - mid / expectedZoom};
    QCOMPARE(m_context->spatialContext()->offsetPos(), expectedOffset);
}

void TouchGestureTest::testPinchZoomOutReturnsToStart()
{
    // Zoom in (fingers apart) ...
    sendTouch(QEvent::TouchBegin, {QPointF{300, 300}, QPointF{500, 300}}, QEventPoint::State::Pressed);
    sendTouch(QEvent::TouchUpdate, {QPointF{200, 300}, QPointF{600, 300}}, QEventPoint::State::Updated);
    sendTouch(QEvent::TouchEnd, {QPointF{200, 300}, QPointF{600, 300}}, QEventPoint::State::Released);
    QCOMPARE(m_context->renderingContext()->zoomFactor(), m_baseZoom * 2);

    // ... then zoom out by the same ratio: the viewport must end up exactly
    // where it started.
    sendTouch(QEvent::TouchBegin, {QPointF{200, 300}, QPointF{600, 300}}, QEventPoint::State::Pressed);
    sendTouch(QEvent::TouchUpdate, {QPointF{300, 300}, QPointF{500, 300}}, QEventPoint::State::Updated);
    sendTouch(QEvent::TouchEnd, {QPointF{300, 300}, QPointF{500, 300}}, QEventPoint::State::Released);

    QCOMPARE(m_context->renderingContext()->zoomFactor(), m_baseZoom);
    QCOMPARE(m_context->spatialContext()->offsetPos(), m_baseOffset);
}

void TouchGestureTest::testPanTowardsOriginClamps()
{
    // The page anchors the world origin at the viewport's top-left corner, so
    // the offset can never go negative: panning right from the origin keeps
    // the viewport clamped (consistent with Page::setOffsetPos).
    const QPointF p1{250, 250};
    const QPointF p2{450, 250};

    sendTouch(QEvent::TouchBegin, {p1, p2}, QEventPoint::State::Pressed);
    sendTouch(QEvent::TouchUpdate, {p1 + QPointF{50, 0}, p2 + QPointF{50, 0}}, QEventPoint::State::Updated);
    sendTouch(QEvent::TouchEnd, {p1 + QPointF{50, 0}, p2 + QPointF{50, 0}}, QEventPoint::State::Released);

    const QPointF expected{qMax(qreal{0}, m_baseOffset.x() - 50 / m_baseZoom),
                           qMax(qreal{0}, m_baseOffset.y())};
    QCOMPARE(m_context->spatialContext()->offsetPos(), expected);
    QCOMPARE(m_context->renderingContext()->zoomFactor(), m_baseZoom);
}

void TouchGestureTest::testGestureStateResetsBetweenSequences()
{
    // First sequence: pan left.
    sendTouch(QEvent::TouchBegin, {QPointF{250, 250}, QPointF{450, 250}}, QEventPoint::State::Pressed);
    sendTouch(QEvent::TouchUpdate, {QPointF{200, 250}, QPointF{400, 250}}, QEventPoint::State::Updated);
    sendTouch(QEvent::TouchEnd, {QPointF{200, 250}, QPointF{400, 250}}, QEventPoint::State::Released);
    const QPointF offsetAfterFirst{m_context->spatialContext()->offsetPos()};
    QVERIFY(offsetAfterFirst != m_baseOffset);

    // Second sequence: the gesture state (anchors, snapshot, ...) must have
    // been reset, so panning left again works from the new state.
    sendTouch(QEvent::TouchBegin, {QPointF{250, 250}, QPointF{450, 250}}, QEventPoint::State::Pressed);
    sendTouch(QEvent::TouchUpdate, {QPointF{200, 250}, QPointF{400, 250}}, QEventPoint::State::Updated);
    sendTouch(QEvent::TouchEnd, {QPointF{200, 250}, QPointF{400, 250}}, QEventPoint::State::Released);

    QCOMPARE(m_context->spatialContext()->offsetPos(),
             (offsetAfterFirst + QPointF{50, 0} / m_context->renderingContext()->zoomFactor()));
}

void TouchGestureTest::testTouchEmulatedMouseSuppressedDuringGesture()
{
    // Start a two-finger gesture.
    sendTouch(QEvent::TouchBegin, {QPointF{250, 250}, QPointF{450, 250}}, QEventPoint::State::Pressed);

    const QPointF localPos{300, 300};
    const QPointF globalPos{toGlobal(localPos)};

    // Mouse events emulated from touch (Windows system synthesis and Qt
    // synthesis) are dropped while the gesture runs, so the first finger does
    // not keep drawing/panning meanwhile.
    QMouseEvent systemMouse{QEvent::MouseMove, localPos, localPos, globalPos,
                            Qt::NoButton, Qt::NoButton, Qt::NoModifier,
                            Qt::MouseEventSynthesizedBySystem};
    QVERIFY(QApplication::sendEvent(qApp, &systemMouse));

    QMouseEvent qtMouse{QEvent::MouseMove, localPos, localPos, globalPos,
                        Qt::NoButton, Qt::NoButton, Qt::NoModifier,
                        Qt::MouseEventSynthesizedByQt};
    QVERIFY(QApplication::sendEvent(qApp, &qtMouse));

    // End the gesture ...
    sendTouch(QEvent::TouchEnd, {QPointF{250, 250}, QPointF{450, 250}}, QEventPoint::State::Released);

    // ... and emulated mouse events are delivered again afterwards.
    QMouseEvent afterMouse{QEvent::MouseMove, localPos, localPos, globalPos,
                           Qt::NoButton, Qt::NoButton, Qt::NoModifier,
                           Qt::MouseEventSynthesizedBySystem};
    QVERIFY(!QApplication::sendEvent(qApp, &afterMouse));
}

void TouchGestureTest::testRealMousePassesDuringGesture()
{
    sendTouch(QEvent::TouchBegin, {QPointF{250, 250}, QPointF{450, 250}}, QEventPoint::State::Pressed);

    // Real mouse input is never suppressed by the gesture.
    const QPointF localPos{300, 300};
    QMouseEvent realMouse{QEvent::MouseMove, localPos, localPos, toGlobal(localPos),
                          Qt::NoButton, Qt::NoButton, Qt::NoModifier,
                          Qt::MouseEventNotSynthesized};
    QVERIFY(!QApplication::sendEvent(qApp, &realMouse));

    sendTouch(QEvent::TouchEnd, {QPointF{250, 250}, QPointF{450, 250}}, QEventPoint::State::Released);
}

#include "moc_touchgesturetest.cpp"
