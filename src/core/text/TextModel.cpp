#include "TextModel.h"
#include <QTextCursor>
#include <QTextBlock>
#include <QTextCharFormat>
#include <QTextBlockFormat>

namespace fklatex {

QString Paragraph::plainText() const {
    QString result;
    for (const TextRun& run : m_runs) {
        result += run.text();
    }
    return result;
}

int Paragraph::length() const {
    int len = 0;
    for (const TextRun& run : m_runs) {
        len += run.length();
    }
    return len;
}

TextModel::TextModel(QObject* parent)
    : QObject(parent)
{
    // Start with one empty paragraph
    m_paragraphs.append(Paragraph());
}

void TextModel::addParagraph(const Paragraph& para) {
    m_paragraphs.append(para);
    emit paragraphAdded(m_paragraphs.size() - 1);
    emit textChanged();
}

void TextModel::insertParagraph(int index, const Paragraph& para) {
    if (index < 0) index = 0;
    if (index > m_paragraphs.size()) index = m_paragraphs.size();
    m_paragraphs.insert(index, para);
    emit paragraphAdded(index);
    emit textChanged();
}

void TextModel::removeParagraph(int index) {
    if (index >= 0 && index < m_paragraphs.size()) {
        m_paragraphs.removeAt(index);
        emit paragraphRemoved(index);
        emit textChanged();
    }
}

void TextModel::setParagraphs(const QList<Paragraph>& paragraphs) {
    m_paragraphs = paragraphs;
    if (m_paragraphs.isEmpty()) {
        m_paragraphs.append(Paragraph());
    }
    emit textChanged();
}

QString TextModel::plainText() const {
    QStringList lines;
    for (const Paragraph& para : m_paragraphs) {
        lines.append(para.plainText());
    }
    return lines.join("\n");
}

void TextModel::setPlainText(const QString& text) {
    m_paragraphs.clear();

    QStringList lines = text.split('\n');
    for (const QString& line : lines) {
        Paragraph para;
        if (!line.isEmpty()) {
            para.addRun(TextRun(line));
        }
        m_paragraphs.append(para);
    }

    if (m_paragraphs.isEmpty()) {
        m_paragraphs.append(Paragraph());
    }

    emit textChanged();
}

QTextDocument* TextModel::textDocument() {
    if (!m_textDocument) {
        setupTextDocument();
    }
    return m_textDocument;
}

void TextModel::setupTextDocument() {
    m_textDocument = new QTextDocument(this);
    syncToTextDocument();

    connect(m_textDocument, &QTextDocument::contentsChanged,
            this, &TextModel::textChanged);
}

void TextModel::syncFromTextDocument() {
    if (!m_textDocument) return;

    m_paragraphs.clear();

    QTextBlock block = m_textDocument->begin();
    while (block.isValid()) {
        Paragraph para;

        // Get block format for paragraph style
        QTextBlockFormat blockFmt = block.blockFormat();
        ParagraphStyle pStyle;

        Qt::Alignment align = blockFmt.alignment();
        pStyle.setAlignment(align);

        // Process text fragments in the block
        QTextBlock::iterator it;
        for (it = block.begin(); !it.atEnd(); ++it) {
            QTextFragment fragment = it.fragment();
            if (fragment.isValid()) {
                QTextCharFormat charFmt = fragment.charFormat();
                CharacterStyle cStyle;

                cStyle.setFontFamily(charFmt.fontFamily());
                cStyle.setFontSize(charFmt.fontPointSize());
                cStyle.setBold(charFmt.fontWeight() >= QFont::Bold);
                cStyle.setItalic(charFmt.fontItalic());
                cStyle.setUnderline(charFmt.fontUnderline());
                cStyle.setStrikethrough(charFmt.fontStrikeOut());
                cStyle.setColor(charFmt.foreground().color());

                para.addRun(TextRun(fragment.text(), cStyle));
            }
        }

        para.setStyle(pStyle);

        // Handle empty blocks
        if (para.runs().isEmpty()) {
            para.addRun(TextRun(""));
        }

        m_paragraphs.append(para);
        block = block.next();
    }

    if (m_paragraphs.isEmpty()) {
        m_paragraphs.append(Paragraph());
    }
}

void TextModel::syncToTextDocument() {
    if (!m_textDocument) return;

    // Block signals while updating
    m_textDocument->blockSignals(true);
    m_textDocument->clear();

    QTextCursor cursor(m_textDocument);

    for (int i = 0; i < m_paragraphs.size(); ++i) {
        const Paragraph& para = m_paragraphs.at(i);

        if (i > 0) {
            cursor.insertBlock();
        }

        // Set paragraph formatting
        QTextBlockFormat blockFmt;
        blockFmt.setAlignment(para.style().alignment());
        blockFmt.setLineHeight(para.style().lineSpacing() * 100, QTextBlockFormat::ProportionalHeight);
        blockFmt.setTopMargin(para.style().spaceBefore());
        blockFmt.setBottomMargin(para.style().spaceAfter());
        blockFmt.setTextIndent(para.style().firstLineIndent());
        blockFmt.setLeftMargin(para.style().leftIndent());
        blockFmt.setRightMargin(para.style().rightIndent());
        cursor.setBlockFormat(blockFmt);

        // Insert runs
        for (const TextRun& run : para.runs()) {
            QTextCharFormat charFmt;
            charFmt.setFontFamily(run.style().fontFamily());
            charFmt.setFontPointSize(run.style().fontSize());
            charFmt.setFontWeight(run.style().isBold() ? QFont::Bold : QFont::Normal);
            charFmt.setFontItalic(run.style().isItalic());
            charFmt.setFontUnderline(run.style().isUnderline());
            charFmt.setFontStrikeOut(run.style().isStrikethrough());
            charFmt.setForeground(run.style().color());

            if (run.style().isSmallCaps()) {
                charFmt.setFontCapitalization(QFont::SmallCaps);
            }
            if (run.style().isSuperscript()) {
                charFmt.setVerticalAlignment(QTextCharFormat::AlignSuperScript);
            } else if (run.style().isSubscript()) {
                charFmt.setVerticalAlignment(QTextCharFormat::AlignSubScript);
            }

            cursor.insertText(run.text(), charFmt);
        }
    }

    m_textDocument->blockSignals(false);
}

bool TextModel::isEmpty() const {
    if (m_paragraphs.isEmpty()) return true;
    for (const Paragraph& para : m_paragraphs) {
        if (!para.isEmpty()) return false;
    }
    return true;
}

int TextModel::length() const {
    int len = 0;
    for (const Paragraph& para : m_paragraphs) {
        len += para.length();
    }
    // Add paragraph separators
    if (m_paragraphs.size() > 1) {
        len += m_paragraphs.size() - 1;
    }
    return len;
}

} // namespace fklatex
