#ifndef FKLATEX_UNITS_H
#define FKLATEX_UNITS_H

#include <QString>
#include <QColor>
#include <QPen>

namespace fklatex {

enum class Unit {
    Points,      // 1/72 inch (base unit)
    Picas,       // 12 points
    Millimeters,
    Centimeters,
    Inches
};

class UnitConverter {
public:
    // Convert from any unit to points (internal unit)
    static double toPoints(double value, Unit from);

    // Convert from points to any unit
    static double fromPoints(double points, Unit to);

    // Get unit suffix for display
    static QString unitSuffix(Unit unit);

    // Get number of decimal places appropriate for unit
    static int decimalsForUnit(Unit unit);

    // Parse unit from string
    static Unit unitFromString(const QString& str);

    // Unit to string
    static QString unitToString(Unit unit);

private:
    // Points per unit conversion factors
    static constexpr double POINTS_PER_INCH = 72.0;
    static constexpr double POINTS_PER_MM = 72.0 / 25.4;
    static constexpr double POINTS_PER_CM = 72.0 / 2.54;
    static constexpr double POINTS_PER_PICA = 12.0;
};

// Margin structure used throughout the application
struct Margins {
    double top = 0;
    double bottom = 0;
    double left = 0;
    double right = 0;

    Margins() = default;
    Margins(double t, double b, double l, double r)
        : top(t), bottom(b), left(l), right(r) {}
    Margins(double all) : top(all), bottom(all), left(all), right(all) {}

    bool operator==(const Margins& other) const {
        return top == other.top && bottom == other.bottom &&
               left == other.left && right == other.right;
    }
};

// Arrow/line ending types
enum class ArrowType {
    None,
    Arrow,       // Simple arrow
    OpenArrow,   // Open arrow (not filled)
    Circle,      // Circle at end
    Square,      // Square at end
    Diamond      // Diamond shape
};

// Stroke properties
struct Stroke {
    double width = 0;
    QColor color = Qt::black;
    Qt::PenStyle style = Qt::SolidLine;
    ArrowType startArrow = ArrowType::None;
    ArrowType endArrow = ArrowType::None;
    double arrowScale = 1.0;  // Scale factor for arrow size

    bool isVisible() const { return width > 0 && color.alpha() > 0; }
    bool hasArrows() const { return startArrow != ArrowType::None || endArrow != ArrowType::None; }
};

// Fill properties
struct Fill {
    enum class Type { None, Solid, LinearGradient, RadialGradient };
    Type type = Type::None;
    QColor color = Qt::white;
    QColor gradientEndColor = Qt::black;  // Second color for gradients
    double gradientAngle = 0;  // Angle in degrees for linear gradient (0 = left to right)

    bool isVisible() const { return type != Type::None && color.alpha() > 0; }
    bool isGradient() const { return type == Type::LinearGradient || type == Type::RadialGradient; }
};

// Drop shadow properties
struct DropShadow {
    bool enabled = false;
    QColor color = QColor(0, 0, 0, 128);  // Semi-transparent black
    double offsetX = 4;  // Points
    double offsetY = 4;  // Points
    double blur = 8;     // Points (blur radius)

    bool isVisible() const { return enabled && color.alpha() > 0; }
};

} // namespace fklatex

#endif // FKLATEX_UNITS_H
