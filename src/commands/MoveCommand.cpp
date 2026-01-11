#include "MoveCommand.h"
#include "../core/frames/Frame.h"

namespace fklatex {

MoveCommand::MoveCommand(const QList<Frame*>& frames,
                         const QList<QPointF>& oldPositions,
                         const QList<QPointF>& newPositions,
                         QUndoCommand* parent)
    : QUndoCommand(parent)
    , m_oldPositions(oldPositions)
    , m_newPositions(newPositions)
{
    for (Frame* frame : frames) {
        m_frames.append(frame);
    }

    setText(QObject::tr("Move"));
}

void MoveCommand::undo() {
    for (int i = 0; i < m_frames.size(); ++i) {
        if (m_frames[i]) {
            m_frames[i]->setPosition(m_oldPositions[i]);
        }
    }
}

void MoveCommand::redo() {
    for (int i = 0; i < m_frames.size(); ++i) {
        if (m_frames[i]) {
            m_frames[i]->setPosition(m_newPositions[i]);
        }
    }
}

bool MoveCommand::mergeWith(const QUndoCommand* other) {
    if (other->id() != id()) {
        return false;
    }

    const MoveCommand* moveCmd = static_cast<const MoveCommand*>(other);

    if (m_frames.size() != moveCmd->m_frames.size()) {
        return false;
    }

    for (int i = 0; i < m_frames.size(); ++i) {
        if (m_frames[i] != moveCmd->m_frames[i]) {
            return false;
        }
    }

    m_newPositions = moveCmd->m_newPositions;
    return true;
}

} // namespace fklatex
