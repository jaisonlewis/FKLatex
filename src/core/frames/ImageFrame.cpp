#include "ImageFrame.h"
#include "../../latex/generator/LaTeXGenerator.h"
#include <QImageReader>

namespace fklatex {

ImageFrame::ImageFrame(QObject* parent)
    : Frame(parent)
{
    setName(tr("Image Frame"));
}

bool ImageFrame::loadImage(const QString& path) {
    QImageReader reader(path);
    reader.setAutoTransform(true);

    QImage img = reader.read();
    if (img.isNull()) {
        return false;
    }

    m_imagePath = path;
    m_image = img;
    m_cachedPixmap = QPixmap();
    emit imageChanged();
    emit contentChanged();
    return true;
}

void ImageFrame::clearImage() {
    m_imagePath.clear();
    m_image = QImage();
    m_cachedPixmap = QPixmap();
    emit imageChanged();
    emit contentChanged();
}

QPixmap ImageFrame::pixmap() const {
    if (m_cachedPixmap.isNull() && !m_image.isNull()) {
        m_cachedPixmap = QPixmap::fromImage(m_image);
    }
    return m_cachedPixmap;
}

void ImageFrame::setFitMode(FitMode mode) {
    if (m_fitMode != mode) {
        m_fitMode = mode;
        emit fitModeChanged();
        emit contentChanged();
    }
}

void ImageFrame::setImageOffset(const QPointF& offset) {
    if (m_imageOffset != offset) {
        m_imageOffset = offset;
        emit imageOffsetChanged();
        emit contentChanged();
    }
}

void ImageFrame::setImageScale(double scale) {
    if (scale < 0.01) scale = 0.01;
    if (!qFuzzyCompare(m_imageScale, scale)) {
        m_imageScale = scale;
        emit imageScaleChanged();
        emit contentChanged();
    }
}

Frame* ImageFrame::clone() const {
    ImageFrame* copy = new ImageFrame();
    copyPropertiesTo(copy);

    copy->m_imagePath = m_imagePath;
    copy->m_image = m_image;
    copy->m_fitMode = m_fitMode;
    copy->m_imageOffset = m_imageOffset;
    copy->m_imageScale = m_imageScale;

    return copy;
}

QString ImageFrame::toLaTeX(const LaTeXGenerator& generator) const {
    return generator.generateImageFrame(this);
}

} // namespace fklatex
