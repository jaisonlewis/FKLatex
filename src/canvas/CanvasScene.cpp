#include "CanvasScene.h"
#include "items/PageItem.h"
#include "items/FrameItem.h"
#include "items/TextFrameItem.h"
#include "items/ImageFrameItem.h"
#include "items/ShapeFrameItem.h"
#include "items/ColumnFrameItem.h"
#include "items/BlockFrameItem.h"
#include "items/GuidelineItem.h"
#include "tools/Tool.h"
#include "../core/document/Document.h"
#include "../core/document/Page.h"
#include "../core/frames/Frame.h"
#include "../core/frames/TextFrame.h"
#include "../core/frames/ImageFrame.h"
#include "../core/frames/ShapeFrame.h"
#include "../core/frames/ColumnFrame.h"
#include "../core/frames/BlockFrame.h"
#include <QGraphicsSceneMouseEvent>
#include <QKeyEvent>
#include <QPainter>
#include <QtMath>

namespace fklatex {

CanvasScene::CanvasScene(QObject* parent)
    : QGraphicsScene(parent)
{
    setBackgroundBrush(QColor(80, 80, 80));
}

CanvasScene::~CanvasScene() {
    disconnectDocument();
}

void CanvasScene::setDocument(Document* document) {
    if (m_document == document) return;

    disconnectDocument();
    m_document = document;
    connectDocument();
    rebuildScene();
}

void CanvasScene::connectDocument() {
    if (!m_document) return;

    connect(m_document, &Document::pageAdded, this, &CanvasScene::onPageAdded);
    connect(m_document, &Document::pageRemoved, this, &CanvasScene::onPageRemoved);
}

void CanvasScene::disconnectDocument() {
    if (!m_document) return;

    disconnect(m_document, nullptr, this, nullptr);
    m_document = nullptr;
}

void CanvasScene::rebuildScene() {
    clear();
    m_pageItems.clear();
    m_frameItemMap.clear();

    if (!m_document) {
        return;
    }

    double yOffset = m_pageSpacing;

    for (int i = 0; i < m_document->pageCount(); ++i) {
        Page* page = m_document->page(i);
        PageItem* pageItem = createPageItem(page, i);

        // Position page
        QSizeF pageSize = page->pageSize();
        double xOffset = m_pageSpacing;
        pageItem->setPos(xOffset, yOffset);

        addItem(pageItem);
        m_pageItems.append(pageItem);

        // Create frame items for this page
        for (Frame* frame : page->frames()) {
            FrameItem* frameItem = createFrameItem(frame, pageItem);
            if (frameItem) {
                m_frameItemMap[frame] = frameItem;
            }
        }

        // Connect page signals
        connect(page, &Page::frameAdded, this, &CanvasScene::onFrameAdded);
        connect(page, &Page::frameRemoved, this, &CanvasScene::onFrameRemoved);

        yOffset += pageSize.height() + m_pageSpacing;
    }

    updateSceneRect();
}

PageItem* CanvasScene::createPageItem(Page* page, int index) {
    Q_UNUSED(index)
    PageItem* item = new PageItem(page);
    return item;
}

FrameItem* CanvasScene::createFrameItem(Frame* frame, PageItem* pageItem) {
    FrameItem* item = nullptr;

    if (auto* textFrame = qobject_cast<TextFrame*>(frame)) {
        item = new TextFrameItem(textFrame, pageItem);
    } else if (auto* imageFrame = qobject_cast<ImageFrame*>(frame)) {
        item = new ImageFrameItem(imageFrame, pageItem);
    } else if (auto* shapeFrame = qobject_cast<ShapeFrame*>(frame)) {
        item = new ShapeFrameItem(shapeFrame, pageItem);
    } else if (auto* columnFrame = qobject_cast<ColumnFrame*>(frame)) {
        item = new ColumnFrameItem(columnFrame, pageItem);
    } else if (auto* blockFrame = qobject_cast<BlockFrame*>(frame)) {
        item = new BlockFrameItem(blockFrame, pageItem);
    } else {
        item = new FrameItem(frame, pageItem);
    }

    if (item) {
        connect(frame, &Frame::geometryChanged, this, &CanvasScene::onFrameChanged);
        connect(frame, &Frame::contentChanged, this, &CanvasScene::onFrameChanged);
    }

    return item;
}

void CanvasScene::updateSceneRect() {
    if (m_pageItems.isEmpty()) {
        setSceneRect(0, 0, 800, 600);
        return;
    }

    QRectF bounds;
    for (PageItem* item : m_pageItems) {
        bounds = bounds.united(item->sceneBoundingRect());
    }

    // Add padding
    bounds.adjust(-m_pageSpacing, -m_pageSpacing, m_pageSpacing, m_pageSpacing);
    setSceneRect(bounds);
}

PageItem* CanvasScene::pageItem(int pageIndex) const {
    if (pageIndex >= 0 && pageIndex < m_pageItems.size()) {
        return m_pageItems.at(pageIndex);
    }
    return nullptr;
}

FrameItem* CanvasScene::frameItemForFrame(Frame* frame) const {
    return m_frameItemMap.value(frame, nullptr);
}

QList<FrameItem*> CanvasScene::selectedFrameItems() const {
    QList<FrameItem*> result;
    for (QGraphicsItem* item : selectedItems()) {
        if (auto* frameItem = dynamic_cast<FrameItem*>(item)) {
            result.append(frameItem);
        }
    }
    return result;
}

void CanvasScene::setCurrentTool(Tool* tool) {
    if (m_currentTool == tool) return;

    if (m_currentTool) {
        m_currentTool->deactivate();
    }

    m_currentTool = tool;

    if (m_currentTool) {
        m_currentTool->setScene(this);
        m_currentTool->activate();
    }

    emit toolChanged(m_currentTool);
}

void CanvasScene::selectFrame(Frame* frame, bool exclusive) {
    if (exclusive) {
        clearSelection();
    }

    if (FrameItem* item = frameItemForFrame(frame)) {
        item->setSelected(true);
    }

    emit selectionChanged();
}

void CanvasScene::selectFrames(const QList<Frame*>& frames) {
    clearSelection();

    for (Frame* frame : frames) {
        if (FrameItem* item = frameItemForFrame(frame)) {
            item->setSelected(true);
        }
    }

    emit selectionChanged();
}

void CanvasScene::deselectAll() {
    clearSelection();
    emit selectionChanged();
}

QList<Frame*> CanvasScene::selectedFrames() const {
    QList<Frame*> result;
    for (FrameItem* item : selectedFrameItems()) {
        result.append(item->frame());
    }
    return result;
}

void CanvasScene::setShowGuides(bool show) {
    if (m_showGuides != show) {
        m_showGuides = show;
        update();
        emit viewSettingsChanged();
    }
}

void CanvasScene::setShowMargins(bool show) {
    if (m_showMargins != show) {
        m_showMargins = show;
        for (PageItem* item : m_pageItems) {
            item->setShowMargins(show);
        }
        emit viewSettingsChanged();
    }
}

void CanvasScene::setShowBaseline(bool show) {
    if (m_showBaseline != show) {
        m_showBaseline = show;
        update();
        emit viewSettingsChanged();
    }
}

void CanvasScene::setSnapToGuides(bool snap) {
    m_snapToGuides = snap;
}

void CanvasScene::setSnapToGrid(bool snap) {
    m_snapToGrid = snap;
}

void CanvasScene::setGridSize(double size) {
    m_gridSize = size;
}

QPointF CanvasScene::snapPoint(const QPointF& point) const {
    if (!m_snapToGrid) {
        return point;
    }

    double x = qRound(point.x() / m_gridSize) * m_gridSize;
    double y = qRound(point.y() / m_gridSize) * m_gridSize;
    return QPointF(x, y);
}

void CanvasScene::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    if (m_currentTool && m_currentTool->mousePressEvent(event)) {
        return;
    }
    QGraphicsScene::mousePressEvent(event);
}

