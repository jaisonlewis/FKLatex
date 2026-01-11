#include "Tool.h"
#include "../CanvasScene.h"

namespace fklatex {

Tool::Tool(QObject* parent)
    : QObject(parent)
{
}

void Tool::setScene(CanvasScene* scene) {
    m_scene = scene;
}

bool Tool::mousePressEvent(QGraphicsSceneMouseEvent* event) {
    Q_UNUSED(event)
    return false;
}

bool Tool::mouseMoveEvent(QGraphicsSceneMouseEvent* event) {
    Q_UNUSED(event)
    return false;
}

bool Tool::mouseReleaseEvent(QGraphicsSceneMouseEvent* event) {
    Q_UNUSED(event)
    return false;
}

bool Tool::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) {
    Q_UNUSED(event)
    return false;
}

bool Tool::keyPressEvent(QKeyEvent* event) {
    Q_UNUSED(event)
    return false;
}

bool Tool::keyReleaseEvent(QKeyEvent* event) {
    Q_UNUSED(event)
    return false;
}

void Tool::activate() {
    emit statusMessage(name() + tr(" activated"));
}

void Tool::deactivate() {
}

} // namespace fklatex
