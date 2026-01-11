#include "UnitSpinBox.h"

namespace fklatex {

UnitSpinBox::UnitSpinBox(QWidget* parent)
    : QDoubleSpinBox(parent)
{
    setRange(-10000, 10000);
    setDecimals(2);
    updateSuffix();

    connect(this, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &UnitSpinBox::onValueChanged);
}

void UnitSpinBox::setUnit(Unit unit) {
    if (m_unit != unit) {
        double points = valueInPoints();
        m_unit = unit;
        setDecimals(UnitConverter::decimalsForUnit(unit));
        updateSuffix();
        setValueInPoints(points);
    }
}

double UnitSpinBox::valueInPoints() const {
    return UnitConverter::toPoints(value(), m_unit);
}

void UnitSpinBox::setValueInPoints(double points) {
    blockSignals(true);
    setValue(UnitConverter::fromPoints(points, m_unit));
    blockSignals(false);
}

QString UnitSpinBox::textFromValue(double value) const {
    return QDoubleSpinBox::textFromValue(value);
}

double UnitSpinBox::valueFromText(const QString& text) const {
    return QDoubleSpinBox::valueFromText(text);
}

void UnitSpinBox::onValueChanged(double value) {
    Q_UNUSED(value)
    emit valueInPointsChanged(valueInPoints());
}

void UnitSpinBox::updateSuffix() {
    setSuffix(" " + UnitConverter::unitSuffix(m_unit));
}

} // namespace fklatex
