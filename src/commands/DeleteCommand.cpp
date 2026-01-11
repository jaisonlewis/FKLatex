#include "DeleteCommand.h"
#include "../core/document/Page.h"
#include "../core/frames/Frame.h"

namespace fklatex {

DeleteCommand::DeleteCommand(const QList<Frame*>& frames, QUndoCommand* parent)
    : QUndoCommand(parent)
{
    for (Frame* frame : frames) {
        m_frames.append(frame);
        m_pages.append(frame->page());
    }
    setText(QObject::tr("Delete"));
}

DeleteCommand::~DeleteCommand() {
    if (m_ownsFrames) {
        qDeleteAll(m_frames);
    }
}

void DeleteCommand::undo() {
    for (int i = 0; i < m_frames.size(); ++i) {
        if (m_pages[i] && m_frames[i]) {
            m_pages[i]->addFrame(m_frames[i]);
        }
    }
    m_ownsFrames = false;
}

void DeleteCommand::redo() {
    for (int i = 0; i < m_frames.size(); ++i) {
        if (m_pages[i] && m_frames[i]) {
            m_pages[i]->removeFrame(m_frames[i]);
        }
    }
    m_ownsFrames = true;
}

} // namespace fklatex
