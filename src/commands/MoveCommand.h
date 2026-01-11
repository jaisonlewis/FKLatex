#ifndef FKLATEX_MOVECOMMAND_H
#define FKLATEX_MOVECOMMAND_H

#include <QUndoCommand>
#include <QList>
#include <QPointF>
#include <QPointer>

namespace fklatex {

class Frame;

class MoveCommand : public QUndoCommand {
public:
    MoveCommand(const QList<Frame*>& frames,
                const QList<QPointF>& oldPositions,
                const QList<QPointF>& newPositions,
                QUndoCommand* parent = nullptr);

    void undo() override;
    void redo() override;

    int id() const override { return 1001; }
    bool mergeWith(const QUndoCommand* other) override;

private:
    QList<QPointer<Frame>> m_frames;
    QList<QPointF> m_oldPositions;
    QList<QPointF> m_newPositions;
};

} // namespace fklatex

#endif // FKLATEX_MOVECOMMAND_H
