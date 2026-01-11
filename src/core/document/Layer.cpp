#include "Layer.h"

namespace fklatex {

Layer::Layer(const QString& name, QObject* parent)
    : QObject(parent)
    , m_name(name.isEmpty() ? tr("Layer") : name)
{
}

void Layer::setName(const QString& name) {
    if (m_name != name) {
        m_name = name;
        emit nameChanged(m_name);
    }
}

void Layer::setVisible(bool visible) {
    if (m_visible != visible) {
        m_visible = visible;
        emit visibleChanged(m_visible);
    }
}

void Layer::setLocked(bool locked) {
    if (m_locked != locked) {
        m_locked = locked;
        emit lockedChanged(m_locked);
    }
}

void Layer::setPrintable(bool printable) {
    m_printable = printable;
}

void Layer::setColor(const QColor& color) {
    if (m_color != color) {
        m_color = color;
        emit colorChanged(m_color);
    }
}

void Layer::setZOrder(int order) {
    if (m_zOrder != order) {
        m_zOrder = order;
        emit zOrderChanged(m_zOrder);
    }
}

} // namespace fklatex
