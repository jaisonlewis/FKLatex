#include "ColorStrokeBar.h"
#include "../../core/frames/Frame.h"
#include "../../core/frames/TextFrame.h"
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QColorDialog>
#include <QMouseEvent>

namespace fklatex {

// ColorButton implementation
ColorButton::ColorButton(QWidget* parent)
    : QToolButton(parent)
{
    setFixedSize(28, 28);
    setCursor(Qt::PointingHandCursor);
}

void ColorButton::setColor(const QColor& color) {
    if (m_color != color) {
        m_color = color;
        update();
        emit colorChanged(color);
    }
}

void ColorButton::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event)
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // Draw border
    p.setPen(QPen(Qt::gray, 1));
    p.setBrush(Qt::white);
    p.drawRect(2, 2, width() - 4, height() - 4);

    // Draw color swatch
    if (m_color.alpha() > 0) {
        p.setBrush(m_color);
        p.drawRect(4, 4, width() - 8, height() - 8);
    } else {
        // Draw "no color" indicator (red diagonal line)
        p.setPen(QPen(Qt::red, 2));
        p.drawLine(4, height() - 4, width() - 4, 4);
    }
}

void ColorButton::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        QColor newColor = QColorDialog::getColor(m_color, this, tr("Select Color"),
                                                  QColorDialog::ShowAlphaChannel);
        if (newColor.isValid()) {
            setColor(newColor);
        }
    }
    QToolButton::mousePressEvent(event);
}

// ColorStrokeBar implementation
ColorStrokeBar::ColorStrokeBar(QWidget* parent)
    : QWidget(parent)
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(4, 2, 4, 2);
    layout->setSpacing(6);

    // Fill section
    layout->addWidget(new QLabel(tr("Fill:")));

    // Fill type combo
    m_fillTypeCombo = new QComboBox(this);
    m_fillTypeCombo->addItem(tr("None"), 0);
    m_fillTypeCombo->addItem(tr("Solid"), 1);
    m_fillTypeCombo->addItem(tr("Linear"), 2);
    m_fillTypeCombo->addItem(tr("Radial"), 3);
    m_fillTypeCombo->setFixedWidth(70);
    m_fillTypeCombo->setToolTip(tr("Fill Type"));
    layout->addWidget(m_fillTypeCombo);

    m_fillColorBtn = new ColorButton(this);
    m_fillColorBtn->setToolTip(tr("Fill Color (Start Color for Gradients)"));
    layout->addWidget(m_fillColorBtn);

    m_gradientEndColorBtn = new ColorButton(this);
    m_gradientEndColorBtn->setToolTip(tr("Gradient End Color"));
    m_gradientEndColorBtn->setColor(Qt::black);
    layout->addWidget(m_gradientEndColorBtn);

    // Gradient angle spinner
    m_gradientAngleSpin = new QDoubleSpinBox(this);
    m_gradientAngleSpin->setRange(0, 360);
    m_gradientAngleSpin->setDecimals(0);
    m_gradientAngleSpin->setSuffix(QString::fromUtf8("\u00B0"));  // Degree symbol
    m_gradientAngleSpin->setValue(0);
    m_gradientAngleSpin->setFixedWidth(55);
    m_gradientAngleSpin->setToolTip(tr("Gradient Angle"));
    layout->addWidget(m_gradientAngleSpin);

    m_noFillBtn = new QToolButton(this);
    m_noFillBtn->setText(QString::fromUtf8("\u2205"));  // Empty set symbol
    m_noFillBtn->setToolTip(tr("No Fill"));
    m_noFillBtn->setFixedSize(24, 24);
    layout->addWidget(m_noFillBtn);

    layout->addSpacing(12);

    // Stroke section
    layout->addWidget(new QLabel(tr("Stroke:")));

    m_strokeColorBtn = new ColorButton(this);
    m_strokeColorBtn->setToolTip(tr("Stroke Color"));
    layout->addWidget(m_strokeColorBtn);

    m_noStrokeBtn = new QToolButton(this);
    m_noStrokeBtn->setText(QString::fromUtf8("\u2205"));
    m_noStrokeBtn->setToolTip(tr("No Stroke"));
    m_noStrokeBtn->setFixedSize(24, 24);
    layout->addWidget(m_noStrokeBtn);

    // Stroke width
    layout->addWidget(new QLabel(tr("Width:")));
    m_strokeWidthSpin = new QDoubleSpinBox(this);
    m_strokeWidthSpin->setRange(0.1, 100);
    m_strokeWidthSpin->setDecimals(1);
    m_strokeWidthSpin->setSuffix(" pt");
    m_strokeWidthSpin->setValue(1.0);
    m_strokeWidthSpin->setFixedWidth(70);
    layout->addWidget(m_strokeWidthSpin);

    // Stroke style
    m_strokeStyleCombo = new QComboBox(this);
    m_strokeStyleCombo->addItem(tr("Solid"), static_cast<int>(Qt::SolidLine));
    m_strokeStyleCombo->addItem(tr("Dash"), static_cast<int>(Qt::DashLine));
    m_strokeStyleCombo->addItem(tr("Dot"), static_cast<int>(Qt::DotLine));
    m_strokeStyleCombo->addItem(tr("Dash Dot"), static_cast<int>(Qt::DashDotLine));
    m_strokeStyleCombo->setFixedWidth(80);
    layout->addWidget(m_strokeStyleCombo);

    layout->addSpacing(12);

    // Text color section (for text frames) - make it more prominent
    QLabel* textLabel = new QLabel(tr("Text Color:"));
    textLabel->setStyleSheet("font-weight: bold;");
    layout->addWidget(textLabel);
    m_textColorBtn = new ColorButton(this);
    m_textColorBtn->setToolTip(tr("Click to change text color"));
    m_textColorBtn->setColor(Qt::black);
    m_textColorBtn->setFixedSize(32, 32);  // Make it slightly larger
    layout->addWidget(m_textColorBtn);

    layout->addStretch();

    // Connect signals
    connect(m_fillColorBtn, &ColorButton::colorChanged, this, &ColorStrokeBar::fillColorChanged);
    connect(m_gradientEndColorBtn, &ColorButton::colorChanged, this, &ColorStrokeBar::gradientEndColorChanged);
    connect(m_fillTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ColorStrokeBar::onFillTypeChanged);
    connect(m_gradientAngleSpin, &QDoubleSpinBox::editingFinished, this, &ColorStrokeBar::onGradientAngleChanged);
    connect(m_strokeColorBtn, &ColorButton::colorChanged, this, &ColorStrokeBar::strokeColorChanged);
    connect(m_textColorBtn, &ColorButton::colorChanged, this, &ColorStrokeBar::textColorChanged);
    connect(m_noFillBtn, &QToolButton::clicked, this, &ColorStrokeBar::onNoFillClicked);
    connect(m_noStrokeBtn, &QToolButton::clicked, this, &ColorStrokeBar::onNoStrokeClicked);
    connect(m_strokeWidthSpin, &QDoubleSpinBox::editingFinished, this, &ColorStrokeBar::onStrokeWidthChanged);
    connect(m_strokeStyleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ColorStrokeBar::onStrokeStyleChanged);

    clearSelection();
    updateGradientControlsVisibility();
}

