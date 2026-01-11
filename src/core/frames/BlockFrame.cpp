#include "BlockFrame.h"
#include "../../latex/generator/LaTeXGenerator.h"

namespace fklatex {

BlockFrame::BlockFrame(BlockType blockType, QObject* parent)
    : Frame(parent)
    , m_blockType(blockType)
{
    setName(tr("Block"));
    m_title = tr("Block Title");
    m_content = tr("Block content goes here.");
    applyDefaultColors();
}

void BlockFrame::setBlockType(BlockType type) {
    if (m_blockType != type) {
        m_blockType = type;
        applyDefaultColors();
        emit blockTypeChanged();
        emit Frame::contentChanged();
    }
}

void BlockFrame::setTitle(const QString& title) {
    if (m_title != title) {
        m_title = title;
        emit titleChanged();
        emit Frame::contentChanged();
    }
}

void BlockFrame::setContent(const QString& content) {
    if (m_content != content) {
        m_content = content;
        emit contentChanged();
        emit Frame::contentChanged();
    }
}

void BlockFrame::setTitleBackgroundColor(const QColor& color) {
    if (m_titleBgColor != color) {
        m_titleBgColor = color;
        emit colorsChanged();
        emit Frame::contentChanged();
    }
}

void BlockFrame::setTitleTextColor(const QColor& color) {
    if (m_titleTextColor != color) {
        m_titleTextColor = color;
        emit colorsChanged();
        emit Frame::contentChanged();
    }
}

void BlockFrame::setContentBackgroundColor(const QColor& color) {
    if (m_contentBgColor != color) {
        m_contentBgColor = color;
        emit colorsChanged();
        emit Frame::contentChanged();
    }
}

void BlockFrame::setContentTextColor(const QColor& color) {
    if (m_contentTextColor != color) {
        m_contentTextColor = color;
        emit colorsChanged();
        emit Frame::contentChanged();
    }
}

void BlockFrame::setTitleHeight(double height) {
    if (height < 10) height = 10;
    if (!qFuzzyCompare(m_titleHeight, height)) {
        m_titleHeight = height;
        emit Frame::contentChanged();
    }
}

void BlockFrame::setCornerRadius(double radius) {
    if (radius < 0) radius = 0;
    if (!qFuzzyCompare(m_cornerRadius, radius)) {
        m_cornerRadius = radius;
        emit Frame::contentChanged();
    }
}

void BlockFrame::applyDefaultColors() {
    m_titleBgColor = defaultTitleBgColor(m_blockType);
    m_titleTextColor = defaultTitleTextColor(m_blockType);
    m_contentBgColor = defaultContentBgColor(m_blockType);
    m_contentTextColor = defaultContentTextColor(m_blockType);
}

QColor BlockFrame::defaultTitleBgColor(BlockType type) {
    switch (type) {
        case BlockType::Normal:
            return QColor(0, 83, 155);      // Dark blue
        case BlockType::Alert:
            return QColor(180, 60, 60);     // Dark red
        case BlockType::Example:
            return QColor(60, 120, 60);     // Dark green
        case BlockType::Definition:
            return QColor(100, 60, 120);    // Purple
        case BlockType::Theorem:
            return QColor(60, 100, 120);    // Teal
        case BlockType::Custom:
        default:
            return QColor(100, 100, 100);   // Gray
    }
}

QColor BlockFrame::defaultTitleTextColor(BlockType type) {
    Q_UNUSED(type)
    return Qt::white;
}

QColor BlockFrame::defaultContentBgColor(BlockType type) {
    switch (type) {
        case BlockType::Normal:
            return QColor(230, 240, 250);   // Light blue
        case BlockType::Alert:
            return QColor(255, 240, 240);   // Light red/pink
        case BlockType::Example:
            return QColor(240, 255, 240);   // Light green
        case BlockType::Definition:
            return QColor(250, 245, 255);   // Light purple
        case BlockType::Theorem:
            return QColor(245, 250, 255);   // Light teal
        case BlockType::Custom:
        default:
            return QColor(245, 245, 245);   // Light gray
    }
}

QColor BlockFrame::defaultContentTextColor(BlockType type) {
    Q_UNUSED(type)
    return Qt::black;
}

Frame* BlockFrame::clone() const {
    BlockFrame* copy = new BlockFrame(m_blockType);
    copyPropertiesTo(copy);

    copy->m_title = m_title;
    copy->m_content = m_content;
    copy->m_titleBgColor = m_titleBgColor;
    copy->m_titleTextColor = m_titleTextColor;
    copy->m_contentBgColor = m_contentBgColor;
    copy->m_contentTextColor = m_contentTextColor;
    copy->m_titleHeight = m_titleHeight;
    copy->m_cornerRadius = m_cornerRadius;

    return copy;
}

QString BlockFrame::toLaTeX(const LaTeXGenerator& generator) const {
    return generator.generateBlockFrame(this);
}

} // namespace fklatex
