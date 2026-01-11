#ifndef FKLATEX_MEASUREMENTSBAR_H
#define FKLATEX_MEASUREMENTSBAR_H

#include <QWidget>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QComboBox>

namespace fklatex {

class Frame;

class MeasurementsBar : public QWidget {
    Q_OBJECT

public:
    explicit MeasurementsBar(QWidget* parent = nullptr);
    ~MeasurementsBar() override = default;

    void setSelection(const QList<Frame*>& frames);
    void setZoom(double zoom);
    void clearSelection();

signals:
    void xChanged(double x);
    void yChanged(double y);
    void widthChanged(double w);
    void heightChanged(double h);
    void rotationChanged(double angle);
    void zoomChanged(double zoom);

private slots:
    void onXChanged();
    void onYChanged();
    void onWidthChanged();
    void onHeightChanged();
    void onRotationChanged();
    void onZoomChanged(int index);

private:
    void updateFromFrame(Frame* frame);
    void setSpinBoxValue(QDoubleSpinBox* spinBox, double value);

    QDoubleSpinBox* m_xSpin;
    QDoubleSpinBox* m_ySpin;
    QDoubleSpinBox* m_wSpin;
    QDoubleSpinBox* m_hSpin;
    QDoubleSpinBox* m_rotationSpin;
    QComboBox* m_zoomCombo;

    QList<Frame*> m_selection;
    bool m_updating = false;
};

} // namespace fklatex

#endif // FKLATEX_MEASUREMENTSBAR_H
