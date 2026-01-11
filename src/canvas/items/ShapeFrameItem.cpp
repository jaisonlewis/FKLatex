#include "ShapeFrameItem.h"
#include "../../core/frames/ShapeFrame.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QtMath>
#include <QLinearGradient>
#include <QRadialGradient>

namespace fklatex {

ShapeFrameItem::ShapeFrameItem(ShapeFrame* frame, QGraphicsItem* parent)
    : FrameItem(frame, parent)
{
}

ShapeFrame* ShapeFrameItem::shapeFrame() const {
    return static_cast<ShapeFrame*>(m_frame);
}

void ShapeFrameItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(widget)

    ShapeFrame* sf = shapeFrame();
    if (!sf) return;

    QRectF contentRect = rect();

    // Handle design elements with custom LaTeX
    if (sf->hasCustomLatex()) {
        paintDesignElement(painter, contentRect, option);
        return;
    }

    // For lines, only draw the line itself - no frame borders
    if (sf->shapeType() == ShapeFrame::ShapeType::Line) {
        painter->setRenderHint(QPainter::Antialiasing);

        Stroke stroke = sf->stroke();
        if (stroke.isVisible()) {
            painter->setPen(QPen(stroke.color, stroke.width, stroke.style));
        } else {
            painter->setPen(QPen(Qt::black, 1));
        }

        // Lines use frame geometry - start at top-left, end at bottom-right
        // This makes resizing work consistently with the standard resize handles
        QPointF lineStart = contentRect.topLeft();
        QPointF lineEnd = contentRect.bottomRight();

        // If explicit line points are set and non-zero, use them instead
        // (for diagonal lines that don't go corner-to-corner)
        if (!sf->lineStart().isNull() || !sf->lineEnd().isNull()) {
            // Scale the stored points to the current frame size
            QPointF storedStart = sf->lineStart();
            QPointF storedEnd = sf->lineEnd();

            // Only use stored points if they're within the frame bounds
            if (contentRect.contains(storedStart) || contentRect.contains(storedEnd)) {
                lineStart = storedStart;
                lineEnd = storedEnd;
            }
        }

        painter->drawLine(lineStart, lineEnd);

        // Draw arrows if present
        if (stroke.hasArrows()) {
            double arrowSize = stroke.width * 4 * stroke.arrowScale;
            if (arrowSize < 6) arrowSize = 6;

            // Calculate line angle
            double angle = qAtan2(lineEnd.y() - lineStart.y(), lineEnd.x() - lineStart.x());

            // Draw start arrow
            if (stroke.startArrow != ArrowType::None) {
                drawArrow(painter, lineStart, angle + M_PI, stroke.startArrow, arrowSize, stroke.color);
            }

            // Draw end arrow
            if (stroke.endArrow != ArrowType::None) {
                drawArrow(painter, lineEnd, angle, stroke.endArrow, arrowSize, stroke.color);
            }
        }

        // Draw selection handles only
        if (option->state & QStyle::State_Selected) {
            painter->setPen(QPen(Qt::blue, 1, Qt::SolidLine));
            painter->setBrush(Qt::white);

            double handleSize = 6;
            // Start point handle
            QRectF startHandle(lineStart.x() - handleSize/2, lineStart.y() - handleSize/2,
                               handleSize, handleSize);
            painter->drawRect(startHandle);

            // End point handle
            QRectF endHandle(lineEnd.x() - handleSize/2, lineEnd.y() - handleSize/2,
                             handleSize, handleSize);
            painter->drawRect(endHandle);
        }
        return;
    }

