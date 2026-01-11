#include "SelectionTool.h"
#include "../CanvasScene.h"
#include "../items/FrameItem.h"
#include "../../core/frames/Frame.h"
#include "../../core/document/Document.h"
#include "../../core/document/Page.h"
#include "../../commands/MoveCommand.h"
#include "../../commands/ResizeCommand.h"
#include <QGraphicsSceneMouseEvent>
#include <QKeyEvent>

namespace fklatex {

SelectionTool::SelectionTool(QObject* parent)
    : Tool(parent)
{
}

QCursor SelectionTool::cursor() const {
    return Qt::ArrowCursor;
}

SelectionTool::Handle SelectionTool::handleAtPoint(FrameItem* item, const QPointF& scenePos) const {
    if (!item) return Handle::None;

    const double handleSize = 8;
    QRectF r = item->sceneBoundingRect();
    QPointF pos = scenePos;

    // Check corners first (they take priority)
    if (QRectF(r.topLeft() - QPointF(handleSize/2, handleSize/2),
               QSizeF(handleSize, handleSize)).contains(pos))
        return Handle::TopLeft;
    if (QRectF(r.topRight() - QPointF(handleSize/2, handleSize/2),
               QSizeF(handleSize, handleSize)).contains(pos))
        return Handle::TopRight;
    if (QRectF(r.bottomLeft() - QPointF(handleSize/2, handleSize/2),
               QSizeF(handleSize, handleSize)).contains(pos))
        return Handle::BottomLeft;
    if (QRectF(r.bottomRight() - QPointF(handleSize/2, handleSize/2),
               QSizeF(handleSize, handleSize)).contains(pos))
        return Handle::BottomRight;

    // Check edges
    if (QRectF(QPointF(r.center().x() - handleSize/2, r.top() - handleSize/2),
               QSizeF(handleSize, handleSize)).contains(pos))
        return Handle::Top;
    if (QRectF(QPointF(r.center().x() - handleSize/2, r.bottom() - handleSize/2),
               QSizeF(handleSize, handleSize)).contains(pos))
        return Handle::Bottom;
    if (QRectF(QPointF(r.left() - handleSize/2, r.center().y() - handleSize/2),
               QSizeF(handleSize, handleSize)).contains(pos))
        return Handle::Left;
    if (QRectF(QPointF(r.right() - handleSize/2, r.center().y() - handleSize/2),
               QSizeF(handleSize, handleSize)).contains(pos))
        return Handle::Right;

    return Handle::None;
}

QCursor SelectionTool::cursorForHandle(Handle handle) const {
    switch (handle) {
        case Handle::TopLeft:
        case Handle::BottomRight:
            return Qt::SizeFDiagCursor;
        case Handle::TopRight:
        case Handle::BottomLeft:
            return Qt::SizeBDiagCursor;
        case Handle::Top:
        case Handle::Bottom:
            return Qt::SizeVerCursor;
        case Handle::Left:
        case Handle::Right:
            return Qt::SizeHorCursor;
        default:
            return Qt::ArrowCursor;
    }
}

void SelectionTool::updateCursor(const QPointF& scenePos) {
    if (!m_scene) return;

    QList<FrameItem*> selected = m_scene->selectedFrameItems();
    for (FrameItem* item : selected) {
        Handle h = handleAtPoint(item, scenePos);
        if (h != Handle::None) {
            emit cursorChanged(cursorForHandle(h));
            return;
        }
    }

    emit cursorChanged(Qt::ArrowCursor);
}

bool SelectionTool::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    if (!m_scene || event->button() != Qt::LeftButton) {
        return false;
    }

    QPointF scenePos = event->scenePos();
    m_dragStart = scenePos;

    // Check if clicking on a resize handle of a selected item
    QList<FrameItem*> selected = m_scene->selectedFrameItems();
    for (FrameItem* item : selected) {
        Handle h = handleAtPoint(item, scenePos);
        if (h != Handle::None) {
            m_dragMode = DragMode::Resize;
            m_activeHandle = h;
            m_dragFrames.clear();
            m_originalGeometries.clear();
            for (FrameItem* sel : selected) {
                m_dragFrames.append(sel->frame());
                m_originalGeometries.append(sel->frame()->geometry());
            }
            return true;  // Block event, we handle resize
        }
    }

    // Let the scene handle normal selection and movement
    return false;
}

