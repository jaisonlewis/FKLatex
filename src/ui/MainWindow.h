#ifndef FKLATEX_MAINWINDOW_H
#define FKLATEX_MAINWINDOW_H

#include <QMainWindow>
#include <memory>

namespace fklatex {

class Document;
class CanvasScene;
class CanvasView;
class Tool;
class SelectionTool;
class FrameTool;
class ShapeTool;
class LayoutTool;
class PagesPanel;
class LayersPanel;
class PropertiesPanel;
class LaTeXCodeView;
class LaTeXGenerator;
class FontToolBar;
class ToolPalette;
class MeasurementsBar;
class ColorStrokeBar;
class DebugPanel;
class ToolOptionsBar;
class TeXCompiler;
class PDFPreview;
class RulerWidget;
class ElementsPanel;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

    Document* currentDocument() const { return m_document.get(); }

public slots:
    void newDocument();
    void openDocument(const QString& path = QString());
    void saveDocument();
    void saveDocumentAs();
    void closeDocument();

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    // File menu
    void onNew();
    void onOpen();
    void onSave();
    void onSaveAs();
    void onImportTeX();
    void onExportTeX();
    void onExportPDF();

    // Edit menu
    void onUndo();
    void onRedo();
    void onCut();
    void onCopy();
    void onPaste();
    void onDelete();
    void onSelectAll();

    // View menu
    void onZoomIn();
    void onZoomOut();
    void onZoomFit();
    void onZoom100();
    void onToggleGuides();
    void onToggleMargins();

    // Insert menu
    void onInsertTextFrame();
    void onInsertImageFrame();
    void onAddPage();

    // Tool changes
    void onToolAction(QAction* action);
    void onToolChanged(Tool* tool);

    // Document changes
    void onSelectionChanged();
    void onDocumentModified();
    void onZoomChanged(double level);

    // LaTeX
    void onUpdateLaTeX();
    void onCompileLaTeX();
    void onRefreshFromCode();  // Sync code editor back to canvas

    // Font
    void onFontFormatChanged();

private:
    void setupUI();
    void setupMenus();
    void setupToolbars();
    void setupDockWidgets();
    void setupStatusBar();
    void setupConnections();

    void loadSettings();
    void saveSettings();

    void updateWindowTitle();
    void updateActions();
    void setCurrentTool(Tool* tool);

    bool maybeSave();

    QIcon createToolIcon(const QString& type);

    // Core widgets
    CanvasView* m_canvasView = nullptr;
    CanvasScene* m_canvasScene = nullptr;

    // Document
    std::unique_ptr<Document> m_document;
    QString m_currentFilePath;

    // Tools
    SelectionTool* m_selectionTool = nullptr;
    FrameTool* m_textFrameTool = nullptr;
    FrameTool* m_imageFrameTool = nullptr;
    ShapeTool* m_rectangleTool = nullptr;
    ShapeTool* m_ovalTool = nullptr;
    ShapeTool* m_lineTool = nullptr;
    ShapeTool* m_polygonTool = nullptr;
    ShapeTool* m_circleTool = nullptr;
    LayoutTool* m_columnsTool = nullptr;
    LayoutTool* m_blockTool = nullptr;
    Tool* m_currentTool = nullptr;

    // Dock widgets
    PagesPanel* m_pagesPanel = nullptr;
    LayersPanel* m_layersPanel = nullptr;
    PropertiesPanel* m_propertiesPanel = nullptr;

    // LaTeX view
    LaTeXCodeView* m_latexView = nullptr;
    LaTeXGenerator* m_latexGenerator = nullptr;

    // Font toolbar
    FontToolBar* m_fontToolBar = nullptr;

    // Tool palette
    ToolPalette* m_toolPalette = nullptr;

    // Measurements bar (status bar)
    MeasurementsBar* m_measurementsBar = nullptr;

    // Color/Stroke bar
    ColorStrokeBar* m_colorStrokeBar = nullptr;

    // Debug panel
    DebugPanel* m_debugPanel = nullptr;

    // Elements panel (clipart/design elements)
    ElementsPanel* m_elementsPanel = nullptr;

    // Tool options bar
    ToolOptionsBar* m_toolOptionsBar = nullptr;

    // TeX compiler and PDF preview
    TeXCompiler* m_texCompiler = nullptr;
    PDFPreview* m_pdfPreview = nullptr;

    // Rulers
    RulerWidget* m_horizontalRuler = nullptr;
    RulerWidget* m_verticalRuler = nullptr;

    // Actions
    QAction* m_undoAction = nullptr;
    QAction* m_redoAction = nullptr;
    QAction* m_cutAction = nullptr;
    QAction* m_copyAction = nullptr;
    QAction* m_pasteAction = nullptr;
    QAction* m_deleteAction = nullptr;

    QActionGroup* m_toolActionGroup = nullptr;
    QAction* m_selectionToolAction = nullptr;
    QAction* m_textFrameToolAction = nullptr;
    QAction* m_imageFrameToolAction = nullptr;

    QAction* m_showGuidesAction = nullptr;
    QAction* m_showMarginsAction = nullptr;
};

} // namespace fklatex

#endif // FKLATEX_MAINWINDOW_H
