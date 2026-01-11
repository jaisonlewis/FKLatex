#include "Frame.h"
#include "../document/Page.h"
#include "../document/Layer.h"
#include <QTransform>
#include <QtMath>

namespace fklatex {

Frame::Frame(QObject* parent)
    : QObject(parent)
    , m_id(QUuid::createUuid().toString(QUuid::WithoutBraces))
{
}

void Frame::setName(const QString& name) {
    if (m_name != name) {
        m_name = name;
        emit nameChanged(m_name);
    }
}

void Frame::setGeometry(const QRectF& rect) {
    if (m_geometry != rect) {
        m_geometry = rect;
        emit geometryChanged();
    }
}

void Frame::setPosition(const QPointF& pos) {
    if (m_geometry.topLeft() != pos) {
        m_geometry.moveTopLeft(pos);
        emit geometryChanged();
    }
}

void Frame::setSize(const QSizeF& size) {
    if (m_geometry.size() != size) {
        m_geometry.setSize(size);
        emit geometryChanged();
    }
}

void Frame::setX(double x) {
    if (!qFuzzyCompare(m_geometry.x(), x)) {
        m_geometry.moveLeft(x);
        emit geometryChanged();
    }
}

void Frame::setY(double y) {
    if (!qFuzzyCompare(m_geometry.y(), y)) {
        m_geometry.moveTop(y);
        emit geometryChanged();
    }
}

void Frame::setWidth(double w) {
    if (!qFuzzyCompare(m_geometry.width(), w)) {
        m_geometry.setWidth(w);
        emit geometryChanged();
    }
}

void Frame::setHeight(double h) {
    if (!qFuzzyCompare(m_geometry.height(), h)) {
        m_geometry.setHeight(h);
        emit geometryChanged();
    }
}

void Frame::setRotation(double degrees) {
    // Normalize to 0-360
    while (degrees < 0) degrees += 360;
    while (degrees >= 360) degrees -= 360;

    if (!qFuzzyCompare(m_rotation, degrees)) {
        m_rotation = degrees;
        emit rotationChanged();
    }
}

void Frame::setZOrder(int z) {
    m_zOrder = z;
}

void Frame::setLayer(Layer* layer) {
    if (m_layer != layer) {
        m_layer = layer;
        emit layerChanged();
    }
}

void Frame::setLocked(bool locked) {
    if (m_locked != locked) {
        m_locked = locked;
        emit lockedChanged();
    }
}

void Frame::setVisible(bool visible) {
    if (m_visible != visible) {
        m_visible = visible;
        emit visibleChanged();
    }
}

void Frame::setStroke(const Stroke& stroke) {
    m_stroke = stroke;
    emit strokeChanged();
}

void Frame::setFill(const Fill& fill) {
    m_fill = fill;
    emit fillChanged();
}

void Frame::setOpacity(double opacity) {
    opacity = qBound(0.0, opacity, 1.0);
    if (!qFuzzyCompare(m_opacity, opacity)) {
        m_opacity = opacity;
        emit opacityChanged();
    }
}

void Frame::setDropShadow(const DropShadow& shadow) {
    m_dropShadow = shadow;
    emit dropShadowChanged();
}

Page* Frame::page() const {
    return qobject_cast<Page*>(parent());
}

bool Frame::containsPoint(const QPointF& point) const {
    if (qFuzzyIsNull(m_rotation)) {
        return m_geometry.contains(point);
    }

    // For rotated frames, transform the point into frame coordinates
    QPointF center = m_geometry.center();
    QTransform transform;
    transform.translate(center.x(), center.y());
    transform.rotate(-m_rotation);
    transform.translate(-center.x(), -center.y());

    QPointF localPoint = transform.map(point);
    return m_geometry.contains(localPoint);
}

QRectF Frame::boundingRect() const {
    if (qFuzzyIsNull(m_rotation)) {
        return m_geometry;
    }

    // Calculate bounding rect of rotated frame
    QPointF center = m_geometry.center();
    QTransform transform;
    transform.translate(center.x(), center.y());
    transform.rotate(m_rotation);
    transform.translate(-center.x(), -center.y());

    QPolygonF rotated = transform.map(QPolygonF(m_geometry));
    return rotated.boundingRect();
}

void Frame::copyPropertiesTo(Frame* other) const {
    other->m_name = m_name;
    other->m_geometry = m_geometry;
    other->m_rotation = m_rotation;
    other->m_zOrder = m_zOrder;
    other->m_locked = m_locked;
    other->m_visible = m_visible;
    other->m_stroke = m_stroke;
    other->m_fill = m_fill;
    other->m_opacity = m_opacity;
    other->m_dropShadow = m_dropShadow;
    // Note: Don't copy id, layer, or parent
}

} // namespace fklatex
