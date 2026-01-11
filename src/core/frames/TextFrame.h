#ifndef FKLATEX_TEXTFRAME_H
#define FKLATEX_TEXTFRAME_H

#include "Frame.h"
#include "../text/TextModel.h"
#include "../geometry/Units.h"

namespace fklatex {

class TextFrame : public Frame {
    Q_OBJECT

public:
    explicit TextFrame(QObject* parent = nullptr);
    ~TextFrame() override = default;

    Type type() const override { return Type::Text; }
    QString typeName() const override { return tr("Text Frame"); }

    // Text content
    TextModel* textModel() { return m_textModel; }
    const TextModel* textModel() const { return m_textModel; }

    // Convenience for plain text
    QString plainText() const { return m_textModel->plainText(); }
    void setPlainText(const QString& text) { m_textModel->setPlainText(text); }

    // Text frame settings
    int columns() const { return m_columns; }
    void setColumns(int count);

    double columnGutter() const { return m_columnGutter; }
    void setColumnGutter(double gutter);

    Margins inset() const { return m_inset; }
    void setInset(const Margins& inset);

    // Vertical alignment
    Qt::Alignment verticalAlignment() const { return m_verticalAlignment; }
    void setVerticalAlignment(Qt::Alignment alignment);

    // Text color
    QColor textColor() const { return m_textColor; }
    void setTextColor(const QColor& color);

    // Text flow linking
    TextFrame* linkedNext() const { return m_linkedNext; }
    TextFrame* linkedPrevious() const { return m_linkedPrevious; }
    void linkTo(TextFrame* next);
    void unlink();
    bool isLinked() const { return m_linkedNext || m_linkedPrevious; }

    // Get first/last frame in chain
    TextFrame* firstInChain();
    TextFrame* lastInChain();

    // Overflow detection
    bool hasOverflow() const { return m_hasOverflow; }
    void setHasOverflow(bool overflow);

    // Frame cloning
    Frame* clone() const override;

    // LaTeX generation
    QString toLaTeX(const LaTeXGenerator& generator) const override;

signals:
    void columnsChanged();
    void columnGutterChanged();
    void insetChanged();
    void verticalAlignmentChanged();
    void textColorChanged();
    void linkChanged();
    void overflowChanged();

private:
    TextModel* m_textModel;
    int m_columns = 1;
    double m_columnGutter = 12; // points
    Margins m_inset = Margins(6); // points
    Qt::Alignment m_verticalAlignment = Qt::AlignTop;
    QColor m_textColor = Qt::black;
    TextFrame* m_linkedNext = nullptr;
    TextFrame* m_linkedPrevious = nullptr;
    bool m_hasOverflow = false;
};

} // namespace fklatex

#endif // FKLATEX_TEXTFRAME_H
