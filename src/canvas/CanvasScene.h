#ifndef FKLATEX_CANVASSCENE_H
#define FKLATEX_CANVASSCENE_H

#include <QGraphicsScene>
#include <QList>
#include <QMap>

namespace fklatex {

class Document;
class Page;
class Frame;
class Tool;
class PageItem;
class FrameItem;
class GuidelineItem;

class CanvasScene : public QGraphicsScene {
    Q_OBJECT

public:
    explicit CanvasScene(QObject* parent = nullptr);
    ~CanvasScene() override;

    // Document
    Document* document() const { return m_document; }
    void setDocument(Document* document);

    // View settings
    bool showGuides() const { return m_showGuides; }
    void setShowGuides(bool show);

    bool showMargins() const { return m_showMargins; }
    void setShowMargins(bool show);

    bool showBaseline() const { return m_showBaseline; }
    void setShowBaseline(bool show);

    bool snapToGuides() const { return m_snapToGuides; }
    void setSnapToGuides(bool snap);

    bool snapToGrid() const { return m_snapToGrid; }
    void setSnapToGrid(bool snap);

    double gridSize() const { return m_gridSize; }
    void setGridSize(double size);

    bool showGrid() const { return m_showGrid; }
    void setShowGrid(bool show);

    bool showRulers() const { return m_showRulers; }
    void setShowRulers(bool show);

    // Guidelines
    void addHorizontalGuideline(double y);
    void addVerticalGuideline(double x);
    void removeGuideline(GuidelineItem* guideline);
    void clearGuidelines();
    QList<GuidelineItem*> guidelines() const { return m_guidelines; }
    void updateGuidelinesGeometry();

    // Page items
    PageItem* pageItem(int pageIndex) const;
    int pageItemCount() const { return m_pageItems.size(); }

    // Frame items
    FrameItem* frameItemForFrame(Frame* frame) const;
    QList<FrameItem*> selectedFrameItems() const;

    // Tool management
    Tool* currentTool() const { return m_currentTool; }
    void setCurrentTool(Tool* tool);

    // Selection
    void selectFrame(Frame* frame, bool exclusive = true);
    void selectFrames(const QList<Frame*>& frames);
    void deselectAll();
    QList<Frame*> selectedFrames() const;

    // Snapping
    QPointF snapPoint(const QPointF& point) const;

    // Rebuild scene from document
    void rebuildScene();

signals:
    void selectionChanged();
    void toolChanged(Tool* tool);
    void viewSettingsChanged();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void drawBackground(QPainter* painter, const QRectF& rect) override;

private slots:
    void onPageAdded(int index, Page* page);
    void onPageRemoved(int index);
    void onFrameAdded(Frame* frame);
    void onFrameRemoved(Frame* frame);
    void onFrameChanged();

private:
    void connectDocument();
    void disconnectDocument();
    void updateSceneRect();
    PageItem* createPageItem(Page* page, int index);
    FrameItem* createFrameItem(Frame* frame, PageItem* pageItem);

    Document* m_document = nullptr;
    Tool* m_currentTool = nullptr;

    QList<PageItem*> m_pageItems;
    QMap<Frame*, FrameItem*> m_frameItemMap;

    // View settings
    bool m_showGuides = true;
    bool m_showMargins = true;
    bool m_showBaseline = false;
    bool m_showGrid = false;
    bool m_showRulers = true;
    bool m_snapToGuides = true;
    bool m_snapToGrid = false;
    double m_gridSize = 10; // points

    // Guidelines
    QList<GuidelineItem*> m_guidelines;

    // Page layout
    double m_pageSpacing = 20; // points between pages
};

} // namespace fklatex

#endif // FKLATEX_CANVASSCENE_H
