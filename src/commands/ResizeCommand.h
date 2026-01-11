#ifndef FKLATEX_RESIZECOMMAND_H
#define FKLATEX_RESIZECOMMAND_H

#include <QUndoCommand>
#include <QList>
#include <QRectF>
#include <QPointer>

namespace fklatex {

class Frame;

class ResizeCommand : public QUndoCommand {
public:
    ResizeCommand(const QList<Frame*>& frames,
                  const QList<QRectF>& oldGeometries,
                  const QList<QRectF>& newGeometries,
                  QUndoCommand* parent = nullptr);

    void undo() override;
    void redo() override;
    int id() const override { return 1002; }

private:
    QList<QPointer<Frame>> m_frames;
    QList<QRectF> m_oldGeometries;
    QList<QRectF> m_newGeometries;
};

} // namespace fklatex

#endif // FKLATEX_RESIZECOMMAND_H
