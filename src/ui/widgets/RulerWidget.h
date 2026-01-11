#ifndef FKLATEX_RULERWIDGET_H
#define FKLATEX_RULERWIDGET_H

#include <QWidget>

namespace fklatex {

class RulerWidget : public QWidget {
    Q_OBJECT

public:
    enum Orientation { Horizontal, Vertical };

    explicit RulerWidget(Orientation orientation, QWidget* parent = nullptr);

    void setOrigin(double origin);
    double origin() const { return m_origin; }

    void setZoom(double zoom);
    double zoom() const { return m_zoom; }

    void setMousePosition(double pos);
    void clearMousePosition();

    void setUnit(const QString& unit);
    QString unit() const { return m_unit; }

    void setUnitScale(double scale);  // Points per unit
    double unitScale() const { return m_unitScale; }

    static constexpr int RulerSize = 20;  // Width/height of ruler

signals:
    void guidelineRequested(double position);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    double positionToScene(int pixelPos) const;
    int sceneToPosition(double scenePos) const;

    Orientation m_orientation;
    double m_origin = 0;
    double m_zoom = 1.0;
    double m_mousePos = -1;
    bool m_dragging = false;
    QString m_unit = "pt";
    double m_unitScale = 1.0;  // 1 point = 1 point
};

} // namespace fklatex

#endif // FKLATEX_RULERWIDGET_H
