#ifndef FKLATEX_FRAMEITEM_H
#define FKLATEX_FRAMEITEM_H

#include <QGraphicsRectItem>

namespace fklatex {

class Frame;

class FrameItem : public QGraphicsRectItem {
public:
    explicit FrameItem(Frame* frame, QGraphicsItem* parent = nullptr);
    ~FrameItem() override = default;

    Frame* frame() const { return m_frame; }

    // Update geometry from frame
    virtual void updateFromFrame();

    // Type identifier
    enum { Type = UserType + 2 };
    int type() const override { return Type; }

protected:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;
    QVariant itemChange(GraphicsItemChange change, const QVariant& value) override;

    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

    virtual void paintContent(QPainter* painter, const QRectF& rect);
    void paintSelectionHandles(QPainter* painter);

    Frame* m_frame;
};

} // namespace fklatex

#endif // FKLATEX_FRAMEITEM_H