void ColorStrokeBar::setSelection(const QList<Frame*>& frames) {
    m_selection = frames;

    if (frames.isEmpty()) {
        clearSelection();
        return;
    }

    // Enable all controls
    m_fillTypeCombo->setEnabled(true);
    m_fillColorBtn->setEnabled(true);
    m_gradientEndColorBtn->setEnabled(true);
    m_gradientAngleSpin->setEnabled(true);
    m_noFillBtn->setEnabled(true);
    m_strokeColorBtn->setEnabled(true);
    m_noStrokeBtn->setEnabled(true);
    m_strokeWidthSpin->setEnabled(true);
    m_strokeStyleCombo->setEnabled(true);
    m_textColorBtn->setEnabled(true);

    if (frames.size() == 1) {
        updateFromFrame(frames.first());
    }
}

void ColorStrokeBar::clearSelection() {
    m_selection.clear();
    m_updating = true;

    m_fillTypeCombo->setCurrentIndex(1);  // Solid
    m_fillColorBtn->setColor(Qt::white);
    m_gradientEndColorBtn->setColor(Qt::black);
    m_gradientAngleSpin->setValue(0);
    m_strokeColorBtn->setColor(Qt::black);
    m_strokeWidthSpin->setValue(1.0);
    m_strokeStyleCombo->setCurrentIndex(0);
    m_textColorBtn->setColor(Qt::black);

    // Disable most controls but keep text color always accessible
    m_fillTypeCombo->setEnabled(false);
    m_fillColorBtn->setEnabled(false);
    m_gradientEndColorBtn->setEnabled(false);
    m_gradientAngleSpin->setEnabled(false);
    m_noFillBtn->setEnabled(false);
    m_strokeColorBtn->setEnabled(false);
    m_noStrokeBtn->setEnabled(false);
    m_strokeWidthSpin->setEnabled(false);
    m_strokeStyleCombo->setEnabled(false);
    // Keep text color button enabled - user can still select text frame and change color
    m_textColorBtn->setEnabled(true);

    m_updating = false;
    updateGradientControlsVisibility();
}

