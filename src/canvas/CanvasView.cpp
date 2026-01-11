#include "CanvasView.h"
#include "CanvasScene.h"
#include "items/PageItem.h"
#include "../core/frames/Frame.h"
#include "../core/document/Document.h"
#include "../core/document/Page.h"
#include <QWheelEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QScrollBar>
#include <QtMath>
#include <QGraphicsTextItem>
#include <QGraphicsProxyWidget>

namespace fklatex {

CanvasView::CanvasView(QWidget* parent)
    : QGraphicsView(parent)
{
    setRenderHint(QPainter::Antialiasing, true);
    setRenderHint(QPainter::SmoothPixmapTransform, true);
    setRenderHint(QPainter::TextAntialiasing, true);

    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorViewCenter);

    setDragMode(QGraphicsView::NoDrag);
    setOptimizationFlags(QGraphicsView::DontAdjustForAntialiasing);

    // Enable mouse tracking for hover effects
    setMouseTracking(true);

    // Enable keyboard focus
    setFocusPolicy(Qt::StrongFocus);

    // Set background
    setBackgroundBrush(QColor(80, 80, 80));
}

void CanvasView::setCanvasScene(CanvasScene* scene) {
    setScene(scene);
    if (scene) {
        zoomToFit();
    }
}

CanvasScene* CanvasView::canvasScene() const {
    return qobject_cast<CanvasScene*>(scene());
}

void CanvasView::setZoomLevel(double level) {
    level = qBound(MinZoom, level, MaxZoom);

    if (!qFuzzyCompare(m_zoomLevel, level)) {
        m_zoomLevel = level;
        applyZoom();
        emit zoomChanged(m_zoomLevel);
    }
}

void CanvasView::applyZoom() {
    QTransform t;
    t.scale(m_zoomLevel, m_zoomLevel);
    setTransform(t);
}

void CanvasView::zoomIn() {
    setZoomLevel(m_zoomLevel * 1.25);
}

void CanvasView::zoomOut() {
    setZoomLevel(m_zoomLevel / 1.25);
}

void CanvasView::zoomToFit() {
    if (!scene()) return;

    QRectF sceneRect = scene()->sceneRect();
    if (sceneRect.isEmpty()) return;

    fitInView(sceneRect, Qt::KeepAspectRatio);

    // Extract zoom from transform
    m_zoomLevel = transform().m11();
    m_zoomLevel = qBound(MinZoom, m_zoomLevel, MaxZoom);

    emit zoomChanged(m_zoomLevel);
}

void CanvasView::zoomToWidth() {
    if (!scene()) return;

    QRectF sceneRect = scene()->sceneRect();
    if (sceneRect.isEmpty()) return;

    // Calculate zoom to fit width
    double viewWidth = viewport()->width();
    double sceneWidth = sceneRect.width();

    setZoomLevel(viewWidth / sceneWidth);
}

void CanvasView::zoomToSelection() {
    QList<QGraphicsItem*> items = scene()->selectedItems();
    if (items.isEmpty()) return;

    QRectF bounds;
    for (QGraphicsItem* item : items) {
        bounds = bounds.united(item->sceneBoundingRect());
    }

    if (!bounds.isEmpty()) {
        bounds.adjust(-20, -20, 20, 20); // Add padding
        fitInView(bounds, Qt::KeepAspectRatio);

        m_zoomLevel = transform().m11();
        m_zoomLevel = qBound(MinZoom, m_zoomLevel, MaxZoom);

        emit zoomChanged(m_zoomLevel);
    }
}

void CanvasView::zoomTo100() {
    setZoomLevel(1.0);
}

void CanvasView::goToPage(int pageIndex) {
    CanvasScene* cs = canvasScene();
    if (!cs) return;

    PageItem* item = cs->pageItem(pageIndex);
    if (item) {
        centerOn(item);
        m_currentPage = pageIndex;
        emit currentPageChanged(m_currentPage);
    }
}

void CanvasView::setViewMode(ViewMode mode) {
    if (m_viewMode != mode) {
        m_viewMode = mode;
        updatePageLayout();
        emit viewModeChanged(m_viewMode);
    }
}

