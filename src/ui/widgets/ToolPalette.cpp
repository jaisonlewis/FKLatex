#include "ToolPalette.h"
#include "../../canvas/tools/Tool.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QPainter>
#include <QStyleOption>

namespace fklatex {

ToolPalette::ToolPalette(QWidget* parent)
    : QWidget(parent)
{
    setFixedWidth(36);
    setAutoFillBackground(true);

    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(60, 60, 60));
    setPalette(pal);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(2, 4, 2, 4);
    layout->setSpacing(2);
    layout->addStretch();

    m_buttonGroup = new QButtonGroup(this);
    m_buttonGroup->setExclusive(true);
    connect(m_buttonGroup, &QButtonGroup::buttonClicked,
            this, &ToolPalette::onToolButtonClicked);
}

void ToolPalette::addTool(const QString& id, const QString& tooltip,
                          const QIcon& icon, Tool* tool) {
    QToolButton* btn = new QToolButton(this);
    btn->setIcon(icon);
    btn->setIconSize(QSize(24, 24));
    btn->setFixedSize(32, 32);
    btn->setCheckable(true);
    btn->setToolTip(tooltip);
    btn->setProperty("toolId", id);

    // Style the button
    btn->setStyleSheet(R"(
        QToolButton {
            background-color: transparent;
            border: none;
            border-radius: 3px;
        }
        QToolButton:hover {
            background-color: rgba(255, 255, 255, 30);
        }
        QToolButton:checked {
            background-color: rgba(100, 150, 255, 150);
        }
    )");

    // Insert before the stretch
    QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(this->layout());
    if (layout) {
        layout->insertWidget(layout->count() - 1, btn);
    }

    m_buttonGroup->addButton(btn);
    m_toolButtons[id] = btn;
    m_tools[id] = tool;

    // Select first tool by default
    if (m_toolButtons.size() == 1) {
        btn->setChecked(true);
        m_currentToolId = id;
    }
}

void ToolPalette::addSeparator() {
    QFrame* separator = new QFrame(this);
    separator->setFrameShape(QFrame::HLine);
    separator->setFixedHeight(2);
    separator->setStyleSheet("background-color: rgba(255, 255, 255, 50);");

    QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(this->layout());
    if (layout) {
        layout->insertWidget(layout->count() - 1, separator);
    }
}

void ToolPalette::setCurrentTool(const QString& id) {
    if (m_toolButtons.contains(id)) {
        m_toolButtons[id]->setChecked(true);
        m_currentToolId = id;
    }
}

void ToolPalette::onToolButtonClicked(QAbstractButton* button) {
    QString id = button->property("toolId").toString();
    if (m_tools.contains(id)) {
        m_currentToolId = id;
        emit toolSelected(m_tools[id]);
    }
}

QIcon ToolPalette::createIcon(const QString& type) {
    QPixmap pix(24, 24);
    pix.fill(Qt::transparent);

    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(Qt::white, 1.5));

    if (type == "selection") {
        // Arrow cursor
        QPolygonF arrow;
        arrow << QPointF(4, 2) << QPointF(4, 18) << QPointF(8, 14)
              << QPointF(12, 20) << QPointF(14, 18) << QPointF(10, 12)
              << QPointF(15, 12) << QPointF(4, 2);
        p.setBrush(Qt::white);
        p.drawPolygon(arrow);
    }
    else if (type == "text") {
        // Letter T
        p.setFont(QFont("Arial", 16, QFont::Bold));
        p.drawText(pix.rect(), Qt::AlignCenter, "T");
    }
    else if (type == "rectangle") {
        p.setBrush(Qt::NoBrush);
        p.drawRect(4, 6, 16, 12);
    }
    else if (type == "oval") {
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(4, 6, 16, 12);
    }
    else if (type == "line") {
        p.drawLine(4, 20, 20, 4);
    }
    else if (type == "polygon") {
        // Star shape
        QPolygonF star;
        double cx = 12, cy = 12, r1 = 10, r2 = 4;
        for (int i = 0; i < 10; ++i) {
            double angle = i * M_PI / 5 - M_PI / 2;
            double r = (i % 2 == 0) ? r1 : r2;
            star << QPointF(cx + r * cos(angle), cy + r * sin(angle));
        }
        p.setBrush(Qt::NoBrush);
        p.drawPolygon(star);
    }
    else if (type == "image") {
        p.setBrush(Qt::NoBrush);
        p.drawRect(4, 4, 16, 16);
        // X inside
        p.drawLine(4, 4, 20, 20);
        p.drawLine(20, 4, 4, 20);
    }
    else if (type == "zoom") {
        // Magnifying glass
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(4, 4, 12, 12);
        p.drawLine(14, 14, 20, 20);
    }
    else if (type == "pan") {
        // Hand shape
        p.setFont(QFont("Segoe UI Symbol", 14));
        p.drawText(pix.rect(), Qt::AlignCenter, QString::fromUtf8("\u270B"));
    }
    else if (type == "link") {
        // Chain links
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(3, 8, 8, 8);
        p.drawEllipse(13, 8, 8, 8);
        p.drawLine(7, 12, 17, 12);
    }
    else if (type == "table") {
        // Grid
        p.drawRect(4, 4, 16, 16);
        p.drawLine(4, 10, 20, 10);
        p.drawLine(4, 16, 20, 16);
        p.drawLine(10, 4, 10, 20);
        p.drawLine(16, 4, 16, 20);
    }

    return QIcon(pix);
}

} // namespace fklatex
