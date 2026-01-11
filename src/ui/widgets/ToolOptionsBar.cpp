#include "ToolOptionsBar.h"
#include "../../canvas/tools/Tool.h"
#include "../../canvas/tools/ShapeTool.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

namespace fklatex {

ToolOptionsBar::ToolOptionsBar(QWidget* parent)
    : QWidget(parent)
{
    setupUI();
}

void ToolOptionsBar::setupUI() {
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(4, 2, 4, 2);
    mainLayout->setSpacing(4);

    // Label
    QLabel* label = new QLabel(tr("Tool Options:"), this);
    label->setStyleSheet("font-weight: bold;");
    mainLayout->addWidget(label);

    // Stacked widget for different tool options
    m_stack = new QStackedWidget(this);
    mainLayout->addWidget(m_stack, 1);

    // Create panels
    createSelectionOptions();
    createLineOptions();
    createPolygonOptions();
    createRectangleOptions();
    createOvalOptions();
    createTextOptions();
    createEmptyOptions();

    // Start with selection options
    m_stack->setCurrentIndex(m_selectionIndex);
}

void ToolOptionsBar::createSelectionOptions() {
    m_selectionPanel = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(m_selectionPanel);
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel* info = new QLabel(tr("Click to select, drag to move. Shift+click for multiple selection."), this);
    info->setStyleSheet("color: #666;");
    layout->addWidget(info);
    layout->addStretch();

    m_selectionIndex = m_stack->addWidget(m_selectionPanel);
}

void ToolOptionsBar::createLineOptions() {
    m_linePanel = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(m_linePanel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    // Angle constraint
    m_lineConstrainCheck = new QCheckBox(tr("Constrain angle"), this);
    m_lineConstrainCheck->setToolTip(tr("Snap to 15-degree increments"));
    layout->addWidget(m_lineConstrainCheck);

    // Angle spinner
    layout->addWidget(new QLabel(tr("Angle:"), this));
    m_lineAngleSpin = new QDoubleSpinBox(this);
    m_lineAngleSpin->setRange(0, 360);
    m_lineAngleSpin->setSingleStep(15);
    m_lineAngleSpin->setSuffix(QString::fromUtf8("\u00B0"));  // degree symbol
    m_lineAngleSpin->setToolTip(tr("Line angle in degrees"));
    layout->addWidget(m_lineAngleSpin);

    layout->addStretch();

    // Connect signals
    connect(m_lineConstrainCheck, &QCheckBox::toggled, this, &ToolOptionsBar::lineAngleConstrainedChanged);
    connect(m_lineAngleSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &ToolOptionsBar::lineAngleChanged);

    m_lineIndex = m_stack->addWidget(m_linePanel);
}

void ToolOptionsBar::createPolygonOptions() {
    m_polygonPanel = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(m_polygonPanel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    // Number of sides
    layout->addWidget(new QLabel(tr("Sides:"), this));
    m_polygonSidesSpin = new QSpinBox(this);
    m_polygonSidesSpin->setRange(3, 100);
    m_polygonSidesSpin->setValue(5);
    m_polygonSidesSpin->setToolTip(tr("Number of sides/points"));
    layout->addWidget(m_polygonSidesSpin);

    // Star checkbox
    m_starCheck = new QCheckBox(tr("Star"), this);
    m_starCheck->setChecked(true);
    m_starCheck->setToolTip(tr("Make star shape with inner points"));
    layout->addWidget(m_starCheck);

    // Inner radius for star
    layout->addWidget(new QLabel(tr("Inner:"), this));
    m_starRadiusSpin = new QDoubleSpinBox(this);
    m_starRadiusSpin->setRange(0.1, 0.9);
    m_starRadiusSpin->setSingleStep(0.1);
    m_starRadiusSpin->setValue(0.4);
    m_starRadiusSpin->setToolTip(tr("Inner radius ratio for star points"));
    layout->addWidget(m_starRadiusSpin);

    layout->addStretch();

    // Connect signals
    connect(m_polygonSidesSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &ToolOptionsBar::polygonSidesChanged);
    connect(m_starCheck, &QCheckBox::toggled, this, [this](bool checked) {
        m_starRadiusSpin->setEnabled(checked);
        emit polygonIsStarChanged(checked);
    });
    connect(m_starRadiusSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &ToolOptionsBar::starInnerRadiusChanged);

    m_polygonIndex = m_stack->addWidget(m_polygonPanel);
}

void ToolOptionsBar::createRectangleOptions() {
    m_rectanglePanel = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(m_rectanglePanel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    // Corner radius
    layout->addWidget(new QLabel(tr("Corner Radius:"), this));
    m_cornerRadiusSpin = new QDoubleSpinBox(this);
    m_cornerRadiusSpin->setRange(0, 100);
    m_cornerRadiusSpin->setSingleStep(1);
    m_cornerRadiusSpin->setValue(0);
    m_cornerRadiusSpin->setSuffix(tr(" pt"));
    m_cornerRadiusSpin->setToolTip(tr("Rounded corner radius"));
    layout->addWidget(m_cornerRadiusSpin);

    layout->addStretch();

    // Connect signals
    connect(m_cornerRadiusSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &ToolOptionsBar::cornerRadiusChanged);

    m_rectangleIndex = m_stack->addWidget(m_rectanglePanel);
}

void ToolOptionsBar::createOvalOptions() {
    m_ovalPanel = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(m_ovalPanel);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    // Circle constraint
    m_circleCheck = new QCheckBox(tr("Circle (constrain proportions)"), this);
    m_circleCheck->setToolTip(tr("Hold Shift while drawing, or check this box to make perfect circles"));
    layout->addWidget(m_circleCheck);

    layout->addStretch();

    // Connect signals
    connect(m_circleCheck, &QCheckBox::toggled, this, &ToolOptionsBar::constrainProportionsChanged);

    m_ovalIndex = m_stack->addWidget(m_ovalPanel);
}

void ToolOptionsBar::createTextOptions() {
    m_textPanel = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(m_textPanel);
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel* info = new QLabel(tr("Draw a text frame, then double-click to edit text."), this);
    info->setStyleSheet("color: #666;");
    layout->addWidget(info);
    layout->addStretch();

    m_textIndex = m_stack->addWidget(m_textPanel);
}

void ToolOptionsBar::createEmptyOptions() {
    m_emptyPanel = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(m_emptyPanel);
    layout->setContentsMargins(0, 0, 0, 0);

    QLabel* info = new QLabel(tr("No options for this tool."), this);
    info->setStyleSheet("color: #666;");
    layout->addWidget(info);
    layout->addStretch();

    m_emptyIndex = m_stack->addWidget(m_emptyPanel);
}

void ToolOptionsBar::setCurrentTool(Tool* tool) {
    if (!tool) {
        m_stack->setCurrentIndex(m_emptyIndex);
        return;
    }

    switch (tool->type()) {
        case Tool::Type::Selection:
            m_stack->setCurrentIndex(m_selectionIndex);
            break;

        case Tool::Type::ShapeLine:
            m_stack->setCurrentIndex(m_lineIndex);
            break;

        case Tool::Type::ShapeRect:
            // Check if it's actually a polygon tool (ShapeRect is also used for polygon fallback)
            if (ShapeTool* shapeTool = dynamic_cast<ShapeTool*>(tool)) {
                if (shapeTool->name().contains("Polygon", Qt::CaseInsensitive)) {
                    m_stack->setCurrentIndex(m_polygonIndex);
                } else {
                    m_stack->setCurrentIndex(m_rectangleIndex);
                }
            } else {
                m_stack->setCurrentIndex(m_rectangleIndex);
            }
            break;

        case Tool::Type::ShapeEllipse:
            m_stack->setCurrentIndex(m_ovalIndex);
            break;

        case Tool::Type::TextFrame:
        case Tool::Type::ImageFrame:
            m_stack->setCurrentIndex(m_textIndex);
            break;

        default:
            m_stack->setCurrentIndex(m_emptyIndex);
            break;
    }
}

double ToolOptionsBar::lineAngle() const {
    return m_lineAngleSpin ? m_lineAngleSpin->value() : 0;
}

bool ToolOptionsBar::lineAngleConstrained() const {
    return m_lineConstrainCheck ? m_lineConstrainCheck->isChecked() : false;
}

int ToolOptionsBar::polygonSides() const {
    return m_polygonSidesSpin ? m_polygonSidesSpin->value() : 5;
}

bool ToolOptionsBar::polygonIsStar() const {
    return m_starCheck ? m_starCheck->isChecked() : true;
}

double ToolOptionsBar::starInnerRadius() const {
    return m_starRadiusSpin ? m_starRadiusSpin->value() : 0.4;
}

bool ToolOptionsBar::constrainProportions() const {
    return m_circleCheck ? m_circleCheck->isChecked() : false;
}

double ToolOptionsBar::cornerRadius() const {
    return m_cornerRadiusSpin ? m_cornerRadiusSpin->value() : 0;
}

} // namespace fklatex
