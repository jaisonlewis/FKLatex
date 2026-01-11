#include "PageItem.h"
#include "../../core/document/Page.h"
#include "../../core/document/Document.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>

namespace fklatex {

PageItem::PageItem(Page* page, QGraphicsItem* parent)
    : QGraphicsRectItem(parent)
    , m_page(page)
{
    setFlag(QGraphicsItem::ItemIsSelectable, false);
    setFlag(QGraphicsItem::ItemIsMovable, false);

    // Allow mouse events to pass through to child frame items
    setAcceptedMouseButtons(Qt::NoButton);

    updateFromPage();
}

void PageItem::updateFromPage() {
    if (!m_page) return;

    QSizeF pageSize = m_page->pageSize();
    setRect(0, 0, pageSize.width(), pageSize.height());
}

void PageItem::setShowMargins(bool show) {
    if (m_showMargins != show) {
        m_showMargins = show;
        update();
    }
}

void PageItem::setShowBaseline(bool show) {
    if (m_showBaseline != show) {
        m_showBaseline = show;
        update();
    }
}

void PageItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
                     QWidget* widget) {
    Q_UNUSED(option)
    Q_UNUSED(widget)

    // Draw page shadow
    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor(50, 50, 50));
    painter->drawRect(rect().translated(5, 5));

    // Draw page background (white)
    painter->setBrush(Qt::white);
    painter->setPen(QPen(Qt::gray, 0.5));
    painter->drawRect(rect());

    // Draw margins
    if (m_showMargins) {
        drawMargins(painter);
        drawColumns(painter);
    }

    // Draw baseline grid
    if (m_showBaseline) {
        drawBaseline(painter);
    }
}

void PageItem::drawMargins(QPainter* painter) {
    if (!m_page) return;

    Margins margins = m_page->margins();
    QRectF pageRect = rect();

    QRectF marginRect(
        pageRect.left() + margins.left,
        pageRect.top() + margins.top,
        pageRect.width() - margins.left - margins.right,
        pageRect.height() - margins.top - margins.bottom
    );

    painter->setPen(QPen(QColor(200, 200, 255), 0, Qt::DashLine));
    painter->setBrush(Qt::NoBrush);
    painter->drawRect(marginRect);
}

void PageItem::drawColumns(QPainter* painter) {
    if (!m_page || !m_page->document()) return;

    const DocumentSettings& settings = m_page->document()->settings();
    if (settings.columnCount <= 1) return;

    Margins margins = m_page->margins();
    QRectF pageRect = rect();

    double contentWidth = pageRect.width() - margins.left - margins.right;
    double totalGutters = (settings.columnCount - 1) * settings.columnGutter;
    double columnWidth = (contentWidth - totalGutters) / settings.columnCount;

    painter->setPen(QPen(QColor(200, 255, 200), 0, Qt::DotLine));

    double x = pageRect.left() + margins.left;
    for (int i = 0; i < settings.columnCount; ++i) {
        QRectF colRect(
            x,
            pageRect.top() + margins.top,
            columnWidth,
            pageRect.height() - margins.top - margins.bottom
        );
        painter->drawRect(colRect);

        x += columnWidth + settings.columnGutter;
    }
}

void PageItem::drawBaseline(QPainter* painter) {
    if (!m_page) return;

    Margins margins = m_page->margins();
    QRectF pageRect = rect();

    double lineHeight = 14.4; // 12pt font * 1.2 line spacing
    double startY = pageRect.top() + margins.top;
    double endY = pageRect.bottom() - margins.bottom;

    painter->setPen(QPen(QColor(255, 200, 200), 0));

    for (double y = startY; y <= endY; y += lineHeight) {
        painter->drawLine(
            QPointF(pageRect.left() + margins.left, y),
            QPointF(pageRect.right() - margins.right, y)
        );
    }
}

} // namespace fklatex
