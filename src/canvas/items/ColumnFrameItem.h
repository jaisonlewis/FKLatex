#ifndef FKLATEX_COLUMNFRAMEITEM_H
#define FKLATEX_COLUMNFRAMEITEM_H

#include "FrameItem.h"

namespace fklatex {

class ColumnFrame;

class ColumnFrameItem : public FrameItem {
public:
    explicit ColumnFrameItem(ColumnFrame* frame, QGraphicsItem* parent = nullptr);
    ~ColumnFrameItem() override = default;

    ColumnFrame* columnFrame() const;

protected:
    void paintContent(QPainter* painter, const QRectF& rect) override;

private:
    void paintColumnDividers(QPainter* painter, const QRectF& rect);
    void paintColumnLabels(QPainter* painter, const QRectF& rect);
};

} // namespace fklatex

#endif // FKLATEX_COLUMNFRAMEITEM_H
