#ifndef FKLATEX_IMAGEFRAMEITEM_H
#define FKLATEX_IMAGEFRAMEITEM_H

#include "FrameItem.h"

namespace fklatex {

class ImageFrame;

class ImageFrameItem : public FrameItem {
public:
    explicit ImageFrameItem(ImageFrame* frame, QGraphicsItem* parent = nullptr);
    ~ImageFrameItem() override = default;

    ImageFrame* imageFrame() const;

protected:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) override;
    void paintContent(QPainter* painter, const QRectF& rect) override;
};

} // namespace fklatex

#endif // FKLATEX_IMAGEFRAMEITEM_H
