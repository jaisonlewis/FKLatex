#ifndef FKLATEX_FRAMETOOL_H
#define FKLATEX_FRAMETOOL_H

#include "Tool.h"
#include <QPointF>
#include <QRectF>

class QGraphicsRectItem;

namespace fklatex {

class FrameTool : public Tool {
    Q_OBJECT

public:
    enum class FrameType { Text, Image };

    explicit FrameTool(FrameType frameType = FrameType::Text, QObject* parent = nullptr);
    ~FrameTool() override = default;

    Type type() const override;
    QString name() const override;
    QCursor cursor() const override;

    FrameType frameType() const { return m_frameType; }
    void setFrameType(FrameType type) { m_frameType = type; }

    bool mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    bool mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    bool mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

    void deactivate() override;

private:
    void updatePreview();
    void removePreview();

    FrameType m_frameType;
    bool m_drawing = false;
    QPointF m_startPoint;
    QRectF m_currentRect;
    QGraphicsRectItem* m_previewItem = nullptr;
};

} // namespace fklatex

#endif // FKLATEX_FRAMETOOL_H
