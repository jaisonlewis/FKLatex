#ifndef FKLATEX_PROPERTIESPANEL_H
#define FKLATEX_PROPERTIESPANEL_H

#include <QWidget>
#include <QList>

class QDoubleSpinBox;
class QSpinBox;
class QLabel;
class QStackedWidget;
class QGroupBox;

namespace fklatex {

class Frame;

class PropertiesPanel : public QWidget {
    Q_OBJECT

public:
    explicit PropertiesPanel(QWidget* parent = nullptr);
    ~PropertiesPanel() override = default;

    void setSelection(const QList<Frame*>& frames);
    void clearSelection();

private slots:
    void onXChanged(double value);
    void onYChanged(double value);
    void onWidthChanged(double value);
    void onHeightChanged(double value);
    void onRotationChanged(double value);
    void onColumnsChanged(int value);
    void onColumnGutterChanged(double value);
    void onOpacityChanged(double value);

private:
    void updateFromSelection();
    void blockSignals(bool block);

    QList<Frame*> m_selection;

    QStackedWidget* m_stack;

    // Geometry properties
    QDoubleSpinBox* m_xSpin;
    QDoubleSpinBox* m_ySpin;
    QDoubleSpinBox* m_widthSpin;
    QDoubleSpinBox* m_heightSpin;
    QDoubleSpinBox* m_rotationSpin;

    // Text frame properties
    QGroupBox* m_textGroup;
    QSpinBox* m_columnsSpin;
    QDoubleSpinBox* m_columnGutterSpin;

    // Effects properties
    QDoubleSpinBox* m_opacitySpin;

    // No selection widget
    QWidget* m_noSelectionWidget;
    // Frame properties widget
    QWidget* m_framePropertiesWidget;
};

} // namespace fklatex

#endif // FKLATEX_PROPERTIESPANEL_H
