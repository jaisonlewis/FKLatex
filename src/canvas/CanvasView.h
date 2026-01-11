#ifndef FKLATEX_CANVASVIEW_H
#define FKLATEX_CANVASVIEW_H

#include <QGraphicsView>

namespace fklatex {

class CanvasScene;

class CanvasView : public QGraphicsView {
    Q_OBJECT

public:
    explicit CanvasView(QWidget* parent = nullptr);
    ~CanvasView() override = default;

    void setCanvasScene(CanvasScene* scene);
    CanvasScene* canvasScene() const;

    // Zoom
    double zoomLevel() const { return m_zoomLevel; }
    void setZoomLevel(double level);
    void zoomIn();
    void zoomOut();
    void zoomToFit();
    void zoomToWidth();
    void zoomToSelection();
    void zoomTo100();

    // Zoom limits
    static constexpr double MinZoom = 0.1;   // 10%
    static constexpr double MaxZoom = 10.0;  // 1000%

    // Navigation
    void goToPage(int pageIndex);
    int currentPage() const { return m_currentPage; }

    // View modes
    enum class ViewMode { Single, Facing, Continuous };
    ViewMode viewMode() const { return m_viewMode; }
    void setViewMode(ViewMode mode);

signals:
    void zoomChanged(double level);
    void currentPageChanged(int page);
    void viewModeChanged(ViewMode mode);

protected:
    void wheelEvent(QWheelEvent* event) override;
    void drawBackground(QPainter* painter, const QRectF& rect) override;
    void resizeEvent(QResizeEvent* event) override;
    void scrollContentsBy(int dx, int dy) override;
    void mousePressEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    void updateCurrentPage();
    void applyZoom();
    void updatePageLayout();

    double m_zoomLevel = 1.0;
    int m_currentPage = 0;
    ViewMode m_viewMode = ViewMode::Continuous;
};

} // namespace fklatex

#endif // FKLATEX_CANVASVIEW_H