bool SelectionTool::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    if (!m_scene) return false;

    QPointF scenePos = event->scenePos();

    if (m_dragMode == DragMode::None) {
        updateCursor(scenePos);
        return false;
    }

    QPointF delta = scenePos - m_dragStart;

    if (m_dragMode == DragMode::Resize) {
        for (int i = 0; i < m_dragFrames.size(); ++i) {
            Frame* frame = m_dragFrames[i];
            QRectF orig = m_originalGeometries[i];
            QRectF newGeom = orig;

            switch (m_activeHandle) {
                case Handle::TopLeft:
                    newGeom.setTopLeft(orig.topLeft() + delta);
                    break;
                case Handle::Top:
                    newGeom.setTop(orig.top() + delta.y());
                    break;
                case Handle::TopRight:
                    newGeom.setTopRight(orig.topRight() + delta);
                    break;
                case Handle::Left:
                    newGeom.setLeft(orig.left() + delta.x());
                    break;
                case Handle::Right:
                    newGeom.setRight(orig.right() + delta.x());
                    break;
                case Handle::BottomLeft:
                    newGeom.setBottomLeft(orig.bottomLeft() + delta);
                    break;
                case Handle::Bottom:
                    newGeom.setBottom(orig.bottom() + delta.y());
                    break;
                case Handle::BottomRight:
                    newGeom.setBottomRight(orig.bottomRight() + delta);
                    break;
                default:
                    break;
            }

            // Normalize (ensure width/height are positive)
            newGeom = newGeom.normalized();

            // Minimum size
            if (newGeom.width() < 10) newGeom.setWidth(10);
            if (newGeom.height() < 10) newGeom.setHeight(10);

            frame->setGeometry(newGeom);
        }
        return true;
    }

    return false;
}

bool SelectionTool::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    Q_UNUSED(event)

    if (m_dragMode == DragMode::Move && !m_dragFrames.isEmpty() && m_scene && m_scene->document()) {
        // Create move undo command
        QList<QPointF> oldPositions;
        QList<QPointF> newPositions;
        for (int i = 0; i < m_dragFrames.size(); ++i) {
            Frame* frame = m_dragFrames[i];
            oldPositions.append(m_originalGeometries[i].topLeft());
            newPositions.append(frame->geometry().topLeft());
        }

        // Only create command if positions actually changed
        bool changed = false;
        for (int i = 0; i < oldPositions.size(); ++i) {
            if (oldPositions[i] != newPositions[i]) {
                changed = true;
                break;
            }
        }

        if (changed) {
            MoveCommand* cmd = new MoveCommand(m_dragFrames, oldPositions, newPositions);
            cmd->setText(tr("Move"));
            m_scene->document()->undoStack()->push(cmd);
        }
    }
    else if (m_dragMode == DragMode::Resize && !m_dragFrames.isEmpty() && m_scene && m_scene->document()) {
        // Create resize undo command
        QList<QRectF> newGeometries;
        for (Frame* frame : m_dragFrames) {
            newGeometries.append(frame->geometry());
        }

        // Only create command if geometries actually changed
        bool changed = false;
        for (int i = 0; i < m_originalGeometries.size(); ++i) {
            if (m_originalGeometries[i] != newGeometries[i]) {
                changed = true;
                break;
            }
        }

        if (changed) {
            ResizeCommand* cmd = new ResizeCommand(m_dragFrames, m_originalGeometries, newGeometries);
            cmd->setText(tr("Resize"));
            m_scene->document()->undoStack()->push(cmd);
        }
    }

    m_dragMode = DragMode::None;
    m_activeHandle = Handle::None;
    m_dragFrames.clear();
    m_originalGeometries.clear();

    return false;
}

bool SelectionTool::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) {
    // Let the event propagate to the item - the TextFrameItem will handle
    // entering edit mode when it receives the double-click
    // Returning false allows the event to pass through to QGraphicsScene
    // which will deliver it to the item under the cursor
    Q_UNUSED(event)
    return false;
}

bool SelectionTool::keyPressEvent(QKeyEvent* event) {
    if (!m_scene) return false;

    // Delete selected frames
    if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) {
        QList<Frame*> selected = m_scene->selectedFrames();
        for (Frame* frame : selected) {
            if (!frame->isLocked()) {
                Page* page = frame->page();
                if (page) {
                    page->removeFrame(frame);
                }
            }
        }
        return true;
    }

    // Arrow keys for nudging
    if (event->key() >= Qt::Key_Left && event->key() <= Qt::Key_Down) {
        double step = (event->modifiers() & Qt::ShiftModifier) ? 10 : 1;
        QPointF delta;

        switch (event->key()) {
            case Qt::Key_Left:  delta = QPointF(-step, 0); break;
            case Qt::Key_Right: delta = QPointF(step, 0); break;
            case Qt::Key_Up:    delta = QPointF(0, -step); break;
            case Qt::Key_Down:  delta = QPointF(0, step); break;
            default: break;
        }

        for (Frame* frame : m_scene->selectedFrames()) {
            if (!frame->isLocked()) {
                frame->setPosition(frame->position() + delta);
            }
        }
        return true;
    }

    return false;
}

} // namespace fklatex
