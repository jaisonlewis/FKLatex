#include "CreateFrameCommand.h"
#include "../core/document/Page.h"
#include "../core/frames/Frame.h"

namespace fklatex {

CreateFrameCommand::CreateFrameCommand(Frame* frame, Page* page, QUndoCommand* parent)
    : QUndoCommand(parent)
    , m_frame(frame)
    , m_page(page)
{
    setText(QObject::tr("Create Frame"));
}

CreateFrameCommand::~CreateFrameCommand() {
    if (m_ownsFrame && m_frame) {
        delete m_frame;
    }
}

void CreateFrameCommand::undo() {
    if (m_page && m_frame) {
        m_page->removeFrame(m_frame);
        m_ownsFrame = true;
    }
}

void CreateFrameCommand::redo() {
    if (m_page && m_frame) {
        m_page->addFrame(m_frame);
        m_ownsFrame = false;
    }
}

} // namespace fklatex
