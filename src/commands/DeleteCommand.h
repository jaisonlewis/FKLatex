#ifndef FKLATEX_DELETECOMMAND_H
#define FKLATEX_DELETECOMMAND_H

#include <QUndoCommand>
#include <QList>
#include <QPointer>

namespace fklatex {

class Frame;
class Page;

class DeleteCommand : public QUndoCommand {
public:
    DeleteCommand(const QList<Frame*>& frames, QUndoCommand* parent = nullptr);
    ~DeleteCommand() override;

    void undo() override;
    void redo() override;

private:
    QList<Frame*> m_frames;
    QList<QPointer<Page>> m_pages;
    bool m_ownsFrames = false;
};

} // namespace fklatex

#endif // FKLATEX_DELETECOMMAND_H
