#ifndef FKLATEX_SHAPEFRAMEITEM_H
#define FKLATEX_SHAPEFRAMEITEM_H

#include "FrameItem.h"
#include "../../core/geometry/Units.h"
#include <QPolygonF>

namespace fklatex {

class ShapeFrame;

class ShapeFrameItem : public FrameItem {
public:
    explicit ShapeFrameItem(ShapeFrame* frame, QGraphicsItem* parent = nullptr);
    ~ShapeFrameItem() override = default;

    ShapeFrame* shapeFrame() const;

    // Type identifier
    enum { Type = UserType + 4 };
    int type() const override { return Type; }

    // Override paint for special line handling
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override;

protected:
    void paintContent(QPainter* painter, const QRectF& rect) override;

private:
    void paintRectangle(QPainter* painter, const QRectF& rect);
    void paintEllipse(QPainter* painter, const QRectF& rect);
    void paintLine(QPainter* painter, const QRectF& rect);
    void paintPolygon(QPainter* painter, const QRectF& rect);
    void paintDesignElement(QPainter* painter, const QRectF& rect, const QStyleOptionGraphicsItem* option);
    QPolygonF createStarPolygon(const QRectF& rect) const;
    void drawArrow(QPainter* painter, const QPointF& position, double angle,
                   ArrowType type, double size, const QColor& color);
};

} // namespace fklatex

#endif // FKLATEX_SHAPEFRAMEITEM_H
