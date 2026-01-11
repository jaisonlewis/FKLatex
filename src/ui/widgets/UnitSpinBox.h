#ifndef FKLATEX_UNITSPINBOX_H
#define FKLATEX_UNITSPINBOX_H

#include <QDoubleSpinBox>
#include "../../core/geometry/Units.h"

namespace fklatex {

class UnitSpinBox : public QDoubleSpinBox {
    Q_OBJECT

public:
    explicit UnitSpinBox(QWidget* parent = nullptr);
    ~UnitSpinBox() override = default;

    // Current display unit
    Unit unit() const { return m_unit; }
    void setUnit(Unit unit);

    // Value in points (internal unit)
    double valueInPoints() const;
    void setValueInPoints(double points);

signals:
    void valueInPointsChanged(double points);

protected:
    QString textFromValue(double value) const override;
    double valueFromText(const QString& text) const override;

private slots:
    void onValueChanged(double value);

private:
    void updateSuffix();

    Unit m_unit = Unit::Points;
};

} // namespace fklatex

#endif // FKLATEX_UNITSPINBOX_H
