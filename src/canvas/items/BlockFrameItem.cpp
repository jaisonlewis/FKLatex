#include "BlockFrameItem.h"
#include "../../core/frames/BlockFrame.h"
#include <QPainter>
#include <QFont>
#include <QTextDocument>
#include <QAbstractTextDocumentLayout>
#include <QStyleOptionGraphicsItem>

namespace fklatex {

BlockFrameItem::BlockFrameItem(BlockFrame* frame, QGraphicsItem* parent)
    : FrameItem(frame, parent)
{
}

BlockFrame* BlockFrameItem::blockFrame() const {
    return static_cast<BlockFrame*>(m_frame);
}

void BlockFrameItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(widget)

    BlockFrame* bf = blockFrame();
    if (!bf) return;

    QRectF contentRect = rect();
    painter->setRenderHint(QPainter::Antialiasing);

    // Paint the block
    paintTitleBar(painter, contentRect);
    paintContentArea(painter, contentRect);

    // Draw selection
    if (option->state & QStyle::State_Selected) {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(Qt::blue, 2, Qt::SolidLine));
        painter->drawRoundedRect(contentRect, bf->cornerRadius(), bf->cornerRadius());
        paintSelectionHandles(painter);
    }
}

void BlockFrameItem::paintContent(QPainter* painter, const QRectF& rect) {
    // All painting is done in paint() override
    Q_UNUSED(painter)
    Q_UNUSED(rect)
}

void BlockFrameItem::paintTitleBar(QPainter* painter, const QRectF& rect) {
    BlockFrame* bf = blockFrame();
    if (!bf) return;

    double titleHeight = bf->titleHeight();
    double radius = bf->cornerRadius();

    QRectF titleRect(rect.x(), rect.y(), rect.width(), titleHeight);

    // Draw title background with rounded top corners
    QPainterPath path;
    path.moveTo(titleRect.bottomLeft());
    path.lineTo(titleRect.left(), titleRect.top() + radius);
    path.quadTo(titleRect.topLeft(), QPointF(titleRect.left() + radius, titleRect.top()));
    path.lineTo(titleRect.right() - radius, titleRect.top());
    path.quadTo(titleRect.topRight(), QPointF(titleRect.right(), titleRect.top() + radius));
    path.lineTo(titleRect.bottomRight());
    path.closeSubpath();

    painter->setBrush(bf->titleBackgroundColor());
    painter->setPen(Qt::NoPen);
    painter->drawPath(path);

    // Draw title text
    painter->setPen(bf->titleTextColor());
    QFont titleFont("Arial", 12);
    titleFont.setBold(true);
    painter->setFont(titleFont);

    QRectF textRect = titleRect.adjusted(10, 0, -10, 0);
    painter->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft, bf->title());
}

void BlockFrameItem::paintContentArea(QPainter* painter, const QRectF& rect) {
    BlockFrame* bf = blockFrame();
    if (!bf) return;

    double titleHeight = bf->titleHeight();
    double radius = bf->cornerRadius();

    QRectF contentRect(rect.x(), rect.y() + titleHeight,
                       rect.width(), rect.height() - titleHeight);

    // Draw content background with rounded bottom corners
    QPainterPath path;
    path.moveTo(contentRect.topLeft());
    path.lineTo(contentRect.topRight());
    path.lineTo(contentRect.right(), contentRect.bottom() - radius);
    path.quadTo(contentRect.bottomRight(), QPointF(contentRect.right() - radius, contentRect.bottom()));
    path.lineTo(contentRect.left() + radius, contentRect.bottom());
    path.quadTo(contentRect.bottomLeft(), QPointF(contentRect.left(), contentRect.bottom() - radius));
    path.closeSubpath();

    painter->setBrush(bf->contentBackgroundColor());
    painter->setPen(Qt::NoPen);
    painter->drawPath(path);

    // Draw content text
    painter->setPen(bf->contentTextColor());
    QFont contentFont("Arial", 10);
    painter->setFont(contentFont);

    QRectF textRect = contentRect.adjusted(10, 10, -10, -10);

    // Use QTextDocument for word wrapping
    QTextDocument doc;
    doc.setDefaultFont(contentFont);
    doc.setTextWidth(textRect.width());
    doc.setPlainText(bf->content());

    painter->save();
    painter->translate(textRect.topLeft());
    painter->setClipRect(QRectF(QPointF(0, 0), textRect.size()));

    QAbstractTextDocumentLayout::PaintContext ctx;
    ctx.palette.setColor(QPalette::Text, bf->contentTextColor());
    doc.documentLayout()->draw(painter, ctx);

    painter->restore();
}

} // namespace fklatex
