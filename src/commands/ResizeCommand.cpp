#include "ResizeCommand.h"
#include "../core/frames/Frame.h"

namespace fklatex {

ResizeCommand::ResizeCommand(const QList<Frame*>& frames,
                             const QList<QRectF>& oldGeometries,
                             const QList<QRectF>& newGeometries,
                             QUndoCommand* parent)
    : QUndoCommand(parent)
    , m_oldGeometries(oldGeometries)
    , m_newGeometries(newGeometries)
{
    for (Frame* frame : frames) {
        m_frames.append(frame);
    }
    setText(QObject::tr("Resize"));
}

void ResizeCommand::undo() {
    for (int i = 0; i < m_frames.size(); ++i) {
        if (m_frames[i]) {
            m_frames[i]->setGeometry(m_oldGeometries[i]);
        }
    }
}

void ResizeCommand::redo() {
    for (int i = 0; i < m_frames.size(); ++i) {
        if (m_frames[i]) {
            m_frames[i]->setGeometry(m_newGeometries[i]);
        }
    }
}

} // namespace fklatex
