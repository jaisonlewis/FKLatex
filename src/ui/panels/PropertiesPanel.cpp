#include "PropertiesPanel.h"
#include "../../core/frames/Frame.h"
#include "../../core/frames/TextFrame.h"
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QStackedWidget>
#include <QGroupBox>

namespace fklatex {

PropertiesPanel::PropertiesPanel(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(4, 4, 4, 4);

    m_stack = new QStackedWidget(this);

    // No selection widget
    m_noSelectionWidget = new QWidget();
    QVBoxLayout* noSelLayout = new QVBoxLayout(m_noSelectionWidget);
    QLabel* noSelLabel = new QLabel(tr("No selection"));
    noSelLabel->setAlignment(Qt::AlignCenter);
    noSelLayout->addWidget(noSelLabel);
    noSelLayout->addStretch();
    m_stack->addWidget(m_noSelectionWidget);

    // Frame properties widget
    m_framePropertiesWidget = new QWidget();
    QVBoxLayout* propsLayout = new QVBoxLayout(m_framePropertiesWidget);

    // Geometry group
    QGroupBox* geomGroup = new QGroupBox(tr("Geometry"));
    QFormLayout* geomLayout = new QFormLayout(geomGroup);

    m_xSpin = new QDoubleSpinBox();
    m_xSpin->setRange(-10000, 10000);
    m_xSpin->setSuffix(" pt");
    m_xSpin->setDecimals(2);
    geomLayout->addRow(tr("X:"), m_xSpin);

    m_ySpin = new QDoubleSpinBox();
    m_ySpin->setRange(-10000, 10000);
    m_ySpin->setSuffix(" pt");
    m_ySpin->setDecimals(2);
    geomLayout->addRow(tr("Y:"), m_ySpin);

    m_widthSpin = new QDoubleSpinBox();
    m_widthSpin->setRange(1, 10000);
    m_widthSpin->setSuffix(" pt");
    m_widthSpin->setDecimals(2);
    geomLayout->addRow(tr("Width:"), m_widthSpin);

    m_heightSpin = new QDoubleSpinBox();
    m_heightSpin->setRange(1, 10000);
    m_heightSpin->setSuffix(" pt");
    m_heightSpin->setDecimals(2);
    geomLayout->addRow(tr("Height:"), m_heightSpin);

    m_rotationSpin = new QDoubleSpinBox();
    m_rotationSpin->setRange(0, 360);
    m_rotationSpin->setSuffix(QString::fromUtf8("\302\260")); // degree symbol
    m_rotationSpin->setDecimals(1);
    m_rotationSpin->setWrapping(true);
    geomLayout->addRow(tr("Rotation:"), m_rotationSpin);

    propsLayout->addWidget(geomGroup);

    // Text properties group (shown only for text frames)
    m_textGroup = new QGroupBox(tr("Text Layout"));
    QFormLayout* textLayout = new QFormLayout(m_textGroup);

    m_columnsSpin = new QSpinBox();
    m_columnsSpin->setRange(1, 10);
    m_columnsSpin->setValue(1);
    textLayout->addRow(tr("Columns:"), m_columnsSpin);

    m_columnGutterSpin = new QDoubleSpinBox();
    m_columnGutterSpin->setRange(0, 100);
    m_columnGutterSpin->setSuffix(" pt");
    m_columnGutterSpin->setDecimals(1);
    m_columnGutterSpin->setValue(12);
    textLayout->addRow(tr("Gutter:"), m_columnGutterSpin);

    propsLayout->addWidget(m_textGroup);
    m_textGroup->hide();  // Hidden by default, shown for text frames

    // Effects group
    QGroupBox* effectsGroup = new QGroupBox(tr("Effects"));
    QFormLayout* effectsLayout = new QFormLayout(effectsGroup);

    m_opacitySpin = new QDoubleSpinBox();
    m_opacitySpin->setRange(0, 100);
    m_opacitySpin->setSuffix(" %");
    m_opacitySpin->setDecimals(0);
    m_opacitySpin->setValue(100);
    effectsLayout->addRow(tr("Opacity:"), m_opacitySpin);

    propsLayout->addWidget(effectsGroup);
    propsLayout->addStretch();

    m_stack->addWidget(m_framePropertiesWidget);

    mainLayout->addWidget(m_stack);

    // Connect signals
    connect(m_xSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &PropertiesPanel::onXChanged);
    connect(m_ySpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &PropertiesPanel::onYChanged);
    connect(m_widthSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &PropertiesPanel::onWidthChanged);
    connect(m_heightSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &PropertiesPanel::onHeightChanged);
    connect(m_rotationSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &PropertiesPanel::onRotationChanged);
    connect(m_columnsSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &PropertiesPanel::onColumnsChanged);
    connect(m_columnGutterSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &PropertiesPanel::onColumnGutterChanged);
    connect(m_opacitySpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &PropertiesPanel::onOpacityChanged);
}

void PropertiesPanel::setSelection(const QList<Frame*>& frames) {
    m_selection = frames;

    if (frames.isEmpty()) {
        m_stack->setCurrentWidget(m_noSelectionWidget);
    } else {
        m_stack->setCurrentWidget(m_framePropertiesWidget);
        updateFromSelection();
    }
}

void PropertiesPanel::clearSelection() {
    m_selection.clear();
    m_stack->setCurrentWidget(m_noSelectionWidget);
}

void PropertiesPanel::updateFromSelection() {
    if (m_selection.isEmpty()) return;

    blockSignals(true);

    Frame* first = m_selection.first();

    m_xSpin->setValue(first->x());
    m_ySpin->setValue(first->y());
    m_widthSpin->setValue(first->width());
    m_heightSpin->setValue(first->height());
    m_rotationSpin->setValue(first->rotation());
    m_opacitySpin->setValue(first->opacity() * 100);

    // Show/hide text-specific controls
    if (first->type() == Frame::Type::Text) {
        TextFrame* tf = static_cast<TextFrame*>(first);
        m_textGroup->show();
        m_columnsSpin->setValue(tf->columns());
        m_columnGutterSpin->setValue(tf->columnGutter());
    } else {
        m_textGroup->hide();
    }

    blockSignals(false);
}

void PropertiesPanel::blockSignals(bool block) {
    m_xSpin->blockSignals(block);
    m_ySpin->blockSignals(block);
    m_widthSpin->blockSignals(block);
    m_heightSpin->blockSignals(block);
    m_rotationSpin->blockSignals(block);
    m_columnsSpin->blockSignals(block);
    m_columnGutterSpin->blockSignals(block);
    m_opacitySpin->blockSignals(block);
}

void PropertiesPanel::onXChanged(double value) {
    for (Frame* frame : m_selection) {
        frame->setX(value);
    }
}

void PropertiesPanel::onYChanged(double value) {
    for (Frame* frame : m_selection) {
        frame->setY(value);
    }
}

void PropertiesPanel::onWidthChanged(double value) {
    for (Frame* frame : m_selection) {
        frame->setWidth(value);
    }
}

void PropertiesPanel::onHeightChanged(double value) {
    for (Frame* frame : m_selection) {
        frame->setHeight(value);
    }
}

void PropertiesPanel::onRotationChanged(double value) {
    for (Frame* frame : m_selection) {
        frame->setRotation(value);
    }
}

void PropertiesPanel::onColumnsChanged(int value) {
    for (Frame* frame : m_selection) {
        if (frame->type() == Frame::Type::Text) {
            TextFrame* tf = static_cast<TextFrame*>(frame);
            tf->setColumns(value);
        }
    }
}

void PropertiesPanel::onColumnGutterChanged(double value) {
    for (Frame* frame : m_selection) {
        if (frame->type() == Frame::Type::Text) {
            TextFrame* tf = static_cast<TextFrame*>(frame);
            tf->setColumnGutter(value);
        }
    }
}

void PropertiesPanel::onOpacityChanged(double value) {
    for (Frame* frame : m_selection) {
        frame->setOpacity(value / 100.0);
    }
}

} // namespace fklatex
