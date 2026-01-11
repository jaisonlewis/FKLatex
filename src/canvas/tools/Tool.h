#ifndef FKLATEX_TOOL_H
#define FKLATEX_TOOL_H

#include <QObject>
#include <QCursor>
#include <QIcon>

class QGraphicsSceneMouseEvent;
class QKeyEvent;

namespace fklatex {

class CanvasScene;

class Tool : public QObject {
    Q_OBJECT

public:
    enum class Type {
        Selection,
        TextFrame,
        ImageFrame,
        ShapeRect,
        ShapeEllipse,
        ShapeLine,
        TextEdit,
        Zoom,
        Hand
    };
    Q_ENUM(Type)

    explicit Tool(QObject* parent = nullptr);
    ~Tool() override = default;

    virtual Type type() const = 0;
    virtual QString name() const = 0;
    virtual QCursor cursor() const { return Qt::ArrowCursor; }
    virtual QIcon icon() const { return QIcon(); }

    CanvasScene* scene() const { return m_scene; }
    void setScene(CanvasScene* scene);

    // Event handlers - return true if handled
    virtual bool mousePressEvent(QGraphicsSceneMouseEvent* event);
    virtual bool mouseMoveEvent(QGraphicsSceneMouseEvent* event);
    virtual bool mouseReleaseEvent(QGraphicsSceneMouseEvent* event);
    virtual bool mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event);
    virtual bool keyPressEvent(QKeyEvent* event);
    virtual bool keyReleaseEvent(QKeyEvent* event);

    // Tool lifecycle
    virtual void activate();
    virtual void deactivate();

signals:
    void cursorChanged(const QCursor& cursor);
    void statusMessage(const QString& message);

protected:
    CanvasScene* m_scene = nullptr;
};

} // namespace fklatex

#endif // FKLATEX_TOOL_H
