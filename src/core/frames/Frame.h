#ifndef FKLATEX_FRAME_H
#define FKLATEX_FRAME_H

#include <QObject>
#include <QRectF>
#include <QPointF>
#include <QSizeF>
#include <QString>
#include <QUuid>
#include "../geometry/Units.h"

namespace fklatex {

class Layer;
class Page;
class LaTeXGenerator;

class Frame : public QObject {
    Q_OBJECT
    Q_PROPERTY(QRectF geometry READ geometry WRITE setGeometry NOTIFY geometryChanged)
    Q_PROPERTY(double rotation READ rotation WRITE setRotation NOTIFY rotationChanged)
    Q_PROPERTY(bool locked READ isLocked WRITE setLocked NOTIFY lockedChanged)
    Q_PROPERTY(bool visible READ isVisible WRITE setVisible NOTIFY visibleChanged)

public:
    enum class Type { Text, Image, Shape, Table, Group, Column, Block };
    Q_ENUM(Type)

    explicit Frame(QObject* parent = nullptr);
    ~Frame() override = default;

    virtual Type type() const = 0;
    virtual QString typeName() const = 0;

    // Unique identifier
    QString id() const { return m_id; }
    void setId(const QString& id) { m_id = id; }

    // Name (user-editable)
    QString name() const { return m_name; }
    void setName(const QString& name);

    // Geometry (in document coordinates - points)
    QRectF geometry() const { return m_geometry; }
    void setGeometry(const QRectF& rect);

    QPointF position() const { return m_geometry.topLeft(); }
    void setPosition(const QPointF& pos);

    QSizeF size() const { return m_geometry.size(); }
    void setSize(const QSizeF& size);

    double x() const { return m_geometry.x(); }
    void setX(double x);

    double y() const { return m_geometry.y(); }
    void setY(double y);

    double width() const { return m_geometry.width(); }
    void setWidth(double w);

    double height() const { return m_geometry.height(); }
    void setHeight(double h);

    // Rotation in degrees (clockwise)
    double rotation() const { return m_rotation; }
    void setRotation(double degrees);

    // Z-ordering within layer
    int zOrder() const { return m_zOrder; }
    void setZOrder(int z);

    // Layer assignment
    Layer* layer() const { return m_layer; }
    void setLayer(Layer* layer);

    // Lock/hide
    bool isLocked() const { return m_locked; }
    void setLocked(bool locked);

    bool isVisible() const { return m_visible; }
    void setVisible(bool visible);

    // Stroke and fill
    Stroke stroke() const { return m_stroke; }
    void setStroke(const Stroke& stroke);

    Fill fill() const { return m_fill; }
    void setFill(const Fill& fill);

    // Opacity (0.0 = fully transparent, 1.0 = fully opaque)
    double opacity() const { return m_opacity; }
    void setOpacity(double opacity);

    // Drop shadow
    DropShadow dropShadow() const { return m_dropShadow; }
    void setDropShadow(const DropShadow& shadow);

    // Parent page
    Page* page() const;

    // Cloning
    virtual Frame* clone() const = 0;

    // LaTeX generation
    virtual QString toLaTeX(const LaTeXGenerator& generator) const = 0;

    // Hit testing (considers rotation)
    bool containsPoint(const QPointF& point) const;
    QRectF boundingRect() const;

signals:
    void nameChanged(const QString& name);
    void geometryChanged();
    void rotationChanged();
    void lockedChanged();
    void visibleChanged();
    void layerChanged();
    void strokeChanged();
    void fillChanged();
    void opacityChanged();
    void dropShadowChanged();
    void contentChanged();

protected:
    void copyPropertiesTo(Frame* other) const;

private:
    QString m_id;
    QString m_name;
    QRectF m_geometry;
    double m_rotation = 0;
    int m_zOrder = 0;
    Layer* m_layer = nullptr;
    bool m_locked = false;
    bool m_visible = true;
    Stroke m_stroke;
    Fill m_fill;
    double m_opacity = 1.0;
    DropShadow m_dropShadow;
};

} // namespace fklatex

#endif // FKLATEX_FRAME_H