    // For other shapes, use the base paint but customize
    // Draw fill for shapes (not lines)
    Fill fill = sf->fill();
    if (fill.isVisible()) {
        QBrush fillBrush;

        if (fill.isGradient()) {
            if (fill.type == Fill::Type::LinearGradient) {
                // Calculate gradient start/end based on angle
                double angleRad = fill.gradientAngle * M_PI / 180.0;
                QPointF center = contentRect.center();
                double dx = contentRect.width() / 2 * cos(angleRad);
                double dy = contentRect.height() / 2 * sin(angleRad);

                QLinearGradient gradient(center.x() - dx, center.y() - dy,
                                         center.x() + dx, center.y() + dy);
                gradient.setColorAt(0, fill.color);
                gradient.setColorAt(1, fill.gradientEndColor);
                fillBrush = QBrush(gradient);
            } else {  // RadialGradient
                QRadialGradient gradient(contentRect.center(),
                                        qMax(contentRect.width(), contentRect.height()) / 2);
                gradient.setColorAt(0, fill.color);
                gradient.setColorAt(1, fill.gradientEndColor);
                fillBrush = QBrush(gradient);
            }
        } else {
            fillBrush = QBrush(fill.color);
        }

        painter->setBrush(fillBrush);
        painter->setPen(Qt::NoPen);

        switch (sf->shapeType()) {
            case ShapeFrame::ShapeType::Rectangle:
                if (sf->cornerRadius() > 0) {
                    painter->drawRoundedRect(contentRect, sf->cornerRadius(), sf->cornerRadius());
                } else {
                    painter->drawRect(contentRect);
                }
                break;
            case ShapeFrame::ShapeType::Ellipse:
                painter->drawEllipse(contentRect);
                break;
            case ShapeFrame::ShapeType::Polygon:
                painter->drawPolygon(createStarPolygon(contentRect));
                break;
            default:
                break;
        }
    }

    // Draw stroke for shapes
    Stroke stroke = sf->stroke();
    if (stroke.isVisible()) {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(stroke.color, stroke.width, stroke.style));

        switch (sf->shapeType()) {
            case ShapeFrame::ShapeType::Rectangle:
                if (sf->cornerRadius() > 0) {
                    painter->drawRoundedRect(contentRect, sf->cornerRadius(), sf->cornerRadius());
                } else {
                    painter->drawRect(contentRect);
                }
                break;
            case ShapeFrame::ShapeType::Ellipse:
                painter->drawEllipse(contentRect);
                break;
            case ShapeFrame::ShapeType::Polygon:
                painter->drawPolygon(createStarPolygon(contentRect));
                break;
            default:
                break;
        }
    }

    // Draw selection
    if (option->state & QStyle::State_Selected) {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(Qt::blue, 1, Qt::SolidLine));
        painter->drawRect(contentRect);
        paintSelectionHandles(painter);
    } else if (sf->shapeType() != ShapeFrame::ShapeType::Line) {
        // Draw dotted frame border when not selected (but not for lines)
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(QColor(150, 150, 150), 0, Qt::DotLine));
        painter->drawRect(contentRect);
    }
}

QPolygonF ShapeFrameItem::createStarPolygon(const QRectF& rect) const {
    ShapeFrame* sf = shapeFrame();
    QPointF center = rect.center();
    double rx = rect.width() / 2;
    double ry = rect.height() / 2;

    int sides = sf ? sf->polygonSides() : 5;
    bool isStar = sf ? sf->isStarPolygon() : true;
    double innerRatio = sf ? sf->starInnerRadius() : 0.4;

    QPolygonF polygon;

    if (isStar) {
        // Star polygon with alternating inner/outer points
        for (int i = 0; i < sides * 2; ++i) {
            double angle = i * M_PI / sides - M_PI / 2;
            double r = (i % 2 == 0) ? 1.0 : innerRatio;
            polygon << QPointF(center.x() + rx * r * cos(angle),
                              center.y() + ry * r * sin(angle));
        }
    } else {
        // Regular polygon
        for (int i = 0; i < sides; ++i) {
            double angle = i * 2 * M_PI / sides - M_PI / 2;
            polygon << QPointF(center.x() + rx * cos(angle),
                              center.y() + ry * sin(angle));
        }
    }

    return polygon;
}

void ShapeFrameItem::paintContent(QPainter* painter, const QRectF& rect) {
    // All painting is now handled in paint() override
    Q_UNUSED(painter)
    Q_UNUSED(rect)
}

