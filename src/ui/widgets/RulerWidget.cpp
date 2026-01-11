#include "RulerWidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <cmath>

namespace fklatex {

RulerWidget::RulerWidget(Orientation orientation, QWidget* parent)
    : QWidget(parent)
    , m_orientation(orientation)
{
    setMouseTracking(true);

    if (orientation == Horizontal) {
        setFixedHeight(RulerSize);
        setCursor(Qt::SplitVCursor);
    } else {
        setFixedWidth(RulerSize);
        setCursor(Qt::SplitHCursor);
    }
}

void RulerWidget::setOrigin(double origin) {
    if (m_origin != origin) {
        m_origin = origin;
        update();
    }
}

void RulerWidget::setZoom(double zoom) {
    if (m_zoom != zoom) {
        m_zoom = zoom;
        update();
    }
}

void RulerWidget::setMousePosition(double pos) {
    if (m_mousePos != pos) {
        m_mousePos = pos;
        update();
    }
}

void RulerWidget::clearMousePosition() {
    m_mousePos = -1;
    update();
}

void RulerWidget::setUnit(const QString& unit) {
    m_unit = unit;
    update();
}

void RulerWidget::setUnitScale(double scale) {
    m_unitScale = scale;
    update();
}

double RulerWidget::positionToScene(int pixelPos) const {
    return (pixelPos / m_zoom) + m_origin;
}

int RulerWidget::sceneToPosition(double scenePos) const {
    return static_cast<int>((scenePos - m_origin) * m_zoom);
}

void RulerWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);

    // Background
    painter.fillRect(rect(), QColor(240, 240, 240));

    // Border
    painter.setPen(QColor(180, 180, 180));
    if (m_orientation == Horizontal) {
        painter.drawLine(0, height() - 1, width(), height() - 1);
    } else {
        painter.drawLine(width() - 1, 0, width() - 1, height());
    }

    // Calculate tick spacing based on zoom
    // We want ticks roughly every 50-100 pixels
    double baseInterval = 50.0 / m_zoom;  // Scene units per 50 pixels

    // Round to nice numbers
    double magnitude = std::pow(10, std::floor(std::log10(baseInterval)));
    double normalized = baseInterval / magnitude;

    double niceInterval;
    if (normalized <= 1) niceInterval = magnitude;
    else if (normalized <= 2) niceInterval = 2 * magnitude;
    else if (normalized <= 5) niceInterval = 5 * magnitude;
    else niceInterval = 10 * magnitude;

    // Convert to display units
    double displayInterval = niceInterval / m_unitScale;

    // Calculate start position
    double sceneStart = m_origin;
    double sceneEnd = (m_orientation == Horizontal)
        ? m_origin + width() / m_zoom
        : m_origin + height() / m_zoom;

    double firstTick = std::ceil(sceneStart / niceInterval) * niceInterval;

    painter.setPen(QColor(60, 60, 60));
    QFont font = painter.font();
    font.setPixelSize(9);
    painter.setFont(font);

    for (double pos = firstTick; pos <= sceneEnd; pos += niceInterval) {
        int pixelPos = sceneToPosition(pos);
        double displayValue = pos / m_unitScale;

        if (m_orientation == Horizontal) {
            // Major tick
            painter.drawLine(pixelPos, height() - 8, pixelPos, height() - 1);

            // Label
            QString label = QString::number(displayValue, 'f', 0);
            QRect textRect(pixelPos - 30, 2, 60, 12);
            painter.drawText(textRect, Qt::AlignCenter, label);

            // Minor ticks
            for (int i = 1; i < 5; ++i) {
                int minorPixel = sceneToPosition(pos + (niceInterval * i / 5));
                int tickHeight = (i == 2 || i == 4) ? 5 : 3;
                painter.drawLine(minorPixel, height() - tickHeight, minorPixel, height() - 1);
            }
        } else {
            // Major tick
            painter.drawLine(width() - 8, pixelPos, width() - 1, pixelPos);

            // Label (rotated)
            painter.save();
            painter.translate(2, pixelPos);
            painter.rotate(-90);
            QString label = QString::number(displayValue, 'f', 0);
            painter.drawText(-30, 0, 60, 12, Qt::AlignCenter, label);
            painter.restore();

            // Minor ticks
            for (int i = 1; i < 5; ++i) {
                int minorPixel = sceneToPosition(pos + (niceInterval * i / 5));
                int tickWidth = (i == 2 || i == 4) ? 5 : 3;
                painter.drawLine(width() - tickWidth, minorPixel, width() - 1, minorPixel);
            }
        }
    }

    // Draw mouse position indicator
    if (m_mousePos >= 0) {
        int pixelPos = sceneToPosition(m_mousePos);
        painter.setPen(QPen(QColor(255, 0, 0), 1));

        if (m_orientation == Horizontal) {
            painter.drawLine(pixelPos, 0, pixelPos, height());
        } else {
            painter.drawLine(0, pixelPos, width(), pixelPos);
        }
    }

    // Draw dragging indicator
    if (m_dragging) {
        painter.fillRect(rect(), QColor(100, 150, 255, 50));
    }
}

void RulerWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        update();
    }
}

void RulerWidget::mouseMoveEvent(QMouseEvent* event) {
    double pos;
    if (m_orientation == Horizontal) {
        pos = positionToScene(event->pos().x());
    } else {
        pos = positionToScene(event->pos().y());
    }
    setMousePosition(pos);
}

void RulerWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (m_dragging && event->button() == Qt::LeftButton) {
        m_dragging = false;

        double pos;
        if (m_orientation == Horizontal) {
            pos = positionToScene(event->pos().x());
        } else {
            pos = positionToScene(event->pos().y());
        }

        emit guidelineRequested(pos);
        update();
    }
}

void RulerWidget::leaveEvent(QEvent* event) {
    Q_UNUSED(event)
    clearMousePosition();
}

} // namespace fklatex
