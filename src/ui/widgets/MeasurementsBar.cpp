#include "MeasurementsBar.h"
#include "../../core/frames/Frame.h"
#include <QHBoxLayout>
#include <QLabel>

namespace fklatex {

MeasurementsBar::MeasurementsBar(QWidget* parent)
    : QWidget(parent)
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(4, 2, 4, 2);
    layout->setSpacing(8);

    // X position
    layout->addWidget(new QLabel("X:"));
    m_xSpin = new QDoubleSpinBox(this);
    m_xSpin->setRange(-10000, 10000);
    m_xSpin->setDecimals(2);
    m_xSpin->setSuffix(" mm");
    m_xSpin->setFixedWidth(90);
    layout->addWidget(m_xSpin);

    // Y position
    layout->addWidget(new QLabel("Y:"));
    m_ySpin = new QDoubleSpinBox(this);
    m_ySpin->setRange(-10000, 10000);
    m_ySpin->setDecimals(2);
    m_ySpin->setSuffix(" mm");
    m_ySpin->setFixedWidth(90);
    layout->addWidget(m_ySpin);

    layout->addSpacing(16);

    // Width
    layout->addWidget(new QLabel("W:"));
    m_wSpin = new QDoubleSpinBox(this);
    m_wSpin->setRange(0.1, 10000);
    m_wSpin->setDecimals(2);
    m_wSpin->setSuffix(" mm");
    m_wSpin->setFixedWidth(90);
    layout->addWidget(m_wSpin);

    // Height
    layout->addWidget(new QLabel("H:"));
    m_hSpin = new QDoubleSpinBox(this);
    m_hSpin->setRange(0.1, 10000);
    m_hSpin->setDecimals(2);
    m_hSpin->setSuffix(" mm");
    m_hSpin->setFixedWidth(90);
    layout->addWidget(m_hSpin);

    layout->addSpacing(16);

    // Rotation
    layout->addWidget(new QLabel("\u2220"));  // Angle symbol
    m_rotationSpin = new QDoubleSpinBox(this);
    m_rotationSpin->setRange(-360, 360);
    m_rotationSpin->setDecimals(1);
    m_rotationSpin->setSuffix(QString::fromUtf8("\u00B0"));  // Degree symbol
    m_rotationSpin->setFixedWidth(70);
    layout->addWidget(m_rotationSpin);

    layout->addStretch();

    // Zoom
    layout->addWidget(new QLabel("Zoom:"));
    m_zoomCombo = new QComboBox(this);
    m_zoomCombo->addItem("25%", 0.25);
    m_zoomCombo->addItem("50%", 0.50);
    m_zoomCombo->addItem("75%", 0.75);
    m_zoomCombo->addItem("100%", 1.0);
    m_zoomCombo->addItem("150%", 1.5);
    m_zoomCombo->addItem("200%", 2.0);
    m_zoomCombo->addItem("400%", 4.0);
    m_zoomCombo->setCurrentIndex(3);  // 100%
    m_zoomCombo->setFixedWidth(80);
    layout->addWidget(m_zoomCombo);

    // Connect signals
    connect(m_xSpin, &QDoubleSpinBox::editingFinished, this, &MeasurementsBar::onXChanged);
    connect(m_ySpin, &QDoubleSpinBox::editingFinished, this, &MeasurementsBar::onYChanged);
    connect(m_wSpin, &QDoubleSpinBox::editingFinished, this, &MeasurementsBar::onWidthChanged);
    connect(m_hSpin, &QDoubleSpinBox::editingFinished, this, &MeasurementsBar::onHeightChanged);
    connect(m_rotationSpin, &QDoubleSpinBox::editingFinished, this, &MeasurementsBar::onRotationChanged);
    connect(m_zoomCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MeasurementsBar::onZoomChanged);

    clearSelection();
}

void MeasurementsBar::setSelection(const QList<Frame*>& frames) {
    m_selection = frames;

    if (frames.isEmpty()) {
        clearSelection();
        return;
    }

    m_xSpin->setEnabled(true);
    m_ySpin->setEnabled(true);
    m_wSpin->setEnabled(true);
    m_hSpin->setEnabled(true);
    m_rotationSpin->setEnabled(true);

    if (frames.size() == 1) {
        updateFromFrame(frames.first());
    } else {
        // Multiple selection - show common values or leave empty
        m_updating = true;
        m_xSpin->clear();
        m_ySpin->clear();
        m_wSpin->clear();
        m_hSpin->clear();
        m_rotationSpin->clear();
        m_updating = false;
    }
}

void MeasurementsBar::setZoom(double zoom) {
    m_updating = true;
    for (int i = 0; i < m_zoomCombo->count(); ++i) {
        if (qAbs(m_zoomCombo->itemData(i).toDouble() - zoom) < 0.01) {
            m_zoomCombo->setCurrentIndex(i);
            break;
        }
    }
    m_updating = false;
}

void MeasurementsBar::clearSelection() {
    m_selection.clear();
    m_updating = true;

    m_xSpin->setValue(0);
    m_ySpin->setValue(0);
    m_wSpin->setValue(0);
    m_hSpin->setValue(0);
    m_rotationSpin->setValue(0);

    m_xSpin->setEnabled(false);
    m_ySpin->setEnabled(false);
    m_wSpin->setEnabled(false);
    m_hSpin->setEnabled(false);
    m_rotationSpin->setEnabled(false);

    m_updating = false;
}

void MeasurementsBar::updateFromFrame(Frame* frame) {
    if (!frame) return;

    m_updating = true;

    QRectF geom = frame->geometry();
    // Convert from points to mm (1 point = 0.352778 mm)
    double ptToMm = 0.352778;

    setSpinBoxValue(m_xSpin, geom.x() * ptToMm);
    setSpinBoxValue(m_ySpin, geom.y() * ptToMm);
    setSpinBoxValue(m_wSpin, geom.width() * ptToMm);
    setSpinBoxValue(m_hSpin, geom.height() * ptToMm);
    setSpinBoxValue(m_rotationSpin, frame->rotation());

    m_updating = false;
}

void MeasurementsBar::setSpinBoxValue(QDoubleSpinBox* spinBox, double value) {
    spinBox->blockSignals(true);
    spinBox->setValue(value);
    spinBox->blockSignals(false);
}

void MeasurementsBar::onXChanged() {
    if (m_updating || m_selection.isEmpty()) return;
    double mmToPt = 2.834645669;  // 1 mm = 2.834645669 points
    emit xChanged(m_xSpin->value() * mmToPt);
}

void MeasurementsBar::onYChanged() {
    if (m_updating || m_selection.isEmpty()) return;
    double mmToPt = 2.834645669;
    emit yChanged(m_ySpin->value() * mmToPt);
}

void MeasurementsBar::onWidthChanged() {
    if (m_updating || m_selection.isEmpty()) return;
    double mmToPt = 2.834645669;
    emit widthChanged(m_wSpin->value() * mmToPt);
}

void MeasurementsBar::onHeightChanged() {
    if (m_updating || m_selection.isEmpty()) return;
    double mmToPt = 2.834645669;
    emit heightChanged(m_hSpin->value() * mmToPt);
}

void MeasurementsBar::onRotationChanged() {
    if (m_updating || m_selection.isEmpty()) return;
    emit rotationChanged(m_rotationSpin->value());
}

void MeasurementsBar::onZoomChanged(int index) {
    if (m_updating) return;
    double zoom = m_zoomCombo->itemData(index).toDouble();
    emit zoomChanged(zoom);
}

} // namespace fklatex
