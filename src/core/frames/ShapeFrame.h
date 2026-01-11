#ifndef FKLATEX_SHAPEFRAME_H
#define FKLATEX_SHAPEFRAME_H

#include "Frame.h"
#include <QPainterPath>

namespace fklatex {

class ShapeFrame : public Frame {
    Q_OBJECT

public:
    enum class ShapeType {
        Rectangle,
        Ellipse,
        Line,
        Polygon,
        Custom
    };
    Q_ENUM(ShapeType)

    explicit ShapeFrame(ShapeType shapeType = ShapeType::Rectangle, QObject* parent = nullptr);
    ~ShapeFrame() override = default;

    Type type() const override { return Type::Shape; }
    QString typeName() const override { return tr("Shape"); }

    // Shape type
    ShapeType shapeType() const { return m_shapeType; }
    void setShapeType(ShapeType type);

    // Corner radius (for rectangles)
    double cornerRadius() const { return m_cornerRadius; }
    void setCornerRadius(double radius);

    // Line properties (for lines)
    QPointF lineStart() const { return m_lineStart; }
    void setLineStart(const QPointF& point);

    QPointF lineEnd() const { return m_lineEnd; }
    void setLineEnd(const QPointF& point);

    // Polygon properties
    int polygonSides() const { return m_polygonSides; }
    void setPolygonSides(int sides);

    bool isStarPolygon() const { return m_starPolygon; }
    void setStarPolygon(bool star);

    double starInnerRadius() const { return m_starInnerRadius; }
    void setStarInnerRadius(double ratio);

    // Line angle (degrees, for constrained drawing)
    double lineAngle() const { return m_lineAngle; }
    void setLineAngle(double angle);

    // Custom path
    QPainterPath customPath() const { return m_customPath; }
    void setCustomPath(const QPainterPath& path);

    // Custom LaTeX/TikZ code (for design elements)
    QString customLatex() const { return m_customLatex; }
    void setCustomLatex(const QString& latex);
    bool hasCustomLatex() const { return !m_customLatex.isEmpty(); }

    // Element name (for design elements preview)
    QString elementName() const { return m_elementName; }
    void setElementName(const QString& name) { m_elementName = name; }

    // Get the shape as a painter path
    QPainterPath shapePath() const;

    // Frame cloning
    Frame* clone() const override;

    // LaTeX generation
    QString toLaTeX(const LaTeXGenerator& generator) const override;

signals:
    void shapeTypeChanged();
    void cornerRadiusChanged();
    void shapeChanged();
    void polygonSidesChanged();
    void lineAngleChanged();

private:
    ShapeType m_shapeType;
    double m_cornerRadius = 0;
    QPointF m_lineStart;
    QPointF m_lineEnd;
    QPainterPath m_customPath;
    QString m_customLatex;  // Custom TikZ/LaTeX code for design elements
    QString m_elementName;  // Display name for design elements
    int m_polygonSides = 5;
    bool m_starPolygon = true;
    double m_starInnerRadius = 0.4;
    double m_lineAngle = 0;  // degrees
};

} // namespace fklatex

#endif // FKLATEX_SHAPEFRAME_H
