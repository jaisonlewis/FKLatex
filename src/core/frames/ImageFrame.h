#ifndef FKLATEX_IMAGEFRAME_H
#define FKLATEX_IMAGEFRAME_H

#include "Frame.h"
#include <QImage>
#include <QPixmap>

namespace fklatex {

class ImageFrame : public Frame {
    Q_OBJECT

public:
    enum class FitMode {
        None,           // Original size, may crop or have empty space
        Proportional,   // Scale to fit, maintain aspect ratio
        Fill,           // Scale to fill, may crop
        Stretch         // Scale to fit exactly, distort if needed
    };
    Q_ENUM(FitMode)

    explicit ImageFrame(QObject* parent = nullptr);
    ~ImageFrame() override = default;

    Type type() const override { return Type::Image; }
    QString typeName() const override { return tr("Image Frame"); }

    // Image source
    QString imagePath() const { return m_imagePath; }
    bool loadImage(const QString& path);
    void clearImage();

    bool hasImage() const { return !m_image.isNull(); }
    QImage image() const { return m_image; }
    QPixmap pixmap() const;

    // Fit mode
    FitMode fitMode() const { return m_fitMode; }
    void setFitMode(FitMode mode);

    // Image offset within frame (for manual positioning)
    QPointF imageOffset() const { return m_imageOffset; }
    void setImageOffset(const QPointF& offset);

    // Image scale (1.0 = 100%)
    double imageScale() const { return m_imageScale; }
    void setImageScale(double scale);

    // Frame cloning
    Frame* clone() const override;

    // LaTeX generation
    QString toLaTeX(const LaTeXGenerator& generator) const override;

signals:
    void imageChanged();
    void fitModeChanged();
    void imageOffsetChanged();
    void imageScaleChanged();

private:
    QString m_imagePath;
    QImage m_image;
    mutable QPixmap m_cachedPixmap;
    FitMode m_fitMode = FitMode::Proportional;
    QPointF m_imageOffset;
    double m_imageScale = 1.0;
};

} // namespace fklatex

#endif // FKLATEX_IMAGEFRAME_H
