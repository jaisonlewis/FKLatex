#include "FrameTool.h"
#include "../CanvasScene.h"
#include "../items/PageItem.h"
#include "../items/FrameItem.h"
#include "../../core/document/Document.h"
#include "../../core/document/Page.h"
#include "../../core/frames/TextFrame.h"
#include "../../core/frames/ImageFrame.h"
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsRectItem>
#include <QPen>
#include <QBrush>

namespace fklatex {

FrameTool::FrameTool(FrameType frameType, QObject* parent)
    : Tool(parent)
    , m_frameType(frameType)
{
}

Tool::Type FrameTool::type() const {
    switch (m_frameType) {
        case FrameType::Text: return Type::TextFrame;
        case FrameType::Image: return Type::ImageFrame;
    }
    return Type::TextFrame;
}

QString FrameTool::name() const {
    switch (m_frameType) {
        case FrameType::Text: return tr("Text Frame Tool");
        case FrameType::Image: return tr("Image Frame Tool");
    }
    return tr("Frame Tool");
}

QCursor FrameTool::cursor() const {
    return Qt::CrossCursor;
}

bool FrameTool::mousePressEvent(QGraphicsSceneMouseEvent* event) {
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
    m_drawing = true;
    m_currentRect = QRectF(m_startPoint, QSizeF(0, 0));

    return true;
}

bool FrameTool::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    if (!m_drawing) return false;

    QPointF currentPos = event->scenePos();
    m_currentRect = QRectF(m_startPoint, currentPos).normalized();

    // Update preview rectangle
    updatePreview();

    emit statusMessage(tr("Size: %1 x %2")
                       .arg(m_currentRect.width(), 0, 'f', 1)
                       .arg(m_currentRect.height(), 0, 'f', 1));

    return true;
}

bool FrameTool::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    if (!m_drawing || event->button() != Qt::LeftButton) {
        return false;
    }

    m_drawing = false;
    removePreview();

    // Minimum size check
    if (m_currentRect.width() < 20 || m_currentRect.height() < 20) {
        // Create default size frame
        m_currentRect.setSize(QSizeF(100, 100));
    }

    // Find which page the frame is on
    if (!m_scene || !m_scene->document()) {
        return true;
    }

    Document* doc = m_scene->document();
    Page* targetPage = nullptr;

    // Find page item at start position
    for (int i = 0; i < m_scene->pageItemCount(); ++i) {
        PageItem* pageItem = m_scene->pageItem(i);
        if (pageItem && pageItem->sceneBoundingRect().contains(m_startPoint)) {
            targetPage = doc->page(i);
            // Convert to page coordinates
            m_currentRect.translate(-pageItem->pos());
            break;
        }
    }

    if (!targetPage && doc->pageCount() > 0) {
        targetPage = doc->page(0);
    }

    if (!targetPage) {
        return true;
    }

    // Create the frame
    Frame* frame = nullptr;
    switch (m_frameType) {
        case FrameType::Text:
            frame = new TextFrame();
            break;
        case FrameType::Image:
            frame = new ImageFrame();
            break;
    }

    if (frame) {
        frame->setGeometry(m_currentRect);
        frame->setLayer(doc->activeLayer());
        targetPage->addFrame(frame);

        // Select the new frame
        m_scene->selectFrame(frame);
    }

    return true;
}

void FrameTool::deactivate() {
    removePreview();
    Tool::deactivate();
}

void FrameTool::updatePreview() {
    if (!m_scene) return;

    if (!m_previewItem) {
        m_previewItem = new QGraphicsRectItem();
        QPen pen(QColor(0, 120, 215), 1, Qt::DashLine);
        m_previewItem->setPen(pen);
        m_previewItem->setBrush(QBrush(QColor(0, 120, 215, 30)));
        m_previewItem->setZValue(10000);  // Above everything
        m_scene->addItem(m_previewItem);
    }

    m_previewItem->setRect(m_currentRect);
}

void FrameTool::removePreview() {
    if (m_previewItem && m_scene) {
        m_scene->removeItem(m_previewItem);
        delete m_previewItem;
        m_previewItem = nullptr;
    }
}

} // namespace fklatex
