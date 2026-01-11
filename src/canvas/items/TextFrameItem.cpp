#include "TextFrameItem.h"
#include "../../core/frames/TextFrame.h"
#include "../../core/text/TextModel.h"
#include "../../ui/widgets/DebugPanel.h"
#include <QPainter>
#include <QTextEdit>
#include <QTextDocument>
#include <QAbstractTextDocumentLayout>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QFocusEvent>
#include <QKeyEvent>
#include <QTextCursor>
#include <QFont>
#include <QApplication>
#include <QScrollBar>

namespace fklatex {

TextFrameItem::TextFrameItem(TextFrame* frame, QGraphicsItem* parent)
    : FrameItem(frame, parent)
{
    setAcceptHoverEvents(true);
}

TextFrame* TextFrameItem::textFrame() const {
    return static_cast<TextFrame*>(m_frame);
}

void TextFrameItem::paintContent(QPainter* painter, const QRectF& rect) {
    // Don't paint text when editing - the QTextEdit handles it
    if (!m_isEditing) {
        paintText(painter, rect);
    }

    if (textFrame()->hasOverflow()) {
        paintOverflowIndicator(painter);
    }

    if (textFrame()->isLinked()) {
        paintLinkIndicator(painter);
    }
}

void TextFrameItem::paintText(QPainter* painter, const QRectF& rect) {
    TextFrame* tf = textFrame();
    if (!tf) return;

    TextModel* model = tf->textModel();
    if (!model || model->isEmpty()) return;

    // Get inset
    Margins inset = tf->inset();
    QRectF textRect = rect.adjusted(inset.left, inset.top, -inset.right, -inset.bottom);

    if (textRect.isEmpty()) return;

    // Use QTextDocument for rendering
    QTextDocument* doc = model->textDocument();
    doc->setTextWidth(textRect.width());

    painter->save();
    painter->translate(textRect.topLeft());
    painter->setClipRect(QRectF(QPointF(0, 0), textRect.size()));

    // Handle columns
    int columns = tf->columns();
    if (columns > 1) {
        double gutter = tf->columnGutter();
        double colWidth = (textRect.width() - (columns - 1) * gutter) / columns;
        doc->setTextWidth(colWidth);
    }

    // Draw the document
    QAbstractTextDocumentLayout::PaintContext ctx;
    ctx.palette.setColor(QPalette::Text, tf->textColor());
    doc->documentLayout()->draw(painter, ctx);

    painter->restore();
}

void TextFrameItem::paintOverflowIndicator(QPainter* painter) {
    // Draw a small red square at bottom-right to indicate overflow
    QRectF r = rect();
    double size = 8;

    painter->save();
    painter->setBrush(Qt::red);
    painter->setPen(Qt::NoPen);
    painter->drawRect(r.right() - size - 2, r.bottom() - size - 2, size, size);

    // Draw plus sign
    painter->setPen(QPen(Qt::white, 1));
    double cx = r.right() - size/2 - 2;
    double cy = r.bottom() - size/2 - 2;
    painter->drawLine(QPointF(cx - 2, cy), QPointF(cx + 2, cy));
    painter->drawLine(QPointF(cx, cy - 2), QPointF(cx, cy + 2));
    painter->restore();
}

void TextFrameItem::paintLinkIndicator(QPainter* painter) {
    TextFrame* tf = textFrame();
    QRectF r = rect();
    double size = 8;

    painter->save();
    painter->setBrush(QColor(100, 150, 255));
    painter->setPen(Qt::NoPen);

    // In indicator (if has previous)
    if (tf->linkedPrevious()) {
        painter->drawEllipse(QPointF(r.left() + size/2 + 2, r.top() + size/2 + 2),
                             size/2, size/2);
    }

    // Out indicator (if has next)
    if (tf->linkedNext()) {
        painter->drawEllipse(QPointF(r.right() - size/2 - 2, r.bottom() - size/2 - 2),
                             size/2, size/2);
    }

    painter->restore();
}

void TextFrameItem::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) {
    DEBUG_LOG("TextEdit", "Double-click received on TextFrameItem");
    if (event->button() == Qt::LeftButton) {
        DEBUG_LOG("TextEdit", "Left button double-click - starting edit mode");
        startEditing();
        event->accept();
    } else {
        FrameItem::mouseDoubleClickEvent(event);
    }
}

