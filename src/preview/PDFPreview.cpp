#include "PDFPreview.h"
#include <QVBoxLayout>
#include <QFile>

namespace fklatex {

PDFPreview::PDFPreview(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setAlignment(Qt::AlignCenter);

    m_pageLabel = new QLabel();
    m_pageLabel->setAlignment(Qt::AlignCenter);
    m_pageLabel->setText(tr("No PDF loaded"));
    m_scrollArea->setWidget(m_pageLabel);

    layout->addWidget(m_scrollArea);
}

void PDFPreview::loadPDF(const QByteArray& pdfData) {
    m_pdfData = pdfData;

#ifdef FKLATEX_HAS_POPPLER
    // TODO: Use Poppler to render PDF
    m_pageLabel->setText(tr("PDF rendering requires Poppler"));
#else
    m_pageLabel->setText(tr("PDF preview not available\n(Poppler not installed)"));
#endif
}

void PDFPreview::loadPDF(const QString& filePath) {
    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly)) {
        loadPDF(file.readAll());
    } else {
        emit loadError(tr("Failed to open PDF file"));
    }
}

void PDFPreview::clear() {
    m_pdfData.clear();
    m_pageCount = 0;
    m_currentPage = 0;
    m_pageLabel->setText(tr("No PDF loaded"));
    m_pageLabel->setPixmap(QPixmap());
}

void PDFPreview::goToPage(int page) {
    if (page >= 0 && page < m_pageCount && page != m_currentPage) {
        m_currentPage = page;
        renderCurrentPage();
        emit pageChanged(m_currentPage);
    }
}

void PDFPreview::setZoomLevel(double level) {
    if (level > 0 && level != m_zoomLevel) {
        m_zoomLevel = level;
        renderCurrentPage();
        emit zoomChanged(m_zoomLevel);
    }
}

void PDFPreview::renderCurrentPage() {
    // TODO: Implement with Poppler when available
}

} // namespace fklatex