void ShapeFrameItem::paintRectangle(QPainter* painter, const QRectF& rect) {
    Q_UNUSED(painter)
    Q_UNUSED(rect)
}

void ShapeFrameItem::paintEllipse(QPainter* painter, const QRectF& rect) {
    Q_UNUSED(painter)
    Q_UNUSED(rect)
}

void ShapeFrameItem::paintLine(QPainter* painter, const QRectF& rect) {
    Q_UNUSED(painter)
    Q_UNUSED(rect)
}

void ShapeFrameItem::paintPolygon(QPainter* painter, const QRectF& rect) {
    Q_UNUSED(painter)
    Q_UNUSED(rect)
}

void ShapeFrameItem::drawArrow(QPainter* painter, const QPointF& position, double angle,
                                ArrowType type, double size, const QColor& color) {
    painter->save();
    painter->translate(position);
    painter->rotate(angle * 180.0 / M_PI);

    QPolygonF arrowHead;

    switch (type) {
        case ArrowType::Arrow:
            // Filled triangle arrow
            arrowHead << QPointF(-size, -size / 2)
                      << QPointF(0, 0)
                      << QPointF(-size, size / 2);
            painter->setBrush(color);
            painter->setPen(Qt::NoPen);
            painter->drawPolygon(arrowHead);
            break;

        case ArrowType::OpenArrow:
            // Open arrow (just lines)
            arrowHead << QPointF(-size, -size / 2)
                      << QPointF(0, 0)
                      << QPointF(-size, size / 2);
            painter->setBrush(Qt::NoBrush);
            painter->setPen(QPen(color, 1.5));
            painter->drawPolyline(arrowHead);
            break;

        case ArrowType::Circle:
            painter->setBrush(color);
            painter->setPen(Qt::NoPen);
            painter->drawEllipse(QPointF(-size / 2, 0), size / 2, size / 2);
            break;

        case ArrowType::Square:
            painter->setBrush(color);
            painter->setPen(Qt::NoPen);
            painter->drawRect(QRectF(-size, -size / 2, size, size));
            break;

        case ArrowType::Diamond:
            arrowHead << QPointF(-size, 0)
                      << QPointF(-size / 2, -size / 2)
                      << QPointF(0, 0)
                      << QPointF(-size / 2, size / 2);
            painter->setBrush(color);
            painter->setPen(Qt::NoPen);
            painter->drawPolygon(arrowHead);
            break;

        default:
            break;
    }

    painter->restore();
}