void TextFrameItem::focusOutEvent(QFocusEvent* event) {
    // Don't stop editing on focus out - let the user click elsewhere to stop
    FrameItem::focusOutEvent(event);
}

void TextFrameItem::keyPressEvent(QKeyEvent* event) {
    if (m_isEditing) {
        // Escape to stop editing
        if (event->key() == Qt::Key_Escape) {
            stopEditing();
            event->accept();
            return;
        }
    }
    FrameItem::keyPressEvent(event);
}

void TextFrameItem::startEditing() {
    if (m_isEditing) {
        DEBUG_LOG("TextEdit", "Already in editing mode");
        return;
    }

    TextFrame* tf = textFrame();
    if (!tf) {
        DEBUG_ERROR("TextEdit: No text frame");
        return;
    }

    DEBUG_LOG("TextEdit", QString("Starting text editing for frame: %1").arg(tf->id()));
    m_isEditing = true;

    // Create text editor widget if needed
    if (!m_textEditor) {
        DEBUG_LOG("TextEdit", "Creating new QTextEdit editor");

        m_textEditor = new QTextEdit();
        m_textEditor->setFrameStyle(QFrame::NoFrame);
        m_textEditor->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        m_textEditor->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

        // Style the editor - transparent background to show frame fill
        m_textEditor->setStyleSheet(
            "QTextEdit {"
            "  background-color: transparent;"
            "  border: 2px solid #00B400;"
            "  padding: 2px;"
            "}"
        );

        // Make the viewport transparent too
        m_textEditor->viewport()->setAutoFillBackground(false);

        // Set default font
        QFont font("Arial", 12);
        m_textEditor->setFont(font);

        // Create proxy widget to embed QTextEdit in scene
        m_proxyWidget = new QGraphicsProxyWidget(this);
        m_proxyWidget->setWidget(m_textEditor);
        m_proxyWidget->setZValue(1000);

        // Connect text changes
        QObject::connect(m_textEditor, &QTextEdit::textChanged, tf, [this, tf]() {
            if (m_isEditing && tf && tf->textModel()) {
                QString newText = m_textEditor->toPlainText();
                tf->textModel()->setPlainText(newText);
                emit tf->contentChanged();
            }
        });
    }

    // Position and size the editor
    updateEditorGeometry();

    // Load text from model
    TextModel* model = tf->textModel();
    if (model) {
        m_textEditor->blockSignals(true);
        QString text = model->plainText();
        // If the text is the placeholder, clear it for editing
        if (text == "Double-click to edit text") {
            text = "";
        }
        m_textEditor->setPlainText(text);
        m_textEditor->blockSignals(false);
        DEBUG_LOG("TextEdit", QString("Loaded text: '%1'").arg(text.left(50)));
    } else {
        m_textEditor->setPlainText("");
    }

    m_proxyWidget->setVisible(true);
    m_textEditor->setEnabled(true);

    // Set text color from frame
    m_textEditor->setTextColor(tf->textColor());

    // Set focus to the text editor
    m_textEditor->setFocus(Qt::MouseFocusReason);

    // Move cursor to end
    QTextCursor cursor = m_textEditor->textCursor();
    cursor.movePosition(QTextCursor::End);
    m_textEditor->setTextCursor(cursor);

    update();
    DEBUG_LOG("TextEdit", "Text editing started successfully");
}

