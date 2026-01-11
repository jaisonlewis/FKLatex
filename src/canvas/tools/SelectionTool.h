#ifndef FKLATEX_SELECTIONTOOL_H
#define FKLATEX_SELECTIONTOOL_H

#include "Tool.h"
#include <QPointF>
#include <QRectF>
#include <QList>

namespace fklatex {

class FrameItem;
class Frame;

class SelectionTool : public Tool {
    Q_OBJECT

public:
    explicit SelectionTool(QObject* parent = nullptr);
    ~SelectionTool() override = default;

    Type type() const override { return Type::Selection; }
    QString name() const override { return tr("Selection Tool"); }
    QCursor cursor() const override;

    bool mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    bool mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    bool mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;
    bool mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) override;
    bool keyPressEvent(QKeyEvent* event) override;

private:
    enum class DragMode {
        None,
        Move,
        Resize,
        Select  // Marquee selection
    };

    enum class Handle {
        None,
        TopLeft, Top, TopRight,
        Left, Right,
        BottomLeft, Bottom, BottomRight
    };

    Handle handleAtPoint(FrameItem* item, const QPointF& scenePos) const;
    QCursor cursorForHandle(Handle handle) const;
    void updateCursor(const QPointF& scenePos);

    DragMode m_dragMode = DragMode::None;
    Handle m_activeHandle = Handle::None;
    QPointF m_dragStart;
    QList<Frame*> m_dragFrames;
    QList<QRectF> m_originalGeometries;
    QRectF m_selectionRect;
};

} // namespace fklatex

#endif // FKLATEX_SELECTIONTOOL_H
