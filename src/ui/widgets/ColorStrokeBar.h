#ifndef FKLATEX_COLORSTROKEBAR_H
#define FKLATEX_COLORSTROKEBAR_H

#include <QWidget>
#include <QToolButton>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QColor>

namespace fklatex {

class Frame;

class ColorButton : public QToolButton {
    Q_OBJECT
public:
    explicit ColorButton(QWidget* parent = nullptr);
    QColor color() const { return m_color; }
    void setColor(const QColor& color);

signals:
    void colorChanged(const QColor& color);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    QColor m_color = Qt::black;
};

class ColorStrokeBar : public QWidget {
    Q_OBJECT

public:
    explicit ColorStrokeBar(QWidget* parent = nullptr);
    ~ColorStrokeBar() override = default;

    void setSelection(const QList<Frame*>& frames);
    void clearSelection();

signals:
    void fillColorChanged(const QColor& color);
    void fillTypeChanged(int fillType);  // 0=None, 1=Solid, 2=LinearGradient, 3=RadialGradient
    void gradientEndColorChanged(const QColor& color);
    void gradientAngleChanged(double angle);
    void strokeColorChanged(const QColor& color);
    void strokeWidthChanged(double width);
    void strokeStyleChanged(Qt::PenStyle style);
    void textColorChanged(const QColor& color);

private slots:
    void onFillColorClicked();
    void onStrokeColorClicked();
    void onTextColorClicked();
    void onStrokeWidthChanged();
    void onStrokeStyleChanged(int index);
    void onNoFillClicked();
    void onNoStrokeClicked();
    void onFillTypeChanged(int index);
    void onGradientAngleChanged();

private:
    void updateFromFrame(Frame* frame);
    void updateGradientControlsVisibility();

    ColorButton* m_fillColorBtn;
    ColorButton* m_gradientEndColorBtn;
    QComboBox* m_fillTypeCombo;
    QDoubleSpinBox* m_gradientAngleSpin;
    ColorButton* m_strokeColorBtn;
    ColorButton* m_textColorBtn;
    QToolButton* m_noFillBtn;
    QToolButton* m_noStrokeBtn;
    QDoubleSpinBox* m_strokeWidthSpin;
    QComboBox* m_strokeStyleCombo;

    QList<Frame*> m_selection;
    bool m_updating = false;
};

} // namespace fklatex

#endif // FKLATEX_COLORSTROKEBAR_H
