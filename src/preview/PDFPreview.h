#ifndef FKLATEX_PDFPREVIEW_H
#define FKLATEX_PDFPREVIEW_H

#include <QWidget>
#include <QLabel>
#include <QScrollArea>

namespace fklatex {

class PDFPreview : public QWidget {
    Q_OBJECT

public:
    explicit PDFPreview(QWidget* parent = nullptr);
    ~PDFPreview() override = default;

    void loadPDF(const QByteArray& pdfData);
    void loadPDF(const QString& filePath);
    void clear();

    int currentPage() const { return m_currentPage; }
    int pageCount() const { return m_pageCount; }
    void goToPage(int page);

    double zoomLevel() const { return m_zoomLevel; }
    void setZoomLevel(double level);

signals:
    void pageChanged(int page);
    void zoomChanged(double level);
    void loadError(const QString& message);

private:
    void renderCurrentPage();

    QScrollArea* m_scrollArea;
    QLabel* m_pageLabel;
    int m_currentPage = 0;
    int m_pageCount = 0;
    double m_zoomLevel = 1.0;
    QByteArray m_pdfData;
};

} // namespace fklatex

#endif // FKLATEX_PDFPREVIEW_H
