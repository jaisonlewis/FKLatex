#ifndef FKLATEX_BLOCKFRAMEITEM_H
#define FKLATEX_BLOCKFRAMEITEM_H

#include "FrameItem.h"

namespace fklatex {

class BlockFrame;

class BlockFrameItem : public FrameItem {
public:
    explicit BlockFrameItem(BlockFrame* frame, QGraphicsItem* parent = nullptr);
    ~BlockFrameItem() override = default;

    BlockFrame* blockFrame() const;

    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

protected:
    void paintContent(QPainter* painter, const QRectF& rect) override;

private:
    void paintTitleBar(QPainter* painter, const QRectF& rect);
    void paintContentArea(QPainter* painter, const QRectF& rect);
};

} // namespace fklatex

#endif // FKLATEX_BLOCKFRAMEITEM_H
