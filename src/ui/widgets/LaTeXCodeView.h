#ifndef FKLATEX_LATEXCODEVIEW_H
#define FKLATEX_LATEXCODEVIEW_H

#include <QPlainTextEdit>
#include <QSyntaxHighlighter>
#include <QRegularExpression>

namespace fklatex {

class LaTeXSyntaxHighlighter;

class LaTeXCodeView : public QPlainTextEdit {
    Q_OBJECT

public:
    explicit LaTeXCodeView(QWidget* parent = nullptr);
    ~LaTeXCodeView() override = default;

    void setCode(const QString& latex);
    QString code() const;

    // Highlight code for a specific frame by ID
    void highlightFrameCode(const QString& frameId);
    void clearHighlight();

signals:
    void codeEdited();

private:
    LaTeXSyntaxHighlighter* m_highlighter;
    QList<QTextEdit::ExtraSelection> m_frameHighlights;
};

class LaTeXSyntaxHighlighter : public QSyntaxHighlighter {
    Q_OBJECT

public:
    explicit LaTeXSyntaxHighlighter(QTextDocument* parent = nullptr);

protected:
    void highlightBlock(const QString& text) override;

private:
    struct HighlightingRule {
        QRegularExpression pattern;
        QTextCharFormat format;
    };
    QVector<HighlightingRule> m_rules;

    QTextCharFormat m_commandFormat;
    QTextCharFormat m_mathFormat;
    QTextCharFormat m_commentFormat;
    QTextCharFormat m_bracketFormat;
    QTextCharFormat m_environmentFormat;
};

} // namespace fklatex

#endif // FKLATEX_LATEXCODEVIEW_H