void CanvasScene::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    if (m_currentTool && m_currentTool->mouseMoveEvent(event)) {
        return;
    }
    QGraphicsScene::mouseMoveEvent(event);
}

void CanvasScene::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    if (m_currentTool && m_currentTool->mouseReleaseEvent(event)) {
        return;
    }
    QGraphicsScene::mouseReleaseEvent(event);
}

void CanvasScene::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) {
    if (m_currentTool && m_currentTool->mouseDoubleClickEvent(event)) {
        return;
    }
    QGraphicsScene::mouseDoubleClickEvent(event);
}

void CanvasScene::keyPressEvent(QKeyEvent* event) {
    if (m_currentTool && m_currentTool->keyPressEvent(event)) {
        return;
    }
    QGraphicsScene::keyPressEvent(event);
}

void CanvasScene::keyReleaseEvent(QKeyEvent* event) {
    if (m_currentTool && m_currentTool->keyReleaseEvent(event)) {
        return;
    }
    QGraphicsScene::keyReleaseEvent(event);
}

void CanvasScene::drawBackground(QPainter* painter, const QRectF& rect) {
    QGraphicsScene::drawBackground(painter, rect);

    // Draw grid if enabled
    if (m_snapToGrid && m_gridSize > 0) {
        painter->setPen(QPen(QColor(100, 100, 100), 0));

        double left = qFloor(rect.left() / m_gridSize) * m_gridSize;
        double top = qFloor(rect.top() / m_gridSize) * m_gridSize;

        for (double x = left; x <= rect.right(); x += m_gridSize) {
            painter->drawLine(QPointF(x, rect.top()), QPointF(x, rect.bottom()));
        }

        for (double y = top; y <= rect.bottom(); y += m_gridSize) {
            painter->drawLine(QPointF(rect.left(), y), QPointF(rect.right(), y));
        }
    }
}

