#include "ImageFrameItem.h"
#include "../../core/frames/ImageFrame.h"
#include <QPainter>
#include <QStyleOptionGraphicsItem>
#include <QGraphicsSceneMouseEvent>
#include <QFileDialog>
#include <QApplication>

namespace fklatex {

ImageFrameItem::ImageFrameItem(ImageFrame* frame, QGraphicsItem* parent)
    : FrameItem(frame, parent)
{
}

ImageFrame* ImageFrameItem::imageFrame() const {
    return static_cast<ImageFrame*>(m_frame);
}

void ImageFrameItem::paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) {
    Q_UNUSED(widget)

    ImageFrame* imgFrame = imageFrame();
    if (!imgFrame) return;

    QRectF contentRect = rect();
    painter->setRenderHint(QPainter::SmoothPixmapTransform);

    if (imgFrame->hasImage()) {
        // Draw the image
        QPixmap pixmap = imgFrame->pixmap();

        switch (imgFrame->fitMode()) {
            case ImageFrame::FitMode::None: {
                // Draw at original size with offset
                QPointF offset = imgFrame->imageOffset();
                painter->drawPixmap(contentRect.topLeft() + offset, pixmap);
                break;
            }
            case ImageFrame::FitMode::Proportional: {
                // Scale to fit while maintaining aspect ratio
                QSizeF scaledSize = pixmap.size().scaled(contentRect.size().toSize(), Qt::KeepAspectRatio);
                QRectF targetRect(
                    contentRect.x() + (contentRect.width() - scaledSize.width()) / 2,
                    contentRect.y() + (contentRect.height() - scaledSize.height()) / 2,
                    scaledSize.width(), scaledSize.height()
                );
                painter->drawPixmap(targetRect.toRect(), pixmap);
                break;
            }
            case ImageFrame::FitMode::Fill: {
                // Scale to fill, crop if needed
                QSizeF scaledSize = pixmap.size().scaled(contentRect.size().toSize(), Qt::KeepAspectRatioByExpanding);
                QRectF sourceRect(
                    (pixmap.width() - scaledSize.width() * pixmap.width() / scaledSize.width()) / 2,
                    (pixmap.height() - scaledSize.height() * pixmap.height() / scaledSize.height()) / 2,
                    pixmap.width() * contentRect.width() / scaledSize.width(),
                    pixmap.height() * contentRect.height() / scaledSize.height()
                );
                painter->drawPixmap(contentRect.toRect(), pixmap, sourceRect.toRect());
                break;
            }
            case ImageFrame::FitMode::Stretch: {
                // Stretch to fit exactly
                painter->drawPixmap(contentRect.toRect(), pixmap);
                break;
            }
        }
    } else {
        // Draw placeholder
        painter->setBrush(QColor(240, 240, 240));
        painter->setPen(QPen(QColor(180, 180, 180), 1, Qt::DashLine));
        painter->drawRect(contentRect);

        // Draw X
        painter->setPen(QPen(QColor(180, 180, 180), 1));
        painter->drawLine(contentRect.topLeft(), contentRect.bottomRight());
        painter->drawLine(contentRect.topRight(), contentRect.bottomLeft());

        // Draw hint text
        painter->setPen(Qt::darkGray);
        QFont font = painter->font();
        font.setPointSize(10);
        painter->setFont(font);
        painter->drawText(contentRect, Qt::AlignCenter, "Double-click to\nimport image");
    }

    // Draw frame border
    Stroke stroke = imgFrame->stroke();
    if (stroke.isVisible()) {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(stroke.color, stroke.width, stroke.style));
        painter->drawRect(contentRect);
    }

    // Draw selection
    if (option->state & QStyle::State_Selected) {
        painter->setBrush(Qt::NoBrush);
        painter->setPen(QPen(Qt::blue, 1, Qt::SolidLine));
        painter->drawRect(contentRect);
        paintSelectionHandles(painter);
    }
}

void ImageFrameItem::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) {
    Q_UNUSED(event)

    ImageFrame* imgFrame = imageFrame();
    if (!imgFrame) return;

    // Open file dialog to select an image
    QString filePath = QFileDialog::getOpenFileName(
        nullptr,
        QObject::tr("Import Image"),
        QString(),
        QObject::tr("Images (*.png *.jpg *.jpeg *.gif *.bmp *.svg);;All Files (*)")
    );

    if (!filePath.isEmpty()) {
        if (imgFrame->loadImage(filePath)) {
            update();
        }
    }
}

void ImageFrameItem::paintContent(QPainter* painter, const QRectF& rect) {
    // All painting is done in paint() override
    Q_UNUSED(painter)
    Q_UNUSED(rect)
}

} // namespace fklatex
