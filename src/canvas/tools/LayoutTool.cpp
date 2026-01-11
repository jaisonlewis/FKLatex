#include "LayoutTool.h"
#include "../CanvasScene.h"
#include "../items/PageItem.h"
#include "../items/FrameItem.h"
#include "../../core/document/Document.h"
#include "../../core/document/Page.h"
#include "../../core/frames/ColumnFrame.h"
#include "../../core/frames/BlockFrame.h"
#include <QGraphicsSceneMouseEvent>

namespace fklatex {

LayoutTool::LayoutTool(LayoutType layoutType, QObject* parent)
    : Tool(parent)
    , m_layoutType(layoutType)
    , m_blockTitle(tr("Block Title"))
{
}

QString LayoutTool::name() const {
    switch (m_layoutType) {
        case LayoutType::Columns:
            return tr("Columns Tool");
        case LayoutType::Block:
            return tr("Block Tool");
        case LayoutType::AlertBlock:
            return tr("Alert Block Tool");
        case LayoutType::ExampleBlock:
            return tr("Example Block Tool");
        default:
            return tr("Layout Tool");
    }
}

QCursor LayoutTool::cursor() const {
    return Qt::CrossCursor;
}

BlockFrame::BlockType LayoutTool::toBlockType() const {
    switch (m_layoutType) {
        case LayoutType::Block:
            return BlockFrame::BlockType::Normal;
        case LayoutType::AlertBlock:
            return BlockFrame::BlockType::Alert;
        case LayoutType::ExampleBlock:
            return BlockFrame::BlockType::Example;
        default:
            return BlockFrame::BlockType::Normal;
    }
}

bool LayoutTool::mousePressEvent(QGraphicsSceneMouseEvent* event) {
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

bool LayoutTool::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    if (!m_drawing) return false;

    QPointF currentPos = event->scenePos();
    m_currentRect = QRectF(m_startPoint, currentPos).normalized();

    emit statusMessage(tr("Size: %1 x %2")
                       .arg(m_currentRect.width(), 0, 'f', 1)
                       .arg(m_currentRect.height(), 0, 'f', 1));

    return true;
}

bool LayoutTool::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    if (!m_drawing || event->button() != Qt::LeftButton) {
        return false;
    }

    m_drawing = false;

    // Minimum size check
    if (m_currentRect.width() < 50 || m_currentRect.height() < 50) {
        // Create default size
        if (m_layoutType == LayoutType::Columns) {
            m_currentRect.setSize(QSizeF(400, 300));
        } else {
            m_currentRect.setSize(QSizeF(250, 150));
        }
    }

    // Find which page the layout is on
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

    // Create the appropriate frame
    Frame* frame = nullptr;

    if (m_layoutType == LayoutType::Columns) {
        ColumnFrame* colFrame = new ColumnFrame();
        colFrame->setGeometry(m_currentRect);
        colFrame->setColumnCount(m_columnCount);
        colFrame->setLayer(doc->activeLayer());
        frame = colFrame;
    } else {
        BlockFrame* blockFrame = new BlockFrame(toBlockType());
        blockFrame->setGeometry(m_currentRect);
        blockFrame->setTitle(m_blockTitle);
        blockFrame->setLayer(doc->activeLayer());
        frame = blockFrame;
    }

    if (frame) {
        targetPage->addFrame(frame);
        m_scene->selectFrame(frame);
    }

    return true;
}

} // namespace fklatex
