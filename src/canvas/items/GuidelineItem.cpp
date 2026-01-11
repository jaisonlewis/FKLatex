#include "GuidelineItem.h"
#include <QPainter>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QCursor>

namespace fklatex {

GuidelineItem::GuidelineItem(Orientation orientation, double position, QGraphicsItem* parent)
    : QGraphicsLineItem(parent)
    , m_orientation(orientation)
    , m_position(position)
{
    setAcceptHoverEvents(true);
    setFlag(QGraphicsItem::ItemIsSelectable, true);

    QPen pen(QColor(0, 150, 255), 1, Qt::DashLine);
    setPen(pen);

    if (orientation == Horizontal) {
        setCursor(Qt::SplitVCursor);
    } else {
        setCursor(Qt::SplitHCursor);
    }
}

void GuidelineItem::setPosition(double pos) {
    m_position = pos;
    updateGeometry(m_sceneRect);
}

void GuidelineItem::updateGeometry(const QRectF& sceneRect) {
    m_sceneRect = sceneRect;

    if (m_orientation == Horizontal) {
        setLine(sceneRect.left() - 1000, m_position, sceneRect.right() + 1000, m_position);
    } else {
        setLine(m_position, sceneRect.top() - 1000, m_position, sceneRect.bottom() + 1000);
    }
}

void GuidelineItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
                          QWidget* widget) {
    Q_UNUSED(option)
    Q_UNUSED(widget)

    QPen guidePen;
    if (isSelected()) {
        guidePen = QPen(QColor(255, 100, 0), 2, Qt::SolidLine);
    } else if (m_hovered) {
        guidePen = QPen(QColor(0, 200, 255), 2, Qt::DashLine);
    } else {
        guidePen = QPen(QColor(0, 150, 255), 1, Qt::DashLine);
    }

    painter->setPen(guidePen);
    painter->drawLine(line());
}

void GuidelineItem::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        setSelected(true);
    }
    QGraphicsLineItem::mousePressEvent(event);
}

void GuidelineItem::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    if (m_dragging) {
        QPointF pos = event->scenePos();
        if (m_orientation == Horizontal) {
            setPosition(pos.y());
        } else {
            setPosition(pos.x());
        }
    }
    QGraphicsLineItem::mouseMoveEvent(event);
}

void GuidelineItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    if (m_dragging && event->button() == Qt::LeftButton) {
        m_dragging = false;

        // Check if dragged outside scene - delete if so
        QPointF pos = event->scenePos();
        if (!m_sceneRect.contains(pos)) {
            // Remove from scene and delete
            if (scene()) {
                scene()->removeItem(this);
                delete this;
                return;
            }
        }
    }
    QGraphicsLineItem::mouseReleaseEvent(event);
}

void GuidelineItem::hoverEnterEvent(QGraphicsSceneHoverEvent* event) {
    Q_UNUSED(event)
    m_hovered = true;
    update();
}

void GuidelineItem::hoverLeaveEvent(QGraphicsSceneHoverEvent* event) {
    Q_UNUSED(event)
    m_hovered = false;
    update();
}

} // namespace fklatex
