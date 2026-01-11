#ifndef FKLATEX_TOOLOPTIONSBAR_H
#define FKLATEX_TOOLOPTIONSBAR_H

#include <QWidget>
#include <QStackedWidget>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QLabel>

namespace fklatex {

class Tool;
class ShapeTool;

class ToolOptionsBar : public QWidget {
    Q_OBJECT

public:
    explicit ToolOptionsBar(QWidget* parent = nullptr);
    ~ToolOptionsBar() override = default;

    void setCurrentTool(Tool* tool);

    // Line options
    double lineAngle() const;
    bool lineAngleConstrained() const;

    // Polygon options
    int polygonSides() const;
    bool polygonIsStar() const;
    double starInnerRadius() const;

    // Shape constraint (equal width/height)
    bool constrainProportions() const;

    // Rectangle corner radius
    double cornerRadius() const;

signals:
    void lineAngleChanged(double angle);
    void lineAngleConstrainedChanged(bool constrained);
    void polygonSidesChanged(int sides);
    void polygonIsStarChanged(bool star);
    void starInnerRadiusChanged(double ratio);
    void constrainProportionsChanged(bool constrain);
    void cornerRadiusChanged(double radius);

private:
    void setupUI();
    void createSelectionOptions();
    void createLineOptions();
    void createPolygonOptions();
    void createRectangleOptions();
    void createOvalOptions();
    void createTextOptions();
    void createEmptyOptions();

    QStackedWidget* m_stack = nullptr;

    // Line options panel
    QWidget* m_linePanel = nullptr;
    QDoubleSpinBox* m_lineAngleSpin = nullptr;
    QCheckBox* m_lineConstrainCheck = nullptr;

    // Polygon options panel
    QWidget* m_polygonPanel = nullptr;
    QSpinBox* m_polygonSidesSpin = nullptr;
    QCheckBox* m_starCheck = nullptr;
    QDoubleSpinBox* m_starRadiusSpin = nullptr;

    // Rectangle options panel
    QWidget* m_rectanglePanel = nullptr;
    QDoubleSpinBox* m_cornerRadiusSpin = nullptr;

    // Oval/Circle options panel
    QWidget* m_ovalPanel = nullptr;
    QCheckBox* m_circleCheck = nullptr;

    // Selection options panel
    QWidget* m_selectionPanel = nullptr;

    // Text options panel
    QWidget* m_textPanel = nullptr;

    // Empty panel (for tools without options)
    QWidget* m_emptyPanel = nullptr;

    // Index mapping for tools
    int m_selectionIndex = 0;
    int m_lineIndex = 1;
    int m_polygonIndex = 2;
    int m_rectangleIndex = 3;
    int m_ovalIndex = 4;
    int m_textIndex = 5;
    int m_emptyIndex = 6;
};

} // namespace fklatex

#endif // FKLATEX_TOOLOPTIONSBAR_H