void CanvasScene::onPageAdded(int index, Page* page) {
    Q_UNUSED(index)
    Q_UNUSED(page)
    rebuildScene();
}

void CanvasScene::onPageRemoved(int index) {
    Q_UNUSED(index)
    rebuildScene();
}

void CanvasScene::onFrameAdded(Frame* frame) {
    Page* page = qobject_cast<Page*>(sender());
    if (!page) return;

    int pageIndex = m_document->pageIndex(page);
    if (pageIndex < 0 || pageIndex >= m_pageItems.size()) return;

    PageItem* pageItem = m_pageItems[pageIndex];
    FrameItem* frameItem = createFrameItem(frame, pageItem);
    if (frameItem) {
        m_frameItemMap[frame] = frameItem;
    }
}

void CanvasScene::onFrameRemoved(Frame* frame) {
    if (FrameItem* item = m_frameItemMap.take(frame)) {
        removeItem(item);
        delete item;
    }
}

void CanvasScene::onFrameChanged() {
    Frame* frame = qobject_cast<Frame*>(sender());
    if (!frame) return;

    if (FrameItem* item = frameItemForFrame(frame)) {
        item->updateFromFrame();
    }
}

void CanvasScene::setShowGrid(bool show) {
    if (m_showGrid != show) {
        m_showGrid = show;
        update();
        emit viewSettingsChanged();
    }
}

void CanvasScene::setShowRulers(bool show) {
    if (m_showRulers != show) {
        m_showRulers = show;
        emit viewSettingsChanged();
    }
}

void CanvasScene::addHorizontalGuideline(double y) {
    GuidelineItem* guide = new GuidelineItem(GuidelineItem::Horizontal, y);
    guide->updateGeometry(sceneRect());
    addItem(guide);
    m_guidelines.append(guide);
    emit viewSettingsChanged();
}

void CanvasScene::addVerticalGuideline(double x) {
    GuidelineItem* guide = new GuidelineItem(GuidelineItem::Vertical, x);
    guide->updateGeometry(sceneRect());
    addItem(guide);
    m_guidelines.append(guide);
    emit viewSettingsChanged();
}

void CanvasScene::removeGuideline(GuidelineItem* guideline) {
    if (m_guidelines.removeOne(guideline)) {
        removeItem(guideline);
        delete guideline;
        emit viewSettingsChanged();
    }
}

void CanvasScene::clearGuidelines() {
    for (GuidelineItem* guide : m_guidelines) {
        removeItem(guide);
        delete guide;
    }
    m_guidelines.clear();
    emit viewSettingsChanged();
}

void CanvasScene::updateGuidelinesGeometry() {
    QRectF rect = sceneRect();
    for (GuidelineItem* guide : m_guidelines) {
        guide->updateGeometry(rect);
    }
}

} // namespace fklatex