void ShapeFrameItem::paintDesignElement(QPainter* painter, const QRectF& rect, const QStyleOptionGraphicsItem* option) {
    ShapeFrame* sf = shapeFrame();
    if (!sf) return;

    painter->setRenderHint(QPainter::Antialiasing);

    // Draw background
    Fill fill = sf->fill();
    if (fill.isVisible()) {
        painter->setBrush(QBrush(fill.color));
    } else {
        painter->setBrush(QBrush(QColor(250, 250, 255)));
    }

    Stroke stroke = sf->stroke();
    if (stroke.isVisible()) {
        painter->setPen(QPen(stroke.color, stroke.width, stroke.style));
    } else {
        painter->setPen(QPen(QColor(150, 150, 200), 1, Qt::DotLine));
    }
    painter->drawRect(rect);

    // Get element name and LaTeX code
    QString elementName = sf->elementName();
    QString latexCode = sf->customLatex();

    // Draw a simplified visual representation based on the LaTeX code
    painter->setPen(QPen(Qt::darkBlue, 2));
    painter->setBrush(Qt::NoBrush);

    QRectF innerRect = rect.adjusted(8, 8, -8, -8);
    QPointF center = innerRect.center();

    // Parse LaTeX code to determine what to draw
    if (latexCode.contains("\\int") || elementName.contains("Integral")) {
        // Draw integral symbol
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.6, 48.0)));
        painter->drawText(innerRect, Qt::AlignCenter, QString::fromUtf8("\u222B"));
    }
    else if (latexCode.contains("\\sum") || elementName.contains("Summation")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.6, 48.0)));
        painter->drawText(innerRect, Qt::AlignCenter, QString::fromUtf8("\u03A3"));
    }
    else if (latexCode.contains("\\prod") || elementName.contains("Product")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.6, 48.0)));
        painter->drawText(innerRect, Qt::AlignCenter, QString::fromUtf8("\u03A0"));
    }
    else if (latexCode.contains("\\frac") || elementName.contains("Fraction")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.4, 24.0)));
        painter->drawText(innerRect.adjusted(0, 0, 0, -innerRect.height()/2), Qt::AlignCenter, "a");
        painter->drawLine(innerRect.left() + 10, center.y(), innerRect.right() - 10, center.y());
        painter->drawText(innerRect.adjusted(0, innerRect.height()/2, 0, 0), Qt::AlignCenter, "b");
    }
    else if (latexCode.contains("\\sqrt") || elementName.contains("Root")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.5, 32.0)));
        painter->drawText(innerRect, Qt::AlignCenter, QString::fromUtf8("\u221Ax"));
    }
    else if (latexCode.contains("\\lim") || elementName.contains("Limit")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.4, 24.0)));
        painter->drawText(innerRect, Qt::AlignCenter, "lim");
    }
    // Formulas
    else if (elementName.contains("Quadratic")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.25, 12.0)));
        painter->drawText(innerRect, Qt::AlignCenter, "x = (-b\u00B1\u221Ab\u00B2-4ac)/2a");
    }
    else if (elementName.contains("Pythagorean")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.4, 18.0)));
        painter->drawText(innerRect, Qt::AlignCenter, "a\u00B2 + b\u00B2 = c\u00B2");
    }
    else if (elementName.contains("Euler")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.4, 18.0)));
        painter->drawText(innerRect, Qt::AlignCenter, "e^i\u03C0 + 1 = 0");
    }
    else if (elementName.contains("E=mc") || elementName.contains("mc^2")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.5, 24.0)));
        painter->drawText(innerRect, Qt::AlignCenter, "E = mc\u00B2");
    }
    else if (elementName.contains("Derivative")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.3, 14.0)));
        painter->drawText(innerRect, Qt::AlignCenter, "df/dx = lim...");
    }
    else if (elementName.contains("Integral") && elementName.contains("Definite")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.3, 14.0)));
        painter->drawText(innerRect, Qt::AlignCenter, QString::fromUtf8("\u222B") + "f(x)dx");
    }
    else if (elementName.contains("Taylor")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.3, 14.0)));
        painter->drawText(innerRect, Qt::AlignCenter, QString::fromUtf8("f(x) = \u03A3..."));
    }
    else if (elementName.contains("Binomial")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.3, 14.0)));
        painter->drawText(innerRect, Qt::AlignCenter, "(a+b)^n = ...");
    }
    else if (elementName.contains("Matrix")) {
        // Draw matrix brackets
        painter->setPen(QPen(Qt::darkBlue, 2));
        painter->drawLine(innerRect.left() + 5, innerRect.top() + 5, innerRect.left() + 5, innerRect.bottom() - 5);
        painter->drawLine(innerRect.left() + 5, innerRect.top() + 5, innerRect.left() + 12, innerRect.top() + 5);
        painter->drawLine(innerRect.left() + 5, innerRect.bottom() - 5, innerRect.left() + 12, innerRect.bottom() - 5);
        painter->drawLine(innerRect.right() - 5, innerRect.top() + 5, innerRect.right() - 5, innerRect.bottom() - 5);
        painter->drawLine(innerRect.right() - 5, innerRect.top() + 5, innerRect.right() - 12, innerRect.top() + 5);
        painter->drawLine(innerRect.right() - 5, innerRect.bottom() - 5, innerRect.right() - 12, innerRect.bottom() - 5);
        // Draw dots inside
        painter->setFont(QFont("Arial", 10));
        painter->drawText(innerRect, Qt::AlignCenter, "a b\nc d");
    }
    else if (elementName.contains("Gaussian")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.3, 14.0)));
        painter->drawText(innerRect, Qt::AlignCenter, QString::fromUtf8("\u222Be^(-x\u00B2) = \u221A\u03C0"));
    }
    else if (elementName.contains("Schrodinger")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.3, 14.0)));
        painter->drawText(innerRect, Qt::AlignCenter, QString::fromUtf8("i\u0127\u2202\u03A8/\u2202t"));
    }
    else if (elementName.contains("Maxwell")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.3, 14.0)));
        painter->drawText(innerRect, Qt::AlignCenter, QString::fromUtf8("\u2207\u00B7E = \u03C1/\u03B5\u2080"));
    }
    else if (elementName.contains("Custom Formula") || elementName.contains("Formula")) {
        painter->setFont(QFont("Times New Roman", qMin(innerRect.height() * 0.4, 18.0)));
        painter->drawText(innerRect, Qt::AlignCenter, "f(x) = ?");
    }
    else if (latexCode.contains("->") || latexCode.contains("Arrow")) {
        // Draw arrow
        double y = center.y();
        painter->drawLine(innerRect.left(), y, innerRect.right() - 10, y);
        // Arrow head
        painter->drawLine(innerRect.right() - 20, y - 8, innerRect.right() - 10, y);
        painter->drawLine(innerRect.right() - 20, y + 8, innerRect.right() - 10, y);
    }
    else if (latexCode.contains("circle") || elementName.contains("Circle")) {
        double radius = qMin(innerRect.width(), innerRect.height()) / 2 - 5;
        painter->drawEllipse(center, radius, radius);
    }
    else if (latexCode.contains("rectangle") || elementName.contains("Rectangle") || elementName.contains("Rect")) {
        painter->drawRect(innerRect.adjusted(5, 5, -5, -5));
    }
    else if (latexCode.contains("-- cycle") || elementName.contains("Triangle")) {
        QPolygonF triangle;
        triangle << QPointF(center.x(), innerRect.top() + 5)
                 << QPointF(innerRect.right() - 5, innerRect.bottom() - 5)
                 << QPointF(innerRect.left() + 5, innerRect.bottom() - 5);
        painter->drawPolygon(triangle);
    }
    else if (elementName.contains("Diamond")) {
        QPolygonF diamond;
        diamond << QPointF(center.x(), innerRect.top() + 5)
                << QPointF(innerRect.right() - 5, center.y())
                << QPointF(center.x(), innerRect.bottom() - 5)
                << QPointF(innerRect.left() + 5, center.y());
        painter->drawPolygon(diamond);
    }
    else if (elementName.contains("Star") || latexCode.contains("foreach")) {
        // Draw star
        int points = 5;
        double outerR = qMin(innerRect.width(), innerRect.height()) / 2 - 5;
        double innerR = outerR * 0.4;
        QPolygonF star;
        for (int i = 0; i < points * 2; ++i) {
            double angle = i * M_PI / points - M_PI / 2;
            double r = (i % 2 == 0) ? outerR : innerR;
            star << QPointF(center.x() + r * cos(angle), center.y() + r * sin(angle));
        }
        painter->drawPolygon(star);
    }
    else if (latexCode.contains("node") || elementName.contains("Box") || elementName.contains("Flowchart")) {
        painter->drawRoundedRect(innerRect.adjusted(5, 10, -5, -10), 5, 5);
        painter->setFont(QFont("Arial", 8));
        painter->drawText(innerRect, Qt::AlignCenter, "...");
    }
    else if (elementName.contains("Ellipse") || elementName.contains("Oval") || elementName.contains("Terminal")) {
        painter->drawEllipse(innerRect.adjusted(5, 10, -5, -10));
    }
    else if (latexCode.contains("brace") || elementName.contains("Brace")) {
        // Draw brace
        QPainterPath path;
        double y = center.y();
        path.moveTo(innerRect.left() + 5, y + 10);
        path.quadTo(innerRect.left() + 15, y + 10, innerRect.left() + 15, y);
        path.quadTo(innerRect.left() + 15, y - 10, center.x(), y - 15);
        path.quadTo(innerRect.right() - 15, y - 10, innerRect.right() - 15, y);
        path.quadTo(innerRect.right() - 15, y + 10, innerRect.right() - 5, y + 10);
        painter->drawPath(path);
    }
    else if (latexCode.contains("snake") || latexCode.contains("zigzag") || elementName.contains("Wavy") || elementName.contains("Zigzag")) {
        // Draw wavy line
        QPainterPath path;
        path.moveTo(innerRect.left() + 5, center.y());
        for (double x = innerRect.left() + 5; x < innerRect.right() - 5; x += 15) {
            path.quadTo(x + 7.5, center.y() - 8, x + 15, center.y());
        }
        painter->drawPath(path);
    }
    else if (latexCode.contains("coil") || elementName.contains("Coil") || elementName.contains("Spring")) {
        // Draw coil/spring
        QPainterPath path;
        path.moveTo(innerRect.left() + 5, center.y());
        for (double x = innerRect.left() + 5; x < innerRect.right() - 15; x += 10) {
            path.cubicTo(x + 2, center.y() - 12, x + 8, center.y() + 12, x + 10, center.y());
        }
        painter->drawPath(path);
    }
    else if (latexCode.contains("vec") || elementName.contains("Vector")) {
        // Draw vector arrow
        painter->setPen(QPen(Qt::red, 3));
        painter->drawLine(innerRect.bottomLeft() + QPointF(10, -10), innerRect.topRight() + QPointF(-15, 15));
        QPointF tip = innerRect.topRight() + QPointF(-15, 15);
        painter->drawLine(tip, tip + QPointF(-10, 5));
        painter->drawLine(tip, tip + QPointF(-5, 10));
    }
    else if (elementName.contains("Benzene") || elementName.contains("Hexagon")) {
        // Draw hexagon
        QPolygonF hex;
        double r = qMin(innerRect.width(), innerRect.height()) / 2 - 5;
        for (int i = 0; i < 6; ++i) {
            double angle = i * M_PI / 3 - M_PI / 6;
            hex << QPointF(center.x() + r * cos(angle), center.y() + r * sin(angle));
        }
        painter->drawPolygon(hex);
        // Inner circle for benzene
        if (elementName.contains("Benzene")) {
            painter->drawEllipse(center, r * 0.5, r * 0.5);
        }
    }
    else if (latexCode.contains("dashed")) {
        painter->setPen(QPen(Qt::darkBlue, 2, Qt::DashLine));
        painter->drawLine(innerRect.left() + 5, center.y(), innerRect.right() - 5, center.y());
    }
    else if (latexCode.contains("dotted")) {
        painter->setPen(QPen(Qt::darkBlue, 2, Qt::DotLine));
        painter->drawLine(innerRect.left() + 5, center.y(), innerRect.right() - 5, center.y());
    }
    else {
        // Default: draw element name
        painter->setFont(QFont("Arial", qMin(innerRect.height() * 0.25, 14.0)));
        painter->setPen(Qt::darkGray);
        painter->drawText(innerRect, Qt::AlignCenter | Qt::TextWordWrap, elementName);
    }

    // Draw "TikZ" label in corner to indicate it's a LaTeX element
    painter->setFont(QFont("Arial", 8));
    painter->setPen(QColor(100, 100, 150));
    painter->drawText(rect.adjusted(4, 2, -4, -2), Qt::AlignTop | Qt::AlignRight, "TikZ");

    // Draw selection handles if selected
    if (option->state & QStyle::State_Selected) {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(Qt::blue, 1, Qt::SolidLine));
        painter->drawRect(rect);
        paintSelectionHandles(painter);
    }
}

} // namespace fklatex
