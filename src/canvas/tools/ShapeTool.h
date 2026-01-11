#ifndef FKLATEX_SHAPETOOL_H
#define FKLATEX_SHAPETOOL_H

#include "Tool.h"
#include "../../core/frames/ShapeFrame.h"
#include <QRectF>

namespace fklatex {

class ShapeTool : public Tool {
    Q_OBJECT

public:
    explicit ShapeTool(ShapeFrame::ShapeType shapeType, QObject* parent = nullptr);
    ~ShapeTool() override = default;

    Type type() const override;
    QString name() const override;
    QCursor cursor() const override;

    ShapeFrame::ShapeType shapeType() const { return m_shapeType; }
    void setShapeType(ShapeFrame::ShapeType type) { m_shapeType = type; }

    // Constrain proportions (for circle tool)
    bool constrainProportions() const { return m_constrainProportions; }
    void setConstrainProportions(bool constrain) { m_constrainProportions = constrain; }

    // Angle constraint for lines
    bool constrainAngle() const { return m_constrainAngle; }
    void setConstrainAngle(bool constrain) { m_constrainAngle = constrain; }

    // Polygon properties
    int polygonSides() const { return m_polygonSides; }
    void setPolygonSides(int sides) { m_polygonSides = qBound(3, sides, 100); }

    bool starPolygon() const { return m_starPolygon; }
    void setStarPolygon(bool star) { m_starPolygon = star; }

    double starInnerRadius() const { return m_starInnerRadius; }
    void setStarInnerRadius(double ratio) { m_starInnerRadius = qBound(0.1, ratio, 0.9); }

    // Corner radius for rectangles
    double cornerRadius() const { return m_cornerRadius; }
    void setCornerRadius(double radius) { m_cornerRadius = qMax(0.0, radius); }

    // Tool events
    bool mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    bool mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    bool mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

private:
    ShapeFrame::ShapeType m_shapeType;
    QPointF m_startPoint;
    QPointF m_lineEndPoint;  // For lines: actual end point (not normalized)
    QRectF m_currentRect;
    bool m_drawing = false;
    bool m_constrainProportions = false;
    bool m_constrainAngle = false;
    int m_polygonSides = 5;
    bool m_starPolygon = true;
    double m_starInnerRadius = 0.4;
    double m_cornerRadius = 0;
};

} // namespace fklatex

#endif // FKLATEX_SHAPETOOL_H