void TextFrameItem::stopEditing() {
    if (!m_isEditing) return;

    DEBUG_LOG("TextEdit", "Stopping text editing");
    m_isEditing = false;

    if (m_textEditor) {
        updateTextFromEditor();
        m_proxyWidget->setVisible(false);
        m_textEditor->clearFocus();
    }

    update();
}

void TextFrameItem::updateTextFromEditor() {
    if (!m_textEditor) return;

    TextFrame* tf = textFrame();
    if (!tf) return;

    TextModel* model = tf->textModel();
    if (model) {
        // Get the plain text from editor and update the model
        QString newText = m_textEditor->toPlainText();
        model->setPlainText(newText);
        emit tf->contentChanged();
    }
}

void TextFrameItem::updateEditorGeometry() {
    if (!m_proxyWidget || !m_textEditor) return;

    TextFrame* tf = textFrame();
    if (!tf) return;

    Margins inset = tf->inset();
    QRectF r = rect();
    QRectF textRect = r.adjusted(inset.left, inset.top, -inset.right, -inset.bottom);

    m_proxyWidget->setPos(textRect.topLeft());
    m_textEditor->setFixedSize(textRect.size().toSize());
}

void TextFrameItem::setEditorFont(const QFont& font) {
    if (m_textEditor) {
        m_textEditor->setFont(font);
        // Also select all and apply to ensure it takes effect
        m_textEditor->selectAll();
        m_textEditor->setCurrentFont(font);
        QTextCursor cursor = m_textEditor->textCursor();
        cursor.clearSelection();
        cursor.movePosition(QTextCursor::End);
        m_textEditor->setTextCursor(cursor);
    }
}

void TextFrameItem::setEditorFontFamily(const QString& family) {
    if (m_textEditor) {
        m_textEditor->selectAll();
        m_textEditor->setFontFamily(family);
        QTextCursor cursor = m_textEditor->textCursor();
        cursor.clearSelection();
        cursor.movePosition(QTextCursor::End);
        m_textEditor->setTextCursor(cursor);
    }
}

void TextFrameItem::setEditorFontSize(double size) {
    if (m_textEditor) {
        m_textEditor->selectAll();
        m_textEditor->setFontPointSize(size);
        QTextCursor cursor = m_textEditor->textCursor();
        cursor.clearSelection();
        cursor.movePosition(QTextCursor::End);
        m_textEditor->setTextCursor(cursor);
    }
}

void TextFrameItem::setEditorBold(bool bold) {
    if (m_textEditor) {
        m_textEditor->selectAll();
        m_textEditor->setFontWeight(bold ? QFont::Bold : QFont::Normal);
        QTextCursor cursor = m_textEditor->textCursor();
        cursor.clearSelection();
        cursor.movePosition(QTextCursor::End);
        m_textEditor->setTextCursor(cursor);
    }
}

void TextFrameItem::setEditorItalic(bool italic) {
    if (m_textEditor) {
        m_textEditor->selectAll();
        m_textEditor->setFontItalic(italic);
        QTextCursor cursor = m_textEditor->textCursor();
        cursor.clearSelection();
        cursor.movePosition(QTextCursor::End);
        m_textEditor->setTextCursor(cursor);
    }
}

void TextFrameItem::setEditorUnderline(bool underline) {
    if (m_textEditor) {
        m_textEditor->selectAll();
        m_textEditor->setFontUnderline(underline);
        QTextCursor cursor = m_textEditor->textCursor();
        cursor.clearSelection();
        cursor.movePosition(QTextCursor::End);
        m_textEditor->setTextCursor(cursor);
    }
}

void TextFrameItem::setEditorTextColor(const QColor& color) {
    if (m_textEditor) {
        m_textEditor->selectAll();
        m_textEditor->setTextColor(color);
        QTextCursor cursor = m_textEditor->textCursor();
        cursor.clearSelection();
        cursor.movePosition(QTextCursor::End);
        m_textEditor->setTextCursor(cursor);
    }
}

} // namespace fklatex
