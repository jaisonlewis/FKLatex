#include "ShapeTool.h"
#include "../CanvasScene.h"
#include "../items/PageItem.h"
#include "../items/FrameItem.h"
#include "../../core/document/Document.h"
#include "../../core/document/Page.h"
#include "../../core/frames/ShapeFrame.h"
#include <QGraphicsSceneMouseEvent>

namespace fklatex {

ShapeTool::ShapeTool(ShapeFrame::ShapeType shapeType, QObject* parent)
    : Tool(parent)
    , m_shapeType(shapeType)
{
}

Tool::Type ShapeTool::type() const {
    switch (m_shapeType) {
        case ShapeFrame::ShapeType::Rectangle: return Type::ShapeRect;
        case ShapeFrame::ShapeType::Ellipse: return Type::ShapeEllipse;
        case ShapeFrame::ShapeType::Line: return Type::ShapeLine;
        case ShapeFrame::ShapeType::Polygon: return Type::ShapeRect;  // No polygon type, use rect
        default: return Type::ShapeRect;
    }
}

QString ShapeTool::name() const {
    switch (m_shapeType) {
        case ShapeFrame::ShapeType::Rectangle: return tr("Rectangle Tool");
        case ShapeFrame::ShapeType::Ellipse: return tr("Oval Tool");
        case ShapeFrame::ShapeType::Line: return tr("Line Tool");
        case ShapeFrame::ShapeType::Polygon: return tr("Polygon Tool");
        default: return tr("Shape Tool");
    }
}

QCursor ShapeTool::cursor() const {
    return Qt::CrossCursor;
}

bool ShapeTool::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    if (!m_scene || event->button() != Qt::LeftButton) {
        return false;
    }

    // Check if clicking on an existing frame - if so, select it instead of creating new
    QGraphicsItem* itemAtPos = m_scene->itemAt(event->scenePos(), QTransform());
    if (itemAtPos) {
        // Check if it's a frame item (not a page item)
        FrameItem* frameItem = dynamic_cast<FrameItem*>(itemAtPos);
        if (!frameItem) {
            // Maybe clicked on a child item, check parent
            frameItem = dynamic_cast<FrameItem*>(itemAtPos->parentItem());
        }
        if (frameItem && frameItem->frame()) {
            // Select the existing frame instead of creating new
            m_scene->selectFrame(frameItem->frame());
            m_drawing = false;
            return true;
        }
    }

    m_startPoint = event->scenePos();
    m_lineEndPoint = m_startPoint;  // Initialize end point
    m_drawing = true;
    m_currentRect = QRectF(m_startPoint, QSizeF(0, 0));

    return true;
}

bool ShapeTool::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    if (!m_drawing) return false;

    QPointF currentPos = event->scenePos();

    // Handle constrain proportions (Shift key or tool setting)
    bool constrain = m_constrainProportions || (event->modifiers() & Qt::ShiftModifier);

    if (constrain && m_shapeType != ShapeFrame::ShapeType::Line) {
        // Make width and height equal (square/circle)
        double dx = currentPos.x() - m_startPoint.x();
        double dy = currentPos.y() - m_startPoint.y();
        double size = qMax(qAbs(dx), qAbs(dy));

        // Preserve direction
        double signX = (dx >= 0) ? 1 : -1;
        double signY = (dy >= 0) ? 1 : -1;

        currentPos = QPointF(m_startPoint.x() + size * signX,
                            m_startPoint.y() + size * signY);
    }

    // Handle angle constraint for lines
    if (m_shapeType == ShapeFrame::ShapeType::Line) {
        bool angleConstrain = m_constrainAngle || (event->modifiers() & Qt::ShiftModifier);
        if (angleConstrain) {
            // Snap to 45-degree increments (0, 45, 90, 135, 180, etc.)
            double dx = currentPos.x() - m_startPoint.x();
            double dy = currentPos.y() - m_startPoint.y();
            double length = std::sqrt(dx * dx + dy * dy);
            double angle = std::atan2(dy, dx);

            // Snap to nearest 45 degrees for easier horizontal/vertical/diagonal lines
            const double snapAngle = M_PI / 4.0;  // 45 degrees in radians
            angle = std::round(angle / snapAngle) * snapAngle;

            currentPos = QPointF(m_startPoint.x() + length * std::cos(angle),
                                m_startPoint.y() + length * std::sin(angle));
        }

        // Store line endpoints (don't normalize for lines)
        m_lineEndPoint = currentPos;
        m_currentRect = QRectF(m_startPoint, currentPos).normalized();
    } else {
        m_currentRect = QRectF(m_startPoint, currentPos).normalized();
    }

    emit statusMessage(tr("Size: %1 x %2")
                       .arg(m_currentRect.width(), 0, 'f', 1)
                       .arg(m_currentRect.height(), 0, 'f', 1));

    return true;
}

