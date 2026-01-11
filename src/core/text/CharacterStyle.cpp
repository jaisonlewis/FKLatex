#include "CharacterStyle.h"
#include <QtMath>

namespace fklatex {

QFont CharacterStyle::toQFont() const {
    QFont font(m_fontFamily);
    font.setPointSizeF(m_fontSize);
    font.setBold(m_bold);
    font.setItalic(m_italic);
    font.setUnderline(m_underline);
    font.setStrikeOut(m_strikethrough);
    font.setCapitalization(m_smallCaps ? QFont::SmallCaps : QFont::MixedCase);

    if (m_tracking != 0) {
        font.setLetterSpacing(QFont::PercentageSpacing, 100 + m_tracking * 100);
    }

    return font;
}

CharacterStyle CharacterStyle::merged(const CharacterStyle& other) const {
    CharacterStyle result = *this;

    if (!other.m_fontFamily.isEmpty()) {
        result.m_fontFamily = other.m_fontFamily;
    }
    if (other.m_fontSize > 0) {
        result.m_fontSize = other.m_fontSize;
    }
    if (other.m_bold) result.m_bold = true;
    if (other.m_italic) result.m_italic = true;
    if (other.m_underline) result.m_underline = true;
    if (other.m_strikethrough) result.m_strikethrough = true;
    if (other.m_smallCaps) result.m_smallCaps = true;
    if (other.m_superscript) result.m_superscript = true;
    if (other.m_subscript) result.m_subscript = true;
    if (other.m_color.isValid() && other.m_color != Qt::black) {
        result.m_color = other.m_color;
    }
    if (other.m_backgroundColor.isValid() && other.m_backgroundColor != Qt::transparent) {
        result.m_backgroundColor = other.m_backgroundColor;
    }
    if (other.m_tracking != 0) {
        result.m_tracking = other.m_tracking;
    }

    return result;
}

bool CharacterStyle::operator==(const CharacterStyle& other) const {
    return m_fontFamily == other.m_fontFamily &&
           qFuzzyCompare(m_fontSize, other.m_fontSize) &&
           m_bold == other.m_bold &&
           m_italic == other.m_italic &&
           m_underline == other.m_underline &&
           m_strikethrough == other.m_strikethrough &&
           m_smallCaps == other.m_smallCaps &&
           m_superscript == other.m_superscript &&
           m_subscript == other.m_subscript &&
           m_color == other.m_color &&
           m_backgroundColor == other.m_backgroundColor &&
           qFuzzyCompare(m_tracking, other.m_tracking);
}

} // namespace fklatex
