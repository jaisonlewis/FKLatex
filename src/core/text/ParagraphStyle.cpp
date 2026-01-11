#include "ParagraphStyle.h"
#include <QtMath>

namespace fklatex {

bool ParagraphStyle::operator==(const ParagraphStyle& other) const {
    return m_name == other.m_name &&
           m_characterStyle == other.m_characterStyle &&
           m_alignment == other.m_alignment &&
           qFuzzyCompare(m_lineSpacing, other.m_lineSpacing) &&
           qFuzzyCompare(m_spaceBefore, other.m_spaceBefore) &&
           qFuzzyCompare(m_spaceAfter, other.m_spaceAfter) &&
           qFuzzyCompare(m_firstLineIndent, other.m_firstLineIndent) &&
           qFuzzyCompare(m_leftIndent, other.m_leftIndent) &&
           qFuzzyCompare(m_rightIndent, other.m_rightIndent) &&
           m_hyphenation == other.m_hyphenation &&
           m_keepWithNext == other.m_keepWithNext &&
           m_keepTogether == other.m_keepTogether;
}

} // namespace fklatex