bool ShapeTool::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    if (!m_drawing || event->button() != Qt::LeftButton) {
        return false;
    }

    m_drawing = false;

    // Minimum size check (different for lines vs shapes)
    if (m_shapeType == ShapeFrame::ShapeType::Line) {
        // For lines, check the length (diagonal) not width/height
        double length = std::sqrt(m_currentRect.width() * m_currentRect.width() +
                                  m_currentRect.height() * m_currentRect.height());
        if (length < 10) {
            // Create a default 100pt horizontal line
            m_currentRect.setSize(QSizeF(100, 1));
        } else {
            // Ensure minimum dimensions for the bounding box
            // but allow one dimension to be very small for horizontal/vertical lines
            if (m_currentRect.width() < 1) m_currentRect.setWidth(1);
            if (m_currentRect.height() < 1) m_currentRect.setHeight(1);
        }
    } else {
        // For other shapes, require minimum 10x10
        if (m_currentRect.width() < 10 || m_currentRect.height() < 10) {
            m_currentRect.setSize(QSizeF(100, 100));
        }
    }

    // Find which page the shape is on
    if (!m_scene || !m_scene->document()) {
        return true;
    }

    Document* doc = m_scene->document();
    Page* targetPage = nullptr;

    // Find page item at start position
    QPointF pageOffset;
    for (int i = 0; i < m_scene->pageItemCount(); ++i) {
        PageItem* pageItem = m_scene->pageItem(i);
        if (pageItem && pageItem->sceneBoundingRect().contains(m_startPoint)) {
            targetPage = doc->page(i);
            pageOffset = pageItem->pos();
            // Convert to page coordinates
            m_currentRect.translate(-pageOffset);
            break;
        }
    }

    if (!targetPage && doc->pageCount() > 0) {
        targetPage = doc->page(0);
    }

    if (!targetPage) {
        return true;
    }

    // Create the shape frame
    ShapeFrame* frame = new ShapeFrame(m_shapeType);
    frame->setGeometry(m_currentRect);
    frame->setLayer(doc->activeLayer());

    // Lines now use frame geometry (top-left to bottom-right) by default
    // No need to set explicit line points unless we want non-diagonal lines

    // Set default stroke
    Stroke stroke;
    stroke.width = 1;
    stroke.color = Qt::black;
    stroke.style = Qt::SolidLine;
    frame->setStroke(stroke);

    // Set default fill (solid white for shapes, none for lines)
    Fill fill;
    if (m_shapeType == ShapeFrame::ShapeType::Line) {
        fill.type = Fill::Type::None;
        fill.color = Qt::transparent;
    } else {
        fill.type = Fill::Type::Solid;
        fill.color = Qt::white;
    }
    frame->setFill(fill);

    // Apply tool-specific properties
    if (m_shapeType == ShapeFrame::ShapeType::Rectangle) {
        frame->setCornerRadius(m_cornerRadius);
    }
    else if (m_shapeType == ShapeFrame::ShapeType::Polygon) {
        frame->setPolygonSides(m_polygonSides);
        frame->setStarPolygon(m_starPolygon);
        frame->setStarInnerRadius(m_starInnerRadius);
    }

    targetPage->addFrame(frame);

    // Select the new frame
    m_scene->selectFrame(frame);

    return true;
}

} // namespace fklatex
