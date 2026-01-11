#include "PagesPanel.h"
#include "../../core/document/Document.h"
#include "../../core/document/Page.h"
#include "../../core/frames/Frame.h"
#include <QListWidget>
#include <QToolButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPainter>
#include <QPixmap>

namespace fklatex {

PagesPanel::PagesPanel(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);

    m_pageList = new QListWidget(this);
    m_pageList->setIconSize(QSize(60, 80));
    m_pageList->setViewMode(QListView::IconMode);
    m_pageList->setFlow(QListView::TopToBottom);
    m_pageList->setWrapping(false);
    m_pageList->setResizeMode(QListView::Adjust);
    layout->addWidget(m_pageList);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(4);

    m_addButton = new QToolButton(this);
    m_addButton->setText("+");
    m_addButton->setToolTip(tr("Add Page"));
    buttonLayout->addWidget(m_addButton);

    m_deleteButton = new QToolButton(this);
    m_deleteButton->setText("-");
    m_deleteButton->setToolTip(tr("Delete Page"));
    buttonLayout->addWidget(m_deleteButton);

    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);

    connect(m_pageList, &QListWidget::currentRowChanged,
            this, &PagesPanel::onSelectionChanged);
    connect(m_addButton, &QToolButton::clicked,
            this, &PagesPanel::onAddPageClicked);
    connect(m_deleteButton, &QToolButton::clicked,
            this, &PagesPanel::onDeletePageClicked);
}

void PagesPanel::setDocument(Document* doc) {
    if (m_document) {
        disconnect(m_document, nullptr, this, nullptr);
    }

    m_document = doc;

    if (m_document) {
        connect(m_document, &Document::pageAdded, this, &PagesPanel::onPageAdded);
        connect(m_document, &Document::pageRemoved, this, &PagesPanel::onPageRemoved);
    }

    updatePageList();
}

void PagesPanel::updatePageList() {
    m_pageList->clear();

    if (!m_document) return;

    for (int i = 0; i < m_document->pageCount(); ++i) {
        Page* page = m_document->page(i);

        QListWidgetItem* item = new QListWidgetItem(tr("Page %1").arg(i + 1));
        item->setIcon(QIcon(generateThumbnail(page)));
        m_pageList->addItem(item);
    }

    m_deleteButton->setEnabled(m_document->pageCount() > 1);
}

QPixmap PagesPanel::generateThumbnail(Page* page) {
    if (!page) return QPixmap();

    // Thumbnail size
    const int thumbWidth = 60;
    const int thumbHeight = 80;

    QSizeF pageSize = page->pageSize();
    double scale = qMin(thumbWidth / pageSize.width(),
                        thumbHeight / pageSize.height()) * 0.9;

    QPixmap pixmap(thumbWidth, thumbHeight);
    pixmap.fill(Qt::lightGray);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw page background (white rectangle with shadow)
    double pageW = pageSize.width() * scale;
    double pageH = pageSize.height() * scale;
    double pageX = (thumbWidth - pageW) / 2;
    double pageY = (thumbHeight - pageH) / 2;

    // Shadow
    painter.fillRect(QRectF(pageX + 2, pageY + 2, pageW, pageH), QColor(100, 100, 100, 100));

    // Page background
    painter.fillRect(QRectF(pageX, pageY, pageW, pageH), Qt::white);

    // Page border
    painter.setPen(QPen(Qt::gray, 1));
    painter.drawRect(QRectF(pageX, pageY, pageW, pageH));

    // Draw frame representations
    painter.setPen(QPen(QColor(0, 120, 215), 1));
    for (Frame* frame : page->frames()) {
        QRectF geom = frame->geometry();
        QRectF scaledRect(
            pageX + geom.x() * scale,
            pageY + geom.y() * scale,
            geom.width() * scale,
            geom.height() * scale
        );

        // Fill based on frame type
        switch (frame->type()) {
            case Frame::Type::Text:
                painter.fillRect(scaledRect, QColor(200, 220, 255, 150));
                break;
            case Frame::Type::Image:
                painter.fillRect(scaledRect, QColor(220, 255, 200, 150));
                break;
            case Frame::Type::Shape:
                painter.fillRect(scaledRect, QColor(255, 220, 200, 150));
                break;
            default:
                painter.fillRect(scaledRect, QColor(230, 230, 230, 150));
                break;
        }
        painter.drawRect(scaledRect);
    }

    return pixmap;
}

void PagesPanel::onPageAdded(int index) {
    Q_UNUSED(index)
    updatePageList();
}

void PagesPanel::onPageRemoved(int index) {
    Q_UNUSED(index)
    updatePageList();
}

void PagesPanel::onSelectionChanged() {
    int row = m_pageList->currentRow();
    if (row >= 0) {
        emit pageSelected(row);
    }
}

void PagesPanel::onAddPageClicked() {
    if (m_document) {
        m_document->addPage();
    }
    emit requestAddPage();
}

void PagesPanel::onDeletePageClicked() {
    if (!m_document || m_document->pageCount() <= 1) return;

    int row = m_pageList->currentRow();
    if (row >= 0) {
        m_document->removePage(row);
        emit requestDeletePage(row);
    }
}

} // namespace fklatex
