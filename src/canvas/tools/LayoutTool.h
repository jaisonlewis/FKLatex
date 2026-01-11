#ifndef FKLATEX_LAYOUTTOOL_H
#define FKLATEX_LAYOUTTOOL_H

#include "Tool.h"
#include "../../core/frames/BlockFrame.h"
#include <QRectF>

namespace fklatex {

/**
 * @brief Tool for creating layout elements (columns, blocks)
 */
class LayoutTool : public Tool {
    Q_OBJECT

public:
    enum class LayoutType {
        Columns,
        Block,
        AlertBlock,
        ExampleBlock
    };
    Q_ENUM(LayoutType)

    explicit LayoutTool(LayoutType layoutType, QObject* parent = nullptr);
    ~LayoutTool() override = default;

    Type type() const override { return Type::TextFrame; }  // Reuse TextFrame cursor
    QString name() const override;
    QCursor cursor() const override;

    LayoutType layoutType() const { return m_layoutType; }
    void setLayoutType(LayoutType type) { m_layoutType = type; }

    // Column options
    int columnCount() const { return m_columnCount; }
    void setColumnCount(int count) { m_columnCount = qBound(1, count, 10); }

    // Block options
    QString blockTitle() const { return m_blockTitle; }
    void setBlockTitle(const QString& title) { m_blockTitle = title; }

    // Tool events
    bool mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    bool mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    bool mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

private:
    BlockFrame::BlockType toBlockType() const;

    LayoutType m_layoutType;
    QPointF m_startPoint;
    QRectF m_currentRect;
    bool m_drawing = false;
    int m_columnCount = 2;
    QString m_blockTitle;
};

} // namespace fklatex

#endif // FKLATEX_LAYOUTTOOL_H
