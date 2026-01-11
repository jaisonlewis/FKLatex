#ifndef FKLATEX_CHARACTERSTYLE_H
#define FKLATEX_CHARACTERSTYLE_H

#include <QString>
#include <QFont>
#include <QColor>

namespace fklatex {

class CharacterStyle {
public:
    CharacterStyle() = default;

    // Font properties
    QString fontFamily() const { return m_fontFamily; }
    void setFontFamily(const QString& family) { m_fontFamily = family; }

    double fontSize() const { return m_fontSize; }
    void setFontSize(double size) { m_fontSize = size; }

    bool isBold() const { return m_bold; }
    void setBold(bool bold) { m_bold = bold; }

    bool isItalic() const { return m_italic; }
    void setItalic(bool italic) { m_italic = italic; }

    bool isUnderline() const { return m_underline; }
    void setUnderline(bool underline) { m_underline = underline; }

    bool isStrikethrough() const { return m_strikethrough; }
    void setStrikethrough(bool strikethrough) { m_strikethrough = strikethrough; }

    bool isSmallCaps() const { return m_smallCaps; }
    void setSmallCaps(bool smallCaps) { m_smallCaps = smallCaps; }

    bool isSuperscript() const { return m_superscript; }
    void setSuperscript(bool superscript) { m_superscript = superscript; }

    bool isSubscript() const { return m_subscript; }
    void setSubscript(bool subscript) { m_subscript = subscript; }

    // Color
    QColor color() const { return m_color; }
    void setColor(const QColor& color) { m_color = color; }

    QColor backgroundColor() const { return m_backgroundColor; }
    void setBackgroundColor(const QColor& color) { m_backgroundColor = color; }

    // Tracking (letter spacing) in em units
    double tracking() const { return m_tracking; }
    void setTracking(double tracking) { m_tracking = tracking; }

    // Convert to QFont
    QFont toQFont() const;

    // Merge with another style (other overrides this)
    CharacterStyle merged(const CharacterStyle& other) const;

    bool operator==(const CharacterStyle& other) const;
    bool operator!=(const CharacterStyle& other) const { return !(*this == other); }

private:
    QString m_fontFamily = "Latin Modern Roman";
    double m_fontSize = 12.0;
    bool m_bold = false;
    bool m_italic = false;
    bool m_underline = false;
    bool m_strikethrough = false;
    bool m_smallCaps = false;
    bool m_superscript = false;
    bool m_subscript = false;
    QColor m_color = Qt::black;
    QColor m_backgroundColor = Qt::transparent;
    double m_tracking = 0;
};

} // namespace fklatex

#endif // FKLATEX_CHARACTERSTYLE_H
