#include "FrameItem.h"
#include "../CanvasScene.h"
#include "../../core/frames/Frame.h"
#include "../../core/geometry/Units.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QGraphicsSceneMouseEvent>
#include <QCursor>

namespace fklatex {

FrameItem::FrameItem(Frame* frame, QGraphicsItem* parent)
    : QGraphicsRectItem(parent)
    , m_frame(frame)
{
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
    setFlag(QGraphicsItem::ItemIsFocusable, true);

    setAcceptHoverEvents(true);
    setCursor(Qt::ArrowCursor);

    updateFromFrame();
}

void FrameItem::updateFromFrame() {
    if (!m_frame) return;

    // Set position relative to page
    QRectF geom = m_frame->geometry();
    setPos(geom.topLeft());
    setRect(0, 0, geom.width(), geom.height());
    setRotation(m_frame->rotation());

    update();
}

void FrameItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
                      QWidget* widget) {
    Q_UNUSED(widget)

    QRectF contentRect = rect();

    // Save current painter state
    painter->save();

    // Draw drop shadow first (behind everything)
    DropShadow shadow = m_frame->dropShadow();
    if (shadow.isVisible()) {
        painter->save();
        painter->setPen(Qt::NoPen);
        painter->setBrush(shadow.color);

        // Draw shadow rectangle offset from content
        QRectF shadowRect = contentRect.translated(shadow.offsetX, shadow.offsetY);

        // For a blurred effect, we draw multiple semi-transparent rectangles
        if (shadow.blur > 0) {
            int blurSteps = qMin(static_cast<int>(shadow.blur / 2), 8);
            for (int i = blurSteps; i >= 0; --i) {
                double expand = i * shadow.blur / blurSteps / 2;
                QColor blurColor = shadow.color;
                blurColor.setAlphaF(shadow.color.alphaF() / (blurSteps + 1));
                painter->setBrush(blurColor);
                painter->drawRect(shadowRect.adjusted(-expand, -expand, expand, expand));
            }
        } else {
            painter->drawRect(shadowRect);
        }
        painter->restore();
    }

    // Apply opacity
    painter->setOpacity(m_frame->opacity());

    // Draw fill
    if (m_frame->fill().isVisible()) {
        painter->setBrush(m_frame->fill().color);
        painter->setPen(Qt::NoPen);
        painter->drawRect(contentRect);
    }

    // Draw content (overridden in subclasses)
    paintContent(painter, contentRect);

    // Draw stroke
    if (m_frame->stroke().isVisible()) {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(m_frame->stroke().color, m_frame->stroke().width,
                             m_frame->stroke().style));
        painter->drawRect(contentRect);
    }

    // Restore painter state for selection visuals (always fully opaque)
    painter->restore();

    // Draw selection
    if (option->state & QStyle::State_Selected) {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(Qt::blue, 1, Qt::SolidLine));
        painter->drawRect(contentRect);

        paintSelectionHandles(painter);
    } else {
        // Draw frame border when not selected
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(QColor(150, 150, 150), 0, Qt::DotLine));
        painter->drawRect(contentRect);
    }
}

void FrameItem::paintContent(QPainter* painter, const QRectF& rect) {
    Q_UNUSED(painter)
    Q_UNUSED(rect)
    // Base implementation does nothing
    // Subclasses override this to draw content
}

void FrameItem::paintSelectionHandles(QPainter* painter) {
    const double handleSize = 6;
    QRectF r = rect();

    painter->setBrush(Qt::white);
    painter->setPen(QPen(Qt::blue, 1));

    // Corner handles
    QList<QPointF> handles = {
        r.topLeft(),
        r.topRight(),
        r.bottomLeft(),
        r.bottomRight(),
        QPointF(r.center().x(), r.top()),     // Top center
        QPointF(r.center().x(), r.bottom()),  // Bottom center
        QPointF(r.left(), r.center().y()),    // Left center
        QPointF(r.right(), r.center().y())    // Right center
    };

    for (const QPointF& pos : handles) {
        QRectF handleRect(pos.x() - handleSize/2, pos.y() - handleSize/2,
                          handleSize, handleSize);
        painter->drawRect(handleRect);
    }
}

QVariant FrameItem::itemChange(GraphicsItemChange change, const QVariant& value) {
    if (change == ItemPositionHasChanged && m_frame) {
        // Sync position back to frame when moved via Qt's drag
        QPointF newPos = value.toPointF();
        // Block signal to prevent infinite loop
        m_frame->blockSignals(true);
        m_frame->setPosition(newPos);
        m_frame->blockSignals(false);
    }
    if (change == ItemSelectedHasChanged && scene()) {
        // Notify scene of selection change
        if (auto* canvasScene = qobject_cast<CanvasScene*>(scene())) {
            emit canvasScene->selectionChanged();
        }
    }
    return QGraphicsRectItem::itemChange(change, value);
}

void FrameItem::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        if (m_frame->isLocked()) {
            event->ignore();
            return;
        }
        // Ensure we get selected
        setSelected(true);
        setFocus();
    }
    QGraphicsRectItem::mousePressEvent(event);
}

void FrameItem::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    QGraphicsRectItem::mouseMoveEvent(event);
}

void FrameItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    QGraphicsRectItem::mouseReleaseEvent(event);
    // Emit document modified after move
    if (m_frame) {
        emit m_frame->contentChanged();
    }
}

} // namespace fklatex
