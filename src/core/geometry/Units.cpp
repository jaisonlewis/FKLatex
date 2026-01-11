#include "Units.h"

namespace fklatex {

double UnitConverter::toPoints(double value, Unit from) {
    switch (from) {
        case Unit::Points:
            return value;
        case Unit::Picas:
            return value * POINTS_PER_PICA;
        case Unit::Millimeters:
            return value * POINTS_PER_MM;
        case Unit::Centimeters:
            return value * POINTS_PER_CM;
        case Unit::Inches:
            return value * POINTS_PER_INCH;
    }
    return value;
}

double UnitConverter::fromPoints(double points, Unit to) {
    switch (to) {
        case Unit::Points:
            return points;
        case Unit::Picas:
            return points / POINTS_PER_PICA;
        case Unit::Millimeters:
            return points / POINTS_PER_MM;
        case Unit::Centimeters:
            return points / POINTS_PER_CM;
        case Unit::Inches:
            return points / POINTS_PER_INCH;
    }
    return points;
}

QString UnitConverter::unitSuffix(Unit unit) {
    switch (unit) {
        case Unit::Points:      return "pt";
        case Unit::Picas:       return "pc";
        case Unit::Millimeters: return "mm";
        case Unit::Centimeters: return "cm";
        case Unit::Inches:      return "in";
    }
    return "pt";
}

int UnitConverter::decimalsForUnit(Unit unit) {
    switch (unit) {
        case Unit::Points:      return 1;
        case Unit::Picas:       return 2;
        case Unit::Millimeters: return 2;
        case Unit::Centimeters: return 3;
        case Unit::Inches:      return 4;
    }
    return 2;
}

Unit UnitConverter::unitFromString(const QString& str) {
    QString lower = str.toLower().trimmed();
    if (lower == "pt" || lower == "points") return Unit::Points;
    if (lower == "pc" || lower == "picas") return Unit::Picas;
    if (lower == "mm" || lower == "millimeters") return Unit::Millimeters;
    if (lower == "cm" || lower == "centimeters") return Unit::Centimeters;
    if (lower == "in" || lower == "inches") return Unit::Inches;
    return Unit::Points;
}

QString UnitConverter::unitToString(Unit unit) {
    switch (unit) {
        case Unit::Points:      return "points";
        case Unit::Picas:       return "picas";
        case Unit::Millimeters: return "millimeters";
        case Unit::Centimeters: return "centimeters";
        case Unit::Inches:      return "inches";
    }
    return "points";
}

} // namespace fklatex
