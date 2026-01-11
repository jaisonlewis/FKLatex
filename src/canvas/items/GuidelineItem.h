#ifndef FKLATEX_GUIDELINEITEM_H
#define FKLATEX_GUIDELINEITEM_H

#include <QGraphicsLineItem>

namespace fklatex {

class GuidelineItem : public QGraphicsLineItem {
public:
    enum Orientation { Horizontal, Vertical };

    GuidelineItem(Orientation orientation, double position, QGraphicsItem* parent = nullptr);

    Orientation orientation() const { return m_orientation; }
    double position() const { return m_position; }

    void setPosition(double pos);
    void updateGeometry(const QRectF& sceneRect);

    // For selection and deletion
    int type() const override { return Type; }
    enum { Type = UserType + 100 };

protected:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget = nullptr) override;
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;

private:
    Orientation m_orientation;
    double m_position;
    bool m_hovered = false;
    bool m_dragging = false;
    QRectF m_sceneRect;
};

} // namespace fklatex

#endif // FKLATEX_GUIDELINEITEM_H
