#include "ShapeFrame.h"
#include "../../latex/generator/LaTeXGenerator.h"
#include <QtMath>

namespace fklatex {

ShapeFrame::ShapeFrame(ShapeType shapeType, QObject* parent)
    : Frame(parent)
    , m_shapeType(shapeType)
{
    setName(tr("Shape"));
}

void ShapeFrame::setShapeType(ShapeType type) {
    if (m_shapeType != type) {
        m_shapeType = type;
        emit shapeTypeChanged();
        emit contentChanged();
    }
}

void ShapeFrame::setCornerRadius(double radius) {
    if (radius < 0) radius = 0;
    if (!qFuzzyCompare(m_cornerRadius, radius)) {
        m_cornerRadius = radius;
        emit cornerRadiusChanged();
        emit contentChanged();
    }
}

void ShapeFrame::setLineStart(const QPointF& point) {
    if (m_lineStart != point) {
        m_lineStart = point;
        emit shapeChanged();
        emit contentChanged();
    }
}

void ShapeFrame::setLineEnd(const QPointF& point) {
    if (m_lineEnd != point) {
        m_lineEnd = point;
        emit shapeChanged();
        emit contentChanged();
    }
}

void ShapeFrame::setCustomPath(const QPainterPath& path) {
    m_customPath = path;
    emit shapeChanged();
    emit contentChanged();
}

void ShapeFrame::setCustomLatex(const QString& latex) {
    if (m_customLatex != latex) {
        m_customLatex = latex;
        emit shapeChanged();
        emit contentChanged();
    }
}

void ShapeFrame::setPolygonSides(int sides) {
    if (sides < 3) sides = 3;
    if (sides > 100) sides = 100;
    if (m_polygonSides != sides) {
        m_polygonSides = sides;
        emit polygonSidesChanged();
        emit shapeChanged();
        emit contentChanged();
    }
}

void ShapeFrame::setStarPolygon(bool star) {
    if (m_starPolygon != star) {
        m_starPolygon = star;
        emit shapeChanged();
        emit contentChanged();
    }
}

void ShapeFrame::setStarInnerRadius(double ratio) {
    if (ratio < 0.1) ratio = 0.1;
    if (ratio > 0.9) ratio = 0.9;
    if (!qFuzzyCompare(m_starInnerRadius, ratio)) {
        m_starInnerRadius = ratio;
        emit shapeChanged();
        emit contentChanged();
    }
}

void ShapeFrame::setLineAngle(double angle) {
    // Normalize to 0-360
    while (angle < 0) angle += 360;
    while (angle >= 360) angle -= 360;
    if (!qFuzzyCompare(m_lineAngle, angle)) {
        m_lineAngle = angle;
        emit lineAngleChanged();
        emit shapeChanged();
        emit contentChanged();
    }
}

QPainterPath ShapeFrame::shapePath() const {
    QPainterPath path;
    QRectF rect = geometry();
    rect.moveTopLeft(QPointF(0, 0)); // Local coordinates

    switch (m_shapeType) {
        case ShapeType::Rectangle:
            if (m_cornerRadius > 0) {
                path.addRoundedRect(rect, m_cornerRadius, m_cornerRadius);
            } else {
                path.addRect(rect);
            }
            break;

        case ShapeType::Ellipse:
            path.addEllipse(rect);
            break;

        case ShapeType::Line:
            path.moveTo(m_lineStart);
            path.lineTo(m_lineEnd);
            break;

        case ShapeType::Polygon: {
            // Regular polygon or star shape
            if (m_polygonSides < 3) break;

            QPointF center = rect.center();
            double outerRadius = qMin(rect.width(), rect.height()) / 2.0;

            if (m_starPolygon) {
                // Star polygon - alternating outer and inner vertices
                double innerRadius = outerRadius * m_starInnerRadius;
                double angleStep = M_PI / m_polygonSides;  // Half step for star points
                double startAngle = -M_PI / 2;  // Start at top

                path.moveTo(center.x() + outerRadius * qCos(startAngle),
                           center.y() + outerRadius * qSin(startAngle));

                for (int i = 1; i < m_polygonSides * 2; ++i) {
                    double angle = startAngle + i * angleStep;
                    double radius = (i % 2 == 0) ? outerRadius : innerRadius;
                    path.lineTo(center.x() + radius * qCos(angle),
                               center.y() + radius * qSin(angle));
                }
                path.closeSubpath();
            } else {
                // Regular polygon
                double angleStep = 2 * M_PI / m_polygonSides;
                double startAngle = -M_PI / 2;  // Start at top

                path.moveTo(center.x() + outerRadius * qCos(startAngle),
                           center.y() + outerRadius * qSin(startAngle));

                for (int i = 1; i < m_polygonSides; ++i) {
                    double angle = startAngle + i * angleStep;
                    path.lineTo(center.x() + outerRadius * qCos(angle),
                               center.y() + outerRadius * qSin(angle));
                }
                path.closeSubpath();
            }
            break;
        }

        case ShapeType::Custom:
            path = m_customPath;
            break;
    }

    return path;
}

Frame* ShapeFrame::clone() const {
    ShapeFrame* copy = new ShapeFrame(m_shapeType);
    copyPropertiesTo(copy);

    copy->m_cornerRadius = m_cornerRadius;
    copy->m_lineStart = m_lineStart;
    copy->m_lineEnd = m_lineEnd;
    copy->m_customPath = m_customPath;
    copy->m_customLatex = m_customLatex;
    copy->m_elementName = m_elementName;
    copy->m_polygonSides = m_polygonSides;
    copy->m_starPolygon = m_starPolygon;
    copy->m_starInnerRadius = m_starInnerRadius;
    copy->m_lineAngle = m_lineAngle;

    return copy;
}

QString ShapeFrame::toLaTeX(const LaTeXGenerator& generator) const {
    return generator.generateShapeFrame(this);
}

} // namespace fklatex
