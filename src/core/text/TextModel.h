#ifndef FKLATEX_TEXTMODEL_H
#define FKLATEX_TEXTMODEL_H

#include <QObject>
#include <QString>
#include <QList>
#include <QTextDocument>
#include "CharacterStyle.h"
#include "ParagraphStyle.h"

namespace fklatex {

// A run of text with consistent formatting
class TextRun {
public:
    TextRun() = default;
    TextRun(const QString& text, const CharacterStyle& style = CharacterStyle())
        : m_text(text), m_style(style) {}

    QString text() const { return m_text; }
    void setText(const QString& text) { m_text = text; }

    CharacterStyle style() const { return m_style; }
    void setStyle(const CharacterStyle& style) { m_style = style; }

    bool isEmpty() const { return m_text.isEmpty(); }
    int length() const { return m_text.length(); }

private:
    QString m_text;
    CharacterStyle m_style;
};

// A paragraph containing runs
class Paragraph {
public:
    Paragraph() = default;

    ParagraphStyle style() const { return m_style; }
    void setStyle(const ParagraphStyle& style) { m_style = style; }

    const QList<TextRun>& runs() const { return m_runs; }
    void setRuns(const QList<TextRun>& runs) { m_runs = runs; }

    void addRun(const TextRun& run) { m_runs.append(run); }
    void insertRun(int index, const TextRun& run) { m_runs.insert(index, run); }
    void removeRun(int index) { m_runs.removeAt(index); }

    // Get plain text content
    QString plainText() const;

    // Get total character count
    int length() const;

    bool isEmpty() const { return m_runs.isEmpty() || plainText().isEmpty(); }

private:
    ParagraphStyle m_style;
    QList<TextRun> m_runs;
};

// The complete text model for a text frame
class TextModel : public QObject {
    Q_OBJECT

public:
    explicit TextModel(QObject* parent = nullptr);
    ~TextModel() override = default;

    // Paragraph access
    int paragraphCount() const { return m_paragraphs.size(); }
    const QList<Paragraph>& paragraphs() const { return m_paragraphs; }
    Paragraph& paragraph(int index) { return m_paragraphs[index]; }
    const Paragraph& paragraph(int index) const { return m_paragraphs.at(index); }

    // Paragraph manipulation
    void addParagraph(const Paragraph& para);
    void insertParagraph(int index, const Paragraph& para);
    void removeParagraph(int index);
    void setParagraphs(const QList<Paragraph>& paragraphs);

    // Plain text
    QString plainText() const;
    void setPlainText(const QString& text);

    // For integration with Qt text editing
    QTextDocument* textDocument();
    void syncFromTextDocument();
    void syncToTextDocument();

    // Check if empty
    bool isEmpty() const;

    // Total character count
    int length() const;

signals:
    void textChanged();
    void paragraphAdded(int index);
    void paragraphRemoved(int index);

private:
    void setupTextDocument();

    QList<Paragraph> m_paragraphs;
    QTextDocument* m_textDocument = nullptr;
};

} // namespace fklatex

#endif // FKLATEX_TEXTMODEL_H
