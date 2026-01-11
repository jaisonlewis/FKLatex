#include "TextFrame.h"
#include "../../latex/generator/LaTeXGenerator.h"

namespace fklatex {

TextFrame::TextFrame(QObject* parent)
    : Frame(parent)
    , m_textModel(new TextModel(this))
{
    setName(tr("Text Frame"));

    // Add placeholder text so users can see the frame has text
    m_textModel->setPlainText(tr("Double-click to edit text"));

    connect(m_textModel, &TextModel::textChanged,
            this, &Frame::contentChanged);
}

void TextFrame::setColumns(int count) {
    if (count < 1) count = 1;
    if (m_columns != count) {
        m_columns = count;
        emit columnsChanged();
        emit contentChanged();
    }
}

void TextFrame::setColumnGutter(double gutter) {
    if (gutter < 0) gutter = 0;
    if (!qFuzzyCompare(m_columnGutter, gutter)) {
        m_columnGutter = gutter;
        emit columnGutterChanged();
        emit contentChanged();
    }
}

void TextFrame::setInset(const Margins& inset) {
    if (!(m_inset == inset)) {
        m_inset = inset;
        emit insetChanged();
        emit contentChanged();
    }
}

void TextFrame::setVerticalAlignment(Qt::Alignment alignment) {
    if (m_verticalAlignment != alignment) {
        m_verticalAlignment = alignment;
        emit verticalAlignmentChanged();
        emit contentChanged();
    }
}

void TextFrame::setTextColor(const QColor& color) {
    if (m_textColor != color) {
        m_textColor = color;
        emit textColorChanged();
        emit contentChanged();
    }
}

void TextFrame::linkTo(TextFrame* next) {
    if (next == this || next == m_linkedNext) {
        return;
    }

    // Check for circular links
    TextFrame* check = next;
    while (check) {
        if (check == this) {
            return; // Would create a cycle
        }
        check = check->m_linkedNext;
    }

    // Unlink current next if exists
    if (m_linkedNext) {
        m_linkedNext->m_linkedPrevious = nullptr;
        m_linkedNext->emit linkChanged();
    }

    // Unlink next's previous if exists
    if (next && next->m_linkedPrevious) {
        next->m_linkedPrevious->m_linkedNext = nullptr;
        next->m_linkedPrevious->emit linkChanged();
    }

    // Create new link
    m_linkedNext = next;
    if (next) {
        next->m_linkedPrevious = this;
        next->emit linkChanged();
    }

    emit linkChanged();
}

void TextFrame::unlink() {
    if (m_linkedPrevious) {
        m_linkedPrevious->m_linkedNext = nullptr;
        m_linkedPrevious->emit linkChanged();
        m_linkedPrevious = nullptr;
    }

    if (m_linkedNext) {
        m_linkedNext->m_linkedPrevious = nullptr;
        m_linkedNext->emit linkChanged();
        m_linkedNext = nullptr;
    }

    emit linkChanged();
}

TextFrame* TextFrame::firstInChain() {
    TextFrame* first = this;
    while (first->m_linkedPrevious) {
        first = first->m_linkedPrevious;
    }
    return first;
}

TextFrame* TextFrame::lastInChain() {
    TextFrame* last = this;
    while (last->m_linkedNext) {
        last = last->m_linkedNext;
    }
    return last;
}

void TextFrame::setHasOverflow(bool overflow) {
    if (m_hasOverflow != overflow) {
        m_hasOverflow = overflow;
        emit overflowChanged();
    }
}

Frame* TextFrame::clone() const {
    TextFrame* copy = new TextFrame();
    copyPropertiesTo(copy);

    // Copy text frame specific properties
    copy->m_columns = m_columns;
    copy->m_columnGutter = m_columnGutter;
    copy->m_inset = m_inset;
    copy->m_verticalAlignment = m_verticalAlignment;
    copy->m_textColor = m_textColor;

    // Copy text content
    copy->m_textModel->setParagraphs(m_textModel->paragraphs());

    // Don't copy links
    return copy;
}

QString TextFrame::toLaTeX(const LaTeXGenerator& generator) const {
    return generator.generateTextFrame(this);
}

} // namespace fklatex
