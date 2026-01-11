#ifndef FKLATEX_CREATEFRAMECOMMAND_H
#define FKLATEX_CREATEFRAMECOMMAND_H

#include <QUndoCommand>
#include <QPointer>

namespace fklatex {

class Frame;
class Page;

class CreateFrameCommand : public QUndoCommand {
public:
    CreateFrameCommand(Frame* frame, Page* page, QUndoCommand* parent = nullptr);
    ~CreateFrameCommand() override;

    void undo() override;
    void redo() override;

private:
    QPointer<Frame> m_frame;
    QPointer<Page> m_page;
    bool m_ownsFrame = false;
};

} // namespace fklatex

#endif // FKLATEX_CREATEFRAMECOMMAND_H
