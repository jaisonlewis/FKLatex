#include "ColumnFrameItem.h"
#include "../../core/frames/ColumnFrame.h"
#include <QPainter>
#include <QFont>

namespace fklatex {

ColumnFrameItem::ColumnFrameItem(ColumnFrame* frame, QGraphicsItem* parent)
    : FrameItem(frame, parent)
{
}

ColumnFrame* ColumnFrameItem::columnFrame() const {
    return static_cast<ColumnFrame*>(m_frame);
}

void ColumnFrameItem::paintContent(QPainter* painter, const QRectF& rect) {
    ColumnFrame* cf = columnFrame();
    if (!cf) return;

    // Draw a light background
    painter->setBrush(QColor(250, 250, 255));
    painter->setPen(Qt::NoPen);
    painter->drawRect(rect);

    // Draw column dividers and labels
    paintColumnDividers(painter, rect);
    paintColumnLabels(painter, rect);
}

void ColumnFrameItem::paintColumnDividers(QPainter* painter, const QRectF& rect) {
    ColumnFrame* cf = columnFrame();
    if (!cf) return;

    int colCount = cf->columnCount();
    if (colCount <= 1) return;

    QList<double> widths = cf->columnWidths();
    double sep = cf->columnSeparation();

    // Calculate actual column positions within our rect
    double totalSep = sep * (colCount - 1);
    double availableWidth = rect.width() - totalSep;

    painter->setPen(QPen(QColor(100, 100, 200), 1, Qt::DashLine));
    painter->setBrush(QColor(220, 220, 240, 100));

    double x = rect.x();
    for (int i = 0; i < colCount; ++i) {
        double colWidth = availableWidth * widths[i];

        // Draw column area
        QRectF colRect(x, rect.y(), colWidth, rect.height());
        painter->drawRect(colRect);

        x += colWidth;

        // Draw separator area (gutter)
        if (i < colCount - 1) {
            painter->setBrush(QColor(180, 180, 200, 50));
            QRectF sepRect(x, rect.y(), sep, rect.height());
            painter->drawRect(sepRect);
            painter->setBrush(QColor(220, 220, 240, 100));
            x += sep;
        }
    }
}

void ColumnFrameItem::paintColumnLabels(QPainter* painter, const QRectF& rect) {
    ColumnFrame* cf = columnFrame();
    if (!cf) return;

    int colCount = cf->columnCount();
    QList<double> widths = cf->columnWidths();
    double sep = cf->columnSeparation();

    double totalSep = sep * (colCount - 1);
    double availableWidth = rect.width() - totalSep;

    QFont font("Arial", 10);
    font.setBold(true);
    painter->setFont(font);
    painter->setPen(QColor(80, 80, 120));

    double x = rect.x();
    for (int i = 0; i < colCount; ++i) {
        double colWidth = availableWidth * widths[i];

        // Draw column label
        QString label = QString("Column %1").arg(i + 1);
        QRectF labelRect(x, rect.y() + 5, colWidth, 20);
        painter->drawText(labelRect, Qt::AlignHCenter | Qt::AlignTop, label);

        // Draw width percentage
        QString widthText = QString("%1%").arg(widths[i] * 100, 0, 'f', 0);
        QRectF widthRect(x, rect.y() + 22, colWidth, 20);
        QFont smallFont("Arial", 8);
        painter->setFont(smallFont);
        painter->setPen(QColor(120, 120, 150));
        painter->drawText(widthRect, Qt::AlignHCenter | Qt::AlignTop, widthText);

        painter->setFont(font);
        painter->setPen(QColor(80, 80, 120));

        x += colWidth + sep;
    }
}

} // namespace fklatex
