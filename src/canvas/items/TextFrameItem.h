#ifndef FKLATEX_TEXTFRAMEITEM_H
#define FKLATEX_TEXTFRAMEITEM_H

#include "FrameItem.h"
#include <QGraphicsProxyWidget>

class QTextEdit;

namespace fklatex {

class TextFrame;

class TextFrameItem : public FrameItem {
public:
    explicit TextFrameItem(TextFrame* frame, QGraphicsItem* parent = nullptr);
    ~TextFrameItem() override = default;

    TextFrame* textFrame() const;

    // Type identifier
    enum { Type = UserType + 3 };
    int type() const override { return Type; }

    // Text editing
    void startEditing();
    void stopEditing();
    bool isEditing() const { return m_isEditing; }

    // Font/style changes (applies to entire text when editing)
    void setEditorFont(const QFont& font);
    void setEditorFontFamily(const QString& family);
    void setEditorFontSize(double size);
    void setEditorBold(bool bold);
    void setEditorItalic(bool italic);
    void setEditorUnderline(bool underline);
    void setEditorTextColor(const QColor& color);

protected:
    void paintContent(QPainter* painter, const QRectF& rect) override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) override;
    void focusOutEvent(QFocusEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    void paintText(QPainter* painter, const QRectF& rect);
    void paintOverflowIndicator(QPainter* painter);
    void paintLinkIndicator(QPainter* painter);
    void updateTextFromEditor();
    void updateEditorGeometry();

    QGraphicsProxyWidget* m_proxyWidget = nullptr;
    QTextEdit* m_textEditor = nullptr;
    bool m_isEditing = false;
};

} // namespace fklatex

#endif // FKLATEX_TEXTFRAMEITEM_H
