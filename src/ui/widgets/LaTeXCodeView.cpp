#include "LaTeXCodeView.h"
#include <QFont>
#include <QRegularExpression>
#include <QTextCursor>
#include <QTextFormat>

namespace fklatex {

LaTeXCodeView::LaTeXCodeView(QWidget* parent)
    : QPlainTextEdit(parent)
{
    // Set monospace font
    QFont font("Consolas", 10);
    font.setStyleHint(QFont::Monospace);
    setFont(font);

    // Tab width
    setTabStopDistance(fontMetrics().horizontalAdvance(' ') * 4);

    // Line wrap
    setLineWrapMode(QPlainTextEdit::NoWrap);

    // Syntax highlighter
    m_highlighter = new LaTeXSyntaxHighlighter(document());

    connect(this, &QPlainTextEdit::textChanged, this, &LaTeXCodeView::codeEdited);
}

void LaTeXCodeView::setCode(const QString& latex) {
    blockSignals(true);
    setPlainText(latex);
    blockSignals(false);
}

QString LaTeXCodeView::code() const {
    return toPlainText();
}

void LaTeXCodeView::highlightFrameCode(const QString& frameId) {
    clearHighlight();

    if (frameId.isEmpty()) return;

    // Search for frame marker comment: % Frame: <frameId>
    QString searchPattern = QString("% Frame: %1").arg(frameId);
    QString text = toPlainText();

    int startPos = text.indexOf(searchPattern);
    if (startPos == -1) return;

    // Find the end of this frame's code (next frame marker or end of tikzpicture)
    int endPos = text.indexOf("% Frame:", startPos + searchPattern.length());
    if (endPos == -1) {
        endPos = text.indexOf("\\end{tikzpicture}", startPos);
    }
    if (endPos == -1) {
        endPos = text.length();
    }

    // Create highlight
    QTextEdit::ExtraSelection selection;
    selection.format.setBackground(QColor(255, 255, 180));  // Light yellow
    selection.format.setProperty(QTextFormat::FullWidthSelection, true);

    QTextCursor cursor = textCursor();
    cursor.setPosition(startPos);
    cursor.setPosition(endPos, QTextCursor::KeepAnchor);
    selection.cursor = cursor;

    m_frameHighlights.append(selection);
    setExtraSelections(m_frameHighlights);

    // Scroll to show the highlighted code
    cursor.setPosition(startPos);
    setTextCursor(cursor);
    ensureCursorVisible();
}

void LaTeXCodeView::clearHighlight() {
    m_frameHighlights.clear();
    setExtraSelections(m_frameHighlights);
}

// Syntax Highlighter

LaTeXSyntaxHighlighter::LaTeXSyntaxHighlighter(QTextDocument* parent)
    : QSyntaxHighlighter(parent)
{
    // Command format (blue)
    m_commandFormat.setForeground(QColor(0, 0, 180));
    m_commandFormat.setFontWeight(QFont::Bold);

    // Math format (dark red)
    m_mathFormat.setForeground(QColor(150, 0, 0));

    // Comment format (gray)
    m_commentFormat.setForeground(QColor(100, 100, 100));
    m_commentFormat.setFontItalic(true);

    // Bracket format (dark green)
    m_bracketFormat.setForeground(QColor(0, 100, 0));

    // Environment format (purple)
    m_environmentFormat.setForeground(QColor(128, 0, 128));
    m_environmentFormat.setFontWeight(QFont::Bold);

    // Build rules
    HighlightingRule rule;

    // Commands: \command
    rule.pattern = QRegularExpression("\\\\[a-zA-Z]+");
    rule.format = m_commandFormat;
    m_rules.append(rule);

    // Environment keywords
    rule.pattern = QRegularExpression("\\\\(begin|end)\\{[^}]+\\}");
    rule.format = m_environmentFormat;
    m_rules.append(rule);

    // Brackets
    rule.pattern = QRegularExpression("[{}\\[\\]]");
    rule.format = m_bracketFormat;
    m_rules.append(rule);

    // Inline math $...$
    rule.pattern = QRegularExpression("\\$[^$]+\\$");
    rule.format = m_mathFormat;
    m_rules.append(rule);

    // Comments: % to end of line
    rule.pattern = QRegularExpression("%[^\n]*");
    rule.format = m_commentFormat;
    m_rules.append(rule);
}

void LaTeXSyntaxHighlighter::highlightBlock(const QString& text) {
    for (const HighlightingRule& rule : m_rules) {
        QRegularExpressionMatchIterator it = rule.pattern.globalMatch(text);
        while (it.hasNext()) {
            QRegularExpressionMatch match = it.next();
            setFormat(match.capturedStart(), match.capturedLength(), rule.format);
        }
    }
}

} // namespace fklatex