void CanvasView::updatePageLayout() {
    CanvasScene* cs = canvasScene();
    if (!cs || !cs->document()) return;

    Document* doc = cs->document();
    double pageSpacing = 20.0;  // Points between pages

    switch (m_viewMode) {
        case ViewMode::Single: {
            // Show only current page centered
            if (m_currentPage >= 0 && m_currentPage < cs->pageItemCount()) {
                PageItem* currentItem = cs->pageItem(m_currentPage);
                if (currentItem) {
                    // Position current page at origin
                    currentItem->setPos(pageSpacing, pageSpacing);
                    currentItem->setVisible(true);

                    // Hide other pages
                    for (int i = 0; i < cs->pageItemCount(); ++i) {
                        if (i != m_currentPage) {
                            PageItem* item = cs->pageItem(i);
                            if (item) item->setVisible(false);
                        }
                    }
                }
            }
            break;
        }

        case ViewMode::Facing: {
            // Show pages in pairs (spreads)
            double xOffset = pageSpacing;
            double yOffset = pageSpacing;
            double maxHeight = 0;

            for (int i = 0; i < cs->pageItemCount(); ++i) {
                PageItem* item = cs->pageItem(i);
                if (!item) continue;

                item->setVisible(true);
                Page* page = doc->page(i);
                QSizeF pageSize = page ? page->pageSize() : QSizeF(595, 842);

                // First page is single, then pairs
                if (i == 0) {
                    // First page on right side of spread
                    item->setPos(xOffset + pageSize.width() + pageSpacing, yOffset);
                    maxHeight = pageSize.height();
                } else {
                    int spreadIndex = (i - 1) / 2 + 1;
                    bool isLeftPage = (i % 2 == 1);

                    if (isLeftPage) {
                        // New spread row
                        yOffset += maxHeight + pageSpacing;
                        maxHeight = pageSize.height();
                        item->setPos(xOffset, yOffset);
                    } else {
                        // Right side of spread
                        item->setPos(xOffset + pageSize.width() + pageSpacing, yOffset);
                        maxHeight = qMax(maxHeight, pageSize.height());
                    }
                }
            }
            break;
        }

        case ViewMode::Continuous:
        default: {
            // Stack pages vertically (default)
            double yOffset = pageSpacing;

            for (int i = 0; i < cs->pageItemCount(); ++i) {
                PageItem* item = cs->pageItem(i);
                if (!item) continue;

                item->setVisible(true);
                Page* page = doc->page(i);
                QSizeF pageSize = page ? page->pageSize() : QSizeF(595, 842);

                item->setPos(pageSpacing, yOffset);
                yOffset += pageSize.height() + pageSpacing;
            }
            break;
        }
    }

    // Update scene rect
    cs->setSceneRect(cs->itemsBoundingRect().adjusted(-pageSpacing, -pageSpacing, pageSpacing, pageSpacing));
}

void CanvasView::wheelEvent(QWheelEvent* event) {
    if (event->modifiers() & Qt::ControlModifier) {
        // Zoom with Ctrl+wheel
        double delta = event->angleDelta().y();
        double factor = 1.0 + delta / 1200.0;
        setZoomLevel(m_zoomLevel * factor);
        event->accept();
    } else {
        // Normal scroll
        QGraphicsView::wheelEvent(event);
    }
}

void CanvasView::drawBackground(QPainter* painter, const QRectF& rect) {
    QGraphicsView::drawBackground(painter, rect);
}

void CanvasView::resizeEvent(QResizeEvent* event) {
    QGraphicsView::resizeEvent(event);
}

void CanvasView::scrollContentsBy(int dx, int dy) {
    QGraphicsView::scrollContentsBy(dx, dy);
    updateCurrentPage();
}

void CanvasView::updateCurrentPage() {
    CanvasScene* cs = canvasScene();
    if (!cs) return;

    // Find which page is most visible
    QPointF center = mapToScene(viewport()->rect().center());

    int closestPage = 0;
    double closestDistance = std::numeric_limits<double>::max();

    for (int i = 0; i < cs->pageItemCount(); ++i) {
        PageItem* item = cs->pageItem(i);
        if (item) {
            QPointF pageCenter = item->sceneBoundingRect().center();
            double distance = QLineF(center, pageCenter).length();
            if (distance < closestDistance) {
                closestDistance = distance;
                closestPage = i;
            }
        }
    }

    if (m_currentPage != closestPage) {
        m_currentPage = closestPage;
        emit currentPageChanged(m_currentPage);
    }
}

void CanvasView::mousePressEvent(QMouseEvent* event) {
    // Ensure focus when clicking
    setFocus();
    QGraphicsView::mousePressEvent(event);
}

void CanvasView::keyPressEvent(QKeyEvent* event) {
    // First, let the scene/focused item handle the event
    // This is important for text editing
    CanvasScene* cs = canvasScene();

    // Check if there's a focused item that might want to handle this key
    if (cs) {
        QGraphicsItem* focusItem = cs->focusItem();
        if (focusItem) {
            // If a QGraphicsTextItem or QGraphicsProxyWidget has focus (text editing mode), let it handle keys
            if (dynamic_cast<QGraphicsTextItem*>(focusItem) != nullptr ||
                dynamic_cast<QGraphicsProxyWidget*>(focusItem) != nullptr) {
                QGraphicsView::keyPressEvent(event);
                return;
            }

            // Also check if the focus item's parent is a proxy widget (text editor)
            QGraphicsItem* parent = focusItem->parentItem();
            while (parent) {
                if (dynamic_cast<QGraphicsTextItem*>(parent) != nullptr ||
                    dynamic_cast<QGraphicsProxyWidget*>(parent) != nullptr) {
                    QGraphicsView::keyPressEvent(event);
                    return;
                }
                parent = parent->parentItem();
            }
        }
    }

    // Handle Delete/Backspace for deleting selected items (only when not text editing)
    if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) {
        if (cs) {
            QList<Frame*> selected = cs->selectedFrames();
            if (!selected.isEmpty()) {
                for (Frame* frame : selected) {
                    if (!frame->isLocked()) {
                        Page* page = frame->page();
                        if (page) {
                            page->removeFrame(frame);
                        }
                    }
                }
                event->accept();
                return;
            }
        }
    }
    QGraphicsView::keyPressEvent(event);
}

} // namespace fklatex
