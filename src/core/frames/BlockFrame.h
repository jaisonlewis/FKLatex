#ifndef FKLATEX_BLOCKFRAME_H
#define FKLATEX_BLOCKFRAME_H

#include "Frame.h"
#include <QColor>

namespace fklatex {

/**
 * @brief A frame representing a Beamer-style block
 *
 * Blocks have a title bar and content area, similar to Beamer's
 * block, alertblock, and exampleblock environments.
 */
class BlockFrame : public Frame {
    Q_OBJECT

public:
    enum class BlockType {
        Normal,     // Regular block (blue/teal)
        Alert,      // Alert block (red/orange)
        Example,    // Example block (green)
        Definition, // Definition block
        Theorem,    // Theorem block
        Custom      // Custom colors
    };
    Q_ENUM(BlockType)

    explicit BlockFrame(BlockType blockType = BlockType::Normal, QObject* parent = nullptr);
    ~BlockFrame() override = default;

    Type type() const override { return Type::Block; }
    QString typeName() const override { return tr("Block"); }

    // Block type
    BlockType blockType() const { return m_blockType; }
    void setBlockType(BlockType type);

    // Block title
    QString title() const { return m_title; }
    void setTitle(const QString& title);

    // Block content (plain text for now)
    QString content() const { return m_content; }
    void setContent(const QString& content);

    // Title bar colors
    QColor titleBackgroundColor() const { return m_titleBgColor; }
    void setTitleBackgroundColor(const QColor& color);

    QColor titleTextColor() const { return m_titleTextColor; }
    void setTitleTextColor(const QColor& color);

    // Content area colors
    QColor contentBackgroundColor() const { return m_contentBgColor; }
    void setContentBackgroundColor(const QColor& color);

    QColor contentTextColor() const { return m_contentTextColor; }
    void setContentTextColor(const QColor& color);

    // Title bar height (in points)
    double titleHeight() const { return m_titleHeight; }
    void setTitleHeight(double height);

    // Corner radius for rounded blocks
    double cornerRadius() const { return m_cornerRadius; }
    void setCornerRadius(double radius);

    // Frame cloning
    Frame* clone() const override;

    // LaTeX generation
    QString toLaTeX(const LaTeXGenerator& generator) const override;

    // Get default colors for block type
    static QColor defaultTitleBgColor(BlockType type);
    static QColor defaultTitleTextColor(BlockType type);
    static QColor defaultContentBgColor(BlockType type);
    static QColor defaultContentTextColor(BlockType type);

signals:
    void blockTypeChanged();
    void titleChanged();
    void contentChanged();
    void colorsChanged();

private:
    void applyDefaultColors();

    BlockType m_blockType;
    QString m_title;
    QString m_content;

    QColor m_titleBgColor;
    QColor m_titleTextColor;
    QColor m_contentBgColor;
    QColor m_contentTextColor;

    double m_titleHeight = 30;  // Default 30pt title height
    double m_cornerRadius = 4;  // Default 4pt corner radius
};

} // namespace fklatex

#endif // FKLATEX_BLOCKFRAME_H
