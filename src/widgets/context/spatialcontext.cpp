// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "spatialcontext.hpp"

#include <QTimer>
#include <memory>

#include "applicationcontext.hpp"
#include "command/commandhistory.hpp"
#include "coordinatetransformer.hpp"
#include "context/renderingcontext.hpp"
#include "data-structures/quadtree.hpp"
#include "glownote_debug.h"
#include "page/page.hpp"
#include "page/pagemanager.hpp"

SpatialContext::SpatialContext(ApplicationContext *context)
    : QObject{context}
    , m_applicationContext{context}
{
    m_coordinateTransformer = std::make_unique<CoordinateTransformer>(m_applicationContext);

    m_scrollTimer = new QTimer(this);
    m_scrollTimer->setInterval(16); // ~60 fps easing ticks
    connect(m_scrollTimer, &QTimer::timeout, this, &SpatialContext::slotSmoothScrollStep);
}

SpatialContext::~SpatialContext()
{
    qCDebug(GLOWNOTE_LOG) << "Object deleted: SpatialContext";
}

Page *SpatialContext::currentPage() const
{
    Page *page{m_applicationContext->pageManager()->currentPageObject()};
    Q_ASSERT(page);
    return page;
}

QuadTree &SpatialContext::quadtree() const
{
    return currentPage()->quadtree();
}

CoordinateTransformer &SpatialContext::coordinateTransformer() const
{
    return *m_coordinateTransformer;
}

CommandHistory *SpatialContext::commandHistory() const
{
    return currentPage()->commandHistory();
}

const QPointF &SpatialContext::offsetPos() const
{
    return currentPage()->offsetPos();
}

void SpatialContext::setOffsetPos(const QPointF &pos)
{
    // A direct offset change (drag panning, zoom anchor, page load, ...)
    // takes over from any running wheel easing run.
    if (!m_applyingSmoothScroll) {
        stopSmoothScroll();
    }
    currentPage()->setOffsetPos(pos);
}

void SpatialContext::smoothScrollBy(const QPointF &delta)
{
    if (!m_scrollTimer->isActive()) {
        m_scrollTargetPos = offsetPos();
    }
    m_scrollTargetPos += delta;
    // The canvas is anchored at the origin and only extends right/downwards,
    // so the easing target must not overshoot into negative coordinates.
    m_scrollTargetPos.setX(qMax(qreal{0}, m_scrollTargetPos.x()));
    m_scrollTargetPos.setY(qMax(qreal{0}, m_scrollTargetPos.y()));
    m_scrollTimer->start();
}

void SpatialContext::slotSmoothScrollStep()
{
    constexpr qreal easingFactor{0.35};
    constexpr qreal snapThreshold{0.25}; // in px

    const QPointF current{offsetPos()};
    const QPointF deltaToTarget{m_scrollTargetPos - current};
    const bool converged{qAbs(deltaToTarget.x()) < snapThreshold && qAbs(deltaToTarget.y()) < snapThreshold};

    m_applyingSmoothScroll = true;
    if (converged) {
        setOffsetPos(m_scrollTargetPos);
        m_applyingSmoothScroll = false;
        m_scrollTimer->stop();
    } else {
        setOffsetPos(current + deltaToTarget * easingFactor);
        m_applyingSmoothScroll = false;
    }

    m_applicationContext->renderingContext()->markForRender();
    m_applicationContext->renderingContext()->markForUpdate();
}

void SpatialContext::stopSmoothScroll()
{
    if (m_scrollTimer->isActive()) {
        m_scrollTimer->stop();
    }
}

void SpatialContext::updateCommandHistoryConnections()
{
    for (const auto &connection : std::as_const(m_commandHistoryConnections)) {
        disconnect(connection);
    }
    m_commandHistoryConnections.clear();

    const Page *page{m_applicationContext->pageManager()->currentPageObject()};
    if (!page) {
        return;
    }
    const CommandHistory *commandHistory{page->commandHistory()};
    m_commandHistoryConnections = {
        connect(commandHistory, &CommandHistory::undoRedoChanged, this, &SpatialContext::undoRedoChanged),
        connect(commandHistory, &CommandHistory::redoTextChanged, this, &SpatialContext::redoTextChanged),
        connect(commandHistory, &CommandHistory::undoTextChanged, this, &SpatialContext::undoTextChanged),
    };
    Q_EMIT commandHistoryChanged();
}

void SpatialContext::reset()
{
    quadtree().clear();
    commandHistory()->clear();
    setOffsetPos(QPointF{0, 0});
}

#include "moc_spatialcontext.cpp"