void ColorStrokeBar::updateFromFrame(Frame* frame) {
    if (!frame) return;

    m_updating = true;

    Fill fill = frame->fill();
    Stroke stroke = frame->stroke();

    // Set fill type
    int fillTypeIndex = 0;
    switch (fill.type) {
        case Fill::Type::None: fillTypeIndex = 0; break;
        case Fill::Type::Solid: fillTypeIndex = 1; break;
        case Fill::Type::LinearGradient: fillTypeIndex = 2; break;
        case Fill::Type::RadialGradient: fillTypeIndex = 3; break;
    }
    m_fillTypeCombo->setCurrentIndex(fillTypeIndex);

    m_fillColorBtn->setColor(fill.color);
    m_gradientEndColorBtn->setColor(fill.gradientEndColor);
    m_gradientAngleSpin->setValue(fill.gradientAngle);
    m_strokeColorBtn->setColor(stroke.color);
    m_strokeWidthSpin->setValue(stroke.width);

    // Find stroke style index
    for (int i = 0; i < m_strokeStyleCombo->count(); ++i) {
        if (m_strokeStyleCombo->itemData(i).toInt() == static_cast<int>(stroke.style)) {
            m_strokeStyleCombo->setCurrentIndex(i);
            break;
        }
    }

    // Update text color for text frames
    // Keep the button always enabled - it will only affect text frames when clicked
    m_textColorBtn->setEnabled(true);
    if (frame->type() == Frame::Type::Text) {
        TextFrame* tf = static_cast<TextFrame*>(frame);
        m_textColorBtn->setColor(tf->textColor());
    }

    m_updating = false;
    updateGradientControlsVisibility();
}

void ColorStrokeBar::onFillColorClicked() {
    // Handled by ColorButton's colorChanged signal
}

void ColorStrokeBar::onStrokeColorClicked() {
    // Handled by ColorButton's colorChanged signal
}

void ColorStrokeBar::onTextColorClicked() {
    // Handled by ColorButton's colorChanged signal
}

void ColorStrokeBar::onStrokeWidthChanged() {
    if (m_updating) return;
    emit strokeWidthChanged(m_strokeWidthSpin->value());
}

void ColorStrokeBar::onStrokeStyleChanged(int index) {
    if (m_updating) return;
    Qt::PenStyle style = static_cast<Qt::PenStyle>(m_strokeStyleCombo->itemData(index).toInt());
    emit strokeStyleChanged(style);
}

void ColorStrokeBar::onNoFillClicked() {
    m_fillTypeCombo->setCurrentIndex(0);  // Set to "None"
    m_fillColorBtn->setColor(Qt::transparent);
    emit fillTypeChanged(0);  // Emit type change first
    emit fillColorChanged(Qt::transparent);
}

void ColorStrokeBar::onNoStrokeClicked() {
    m_strokeColorBtn->setColor(Qt::transparent);
    emit strokeColorChanged(Qt::transparent);
}

void ColorStrokeBar::onFillTypeChanged(int index) {
    if (m_updating) return;
    emit fillTypeChanged(m_fillTypeCombo->itemData(index).toInt());
    updateGradientControlsVisibility();
}

void ColorStrokeBar::onGradientAngleChanged() {
    if (m_updating) return;
    emit gradientAngleChanged(m_gradientAngleSpin->value());
}

void ColorStrokeBar::updateGradientControlsVisibility() {
    int fillType = m_fillTypeCombo->currentData().toInt();
    bool isGradient = (fillType == 2 || fillType == 3);  // Linear or Radial
    bool isLinear = (fillType == 2);

    m_gradientEndColorBtn->setVisible(isGradient);
    m_gradientAngleSpin->setVisible(isLinear);  // Angle only for linear gradient
    m_fillColorBtn->setVisible(fillType != 0);  // Hide color button if no fill
}

} // namespace fklatex
