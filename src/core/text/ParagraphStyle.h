#ifndef FKLATEX_PARAGRAPHSTYLE_H
#define FKLATEX_PARAGRAPHSTYLE_H

#include <QString>
#include <Qt>
#include "CharacterStyle.h"

namespace fklatex {

class ParagraphStyle {
public:
    ParagraphStyle() = default;

    // Name
    QString name() const { return m_name; }
    void setName(const QString& name) { m_name = name; }

    // Base character style
    CharacterStyle characterStyle() const { return m_characterStyle; }
    void setCharacterStyle(const CharacterStyle& style) { m_characterStyle = style; }

    // Alignment
    Qt::Alignment alignment() const { return m_alignment; }
    void setAlignment(Qt::Alignment alignment) { m_alignment = alignment; }

    // Line spacing (multiple of font size)
    double lineSpacing() const { return m_lineSpacing; }
    void setLineSpacing(double spacing) { m_lineSpacing = spacing; }

    // Space before/after paragraph (in points)
    double spaceBefore() const { return m_spaceBefore; }
    void setSpaceBefore(double space) { m_spaceBefore = space; }

    double spaceAfter() const { return m_spaceAfter; }
    void setSpaceAfter(double space) { m_spaceAfter = space; }

    // Indentation (in points)
    double firstLineIndent() const { return m_firstLineIndent; }
    void setFirstLineIndent(double indent) { m_firstLineIndent = indent; }

    double leftIndent() const { return m_leftIndent; }
    void setLeftIndent(double indent) { m_leftIndent = indent; }

    double rightIndent() const { return m_rightIndent; }
    void setRightIndent(double indent) { m_rightIndent = indent; }

    // Hyphenation
    bool hyphenation() const { return m_hyphenation; }
    void setHyphenation(bool hyphenate) { m_hyphenation = hyphenate; }

    // Keep with next paragraph
    bool keepWithNext() const { return m_keepWithNext; }
    void setKeepWithNext(bool keep) { m_keepWithNext = keep; }

    // Keep lines together
    bool keepTogether() const { return m_keepTogether; }
    void setKeepTogether(bool keep) { m_keepTogether = keep; }

    bool operator==(const ParagraphStyle& other) const;
    bool operator!=(const ParagraphStyle& other) const { return !(*this == other); }

private:
    QString m_name = "Normal";
    CharacterStyle m_characterStyle;
    Qt::Alignment m_alignment = Qt::AlignLeft;
    double m_lineSpacing = 1.2;
    double m_spaceBefore = 0;
    double m_spaceAfter = 12;
    double m_firstLineIndent = 0;
    double m_leftIndent = 0;
    double m_rightIndent = 0;
    bool m_hyphenation = true;
    bool m_keepWithNext = false;
    bool m_keepTogether = false;
};

} // namespace fklatex

#endif // FKLATEX_PARAGRAPHSTYLE_H
