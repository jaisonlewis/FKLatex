#include "MainWindow.h"
#include "panels/PagesPanel.h"
#include "panels/LayersPanel.h"
#include "panels/PropertiesPanel.h"
#include "panels/ElementsPanel.h"
#include "widgets/LaTeXCodeView.h"
#include "widgets/FontToolBar.h"
#include "widgets/ToolPalette.h"
#include "widgets/MeasurementsBar.h"
#include "widgets/ColorStrokeBar.h"
#include "widgets/DebugPanel.h"
#include "widgets/ToolOptionsBar.h"
#include "widgets/RulerWidget.h"
#include "../app/FKLatexApplication.h"
#include "../app/Settings.h"
#include "../canvas/CanvasScene.h"
#include "../canvas/CanvasView.h"
#include "../canvas/items/FrameItem.h"
#include "../canvas/items/TextFrameItem.h"
#include "../canvas/tools/SelectionTool.h"
#include "../canvas/tools/FrameTool.h"
#include "../canvas/tools/ShapeTool.h"
#include "../canvas/tools/LayoutTool.h"
#include "../core/document/Document.h"
#include "../core/document/Page.h"
#include "../core/frames/Frame.h"
#include "../core/frames/TextFrame.h"
#include "../core/frames/ImageFrame.h"
#include "../core/frames/ShapeFrame.h"
#include "../core/text/TextModel.h"
#include "../core/text/CharacterStyle.h"
#include "../core/text/ParagraphStyle.h"
#include "../latex/generator/LaTeXGenerator.h"
#include "../templates/TemplateManager.h"
#include "../io/TeXImporter.h"
#include "../latex/compiler/TeXCompiler.h"
#include "../preview/PDFPreview.h"
#include "../io/ProjectReader.h"
#include "../io/ProjectWriter.h"
#include "dialogs/NewDocumentDialog.h"

#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QDialog>
#include <QPushButton>
#include <QScrollBar>
#include <QPainter>
#include <cmath>
#include <QDockWidget>
#include <QSplitter>
#include <QMessageBox>
#include <QFileDialog>
#include <QCloseEvent>
#include <QLabel>
#include <QTimer>
#include <QActionGroup>
#include <QRegularExpression>
#include <QProgressDialog>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QClipboard>
#include <QMimeData>
#include <QApplication>

namespace fklatex {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setupUI();
    setupMenus();
    setupToolbars();
    setupDockWidgets();
    setupStatusBar();
    setupConnections();

    loadSettings();

    // Create a new document
    newDocument();

    // Set selection tool as default
    setCurrentTool(m_selectionTool);

    updateWindowTitle();
    updateActions();
}

MainWindow::~MainWindow() {
    saveSettings();
}

void MainWindow::setupUI() {
    setMinimumSize(800, 600);
    resize(1400, 900);

    // Create canvas view
    m_canvasView = new CanvasView(this);
    m_canvasScene = new CanvasScene(this);
    m_canvasView->setCanvasScene(m_canvasScene);

    // Create LaTeX view (editable so users can manually edit code)
    m_latexView = new LaTeXCodeView(this);

    // Create tool palette (vertical toolbar on left)
    m_toolPalette = new ToolPalette(this);

    // Create rulers
    m_horizontalRuler = new RulerWidget(RulerWidget::Horizontal, this);
    m_verticalRuler = new RulerWidget(RulerWidget::Vertical, this);

    // Create canvas with rulers layout
    QWidget* canvasContainer = new QWidget(this);
    QGridLayout* canvasLayout = new QGridLayout(canvasContainer);
    canvasLayout->setContentsMargins(0, 0, 0, 0);
    canvasLayout->setSpacing(0);

    // Corner widget (intersection of rulers)
    QWidget* cornerWidget = new QWidget(this);
    cornerWidget->setFixedSize(RulerWidget::RulerSize, RulerWidget::RulerSize);
    cornerWidget->setStyleSheet("background-color: #f0f0f0;");

    canvasLayout->addWidget(cornerWidget, 0, 0);
    canvasLayout->addWidget(m_horizontalRuler, 0, 1);
    canvasLayout->addWidget(m_verticalRuler, 1, 0);
    canvasLayout->addWidget(m_canvasView, 1, 1);

    // Create main horizontal layout
    QWidget* centralWidget = new QWidget(this);
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Add tool palette on the left
    mainLayout->addWidget(m_toolPalette);

    // Create splitter for canvas and latex view
    QSplitter* splitter = new QSplitter(Qt::Horizontal);
    splitter->addWidget(canvasContainer);
    splitter->addWidget(m_latexView);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 1);
    mainLayout->addWidget(splitter, 1);

    setCentralWidget(centralWidget);

    // Connect rulers to canvas view for zoom/scroll synchronization
    connect(m_canvasView, &CanvasView::zoomChanged, this, [this](double zoom) {
        m_horizontalRuler->setZoom(zoom);
        m_verticalRuler->setZoom(zoom);
    });

    // Update ruler origin when canvas scrolls
    connect(m_canvasView->horizontalScrollBar(), &QScrollBar::valueChanged, this, [this]() {
        QPointF topLeft = m_canvasView->mapToScene(0, 0);
        m_horizontalRuler->setOrigin(topLeft.x());
    });

    connect(m_canvasView->verticalScrollBar(), &QScrollBar::valueChanged, this, [this]() {
        QPointF topLeft = m_canvasView->mapToScene(0, 0);
        m_verticalRuler->setOrigin(topLeft.y());
    });

    // Connect ruler guideline requests to canvas scene
    connect(m_horizontalRuler, &RulerWidget::guidelineRequested, this, [this](double pos) {
        m_canvasScene->addHorizontalGuideline(pos);
    });

    connect(m_verticalRuler, &RulerWidget::guidelineRequested, this, [this](double pos) {
        m_canvasScene->addVerticalGuideline(pos);
    });

    // Create all tools
    m_selectionTool = new SelectionTool(this);
    m_textFrameTool = new FrameTool(FrameTool::FrameType::Text, this);
    m_imageFrameTool = new FrameTool(FrameTool::FrameType::Image, this);
    m_rectangleTool = new ShapeTool(ShapeFrame::ShapeType::Rectangle, this);
    m_ovalTool = new ShapeTool(ShapeFrame::ShapeType::Ellipse, this);
    m_lineTool = new ShapeTool(ShapeFrame::ShapeType::Line, this);
    m_polygonTool = new ShapeTool(ShapeFrame::ShapeType::Polygon, this);
    m_circleTool = new ShapeTool(ShapeFrame::ShapeType::Ellipse, this);
    m_circleTool->setConstrainProportions(true);  // Circle = constrained ellipse

    // Layout tools (for Beamer-style columns and blocks)
    m_columnsTool = new LayoutTool(LayoutTool::LayoutType::Columns, this);
    m_blockTool = new LayoutTool(LayoutTool::LayoutType::Block, this);

    // Add tools to palette with icons
    m_toolPalette->addTool("selection", tr("Selection Tool (V)"), createToolIcon("selection"), m_selectionTool);
    m_toolPalette->addTool("text", tr("Text Frame Tool (T)"), createToolIcon("text"), m_textFrameTool);
    m_toolPalette->addTool("image", tr("Image Frame Tool (I)"), createToolIcon("image"), m_imageFrameTool);
    m_toolPalette->addTool("rectangle", tr("Rectangle Tool (R)"), createToolIcon("rectangle"), m_rectangleTool);
    m_toolPalette->addTool("oval", tr("Oval Tool (O)"), createToolIcon("oval"), m_ovalTool);
    m_toolPalette->addTool("circle", tr("Circle Tool (C)"), createToolIcon("circle"), m_circleTool);
    m_toolPalette->addTool("line", tr("Line Tool (L)"), createToolIcon("line"), m_lineTool);
    m_toolPalette->addTool("polygon", tr("Polygon Tool (P)"), createToolIcon("polygon"), m_polygonTool);
    m_toolPalette->addSeparator();
    m_toolPalette->addTool("columns", tr("Columns Tool"), createToolIcon("columns"), m_columnsTool);
    m_toolPalette->addTool("block", tr("Block Tool"), createToolIcon("block"), m_blockTool);

    connect(m_toolPalette, &ToolPalette::toolSelected, this, &MainWindow::setCurrentTool);

    // Create LaTeX generator
    m_latexGenerator = new LaTeXGenerator(this);
}

void MainWindow::setupMenus() {
    // File menu
    QMenu* fileMenu = menuBar()->addMenu(tr("&File"));

    fileMenu->addAction(tr("&New"), this, &MainWindow::onNew, QKeySequence::New);
    fileMenu->addAction(tr("&Open..."), this, &MainWindow::onOpen, QKeySequence::Open);
    fileMenu->addSeparator();
    fileMenu->addAction(tr("&Save"), this, &MainWindow::onSave, QKeySequence::Save);
    fileMenu->addAction(tr("Save &As..."), this, &MainWindow::onSaveAs, QKeySequence::SaveAs);
    fileMenu->addSeparator();
    fileMenu->addAction(tr("&Import TeX File..."), this, &MainWindow::onImportTeX);
    fileMenu->addAction(tr("Export &TeX..."), this, &MainWindow::onExportTeX);
    fileMenu->addAction(tr("Export &PDF..."), this, &MainWindow::onExportPDF);
    fileMenu->addSeparator();
    fileMenu->addAction(tr("E&xit"), this, &QWidget::close, QKeySequence::Quit);

    // Edit menu
    QMenu* editMenu = menuBar()->addMenu(tr("&Edit"));

    m_undoAction = editMenu->addAction(tr("&Undo"), this, &MainWindow::onUndo, QKeySequence::Undo);
    m_redoAction = editMenu->addAction(tr("&Redo"), this, &MainWindow::onRedo, QKeySequence::Redo);
    editMenu->addSeparator();
    m_cutAction = editMenu->addAction(tr("Cu&t"), this, &MainWindow::onCut, QKeySequence::Cut);
    m_copyAction = editMenu->addAction(tr("&Copy"), this, &MainWindow::onCopy, QKeySequence::Copy);
    m_pasteAction = editMenu->addAction(tr("&Paste"), this, &MainWindow::onPaste, QKeySequence::Paste);
    m_deleteAction = editMenu->addAction(tr("&Delete"), this, &MainWindow::onDelete, QKeySequence::Delete);
    editMenu->addSeparator();
    editMenu->addAction(tr("Select &All"), this, &MainWindow::onSelectAll, QKeySequence::SelectAll);

    // View menu
    QMenu* viewMenu = menuBar()->addMenu(tr("&View"));

    viewMenu->addAction(tr("Zoom &In"), this, &MainWindow::onZoomIn, QKeySequence::ZoomIn);
    viewMenu->addAction(tr("Zoom &Out"), this, &MainWindow::onZoomOut, QKeySequence::ZoomOut);
    viewMenu->addAction(tr("&Fit to Window"), this, &MainWindow::onZoomFit);
    viewMenu->addAction(tr("&Actual Size"), this, &MainWindow::onZoom100, QKeySequence(Qt::CTRL | Qt::Key_1));
    viewMenu->addSeparator();

    m_showGuidesAction = viewMenu->addAction(tr("Show &Guides"));
    m_showGuidesAction->setCheckable(true);
    m_showGuidesAction->setChecked(true);
    connect(m_showGuidesAction, &QAction::toggled, this, &MainWindow::onToggleGuides);

    m_showMarginsAction = viewMenu->addAction(tr("Show &Margins"));
    m_showMarginsAction->setCheckable(true);
    m_showMarginsAction->setChecked(true);
    connect(m_showMarginsAction, &QAction::toggled, this, &MainWindow::onToggleMargins);

    // Grid options
    QAction* showGridAction = viewMenu->addAction(tr("Show &Grid"));
    showGridAction->setCheckable(true);
    showGridAction->setChecked(false);
    connect(showGridAction, &QAction::toggled, this, [this](bool show) {
        m_canvasScene->setShowGrid(show);
    });

    QAction* snapToGridAction = viewMenu->addAction(tr("Snap to G&rid"));
    snapToGridAction->setCheckable(true);
    snapToGridAction->setChecked(false);
    connect(snapToGridAction, &QAction::toggled, this, [this](bool snap) {
        m_canvasScene->setSnapToGrid(snap);
    });

    QAction* snapToGuidesAction = viewMenu->addAction(tr("Snap to Gu&ides"));
    snapToGuidesAction->setCheckable(true);
    snapToGuidesAction->setChecked(true);
    connect(snapToGuidesAction, &QAction::toggled, this, [this](bool snap) {
        m_canvasScene->setSnapToGuides(snap);
    });

    // View mode submenu
    QMenu* viewModeMenu = viewMenu->addMenu(tr("View &Mode"));
    QActionGroup* viewModeGroup = new QActionGroup(this);

    QAction* singlePageAction = viewModeMenu->addAction(tr("&Single Page"));
    singlePageAction->setCheckable(true);
    viewModeGroup->addAction(singlePageAction);
    connect(singlePageAction, &QAction::triggered, this, [this]() {
        m_canvasView->setViewMode(CanvasView::ViewMode::Single);
    });

    QAction* facingPagesAction = viewModeMenu->addAction(tr("&Facing Pages"));
    facingPagesAction->setCheckable(true);
    viewModeGroup->addAction(facingPagesAction);
    connect(facingPagesAction, &QAction::triggered, this, [this]() {
        m_canvasView->setViewMode(CanvasView::ViewMode::Facing);
    });

    QAction* continuousAction = viewModeMenu->addAction(tr("&Continuous"));
    continuousAction->setCheckable(true);
    continuousAction->setChecked(true);
    viewModeGroup->addAction(continuousAction);
    connect(continuousAction, &QAction::triggered, this, [this]() {
        m_canvasView->setViewMode(CanvasView::ViewMode::Continuous);
    });

    // Rulers visibility
    QAction* showRulersAction = viewMenu->addAction(tr("Show R&ulers"));
    showRulersAction->setCheckable(true);
    showRulersAction->setChecked(true);
    connect(showRulersAction, &QAction::toggled, this, [this](bool show) {
        m_horizontalRuler->setVisible(show);
        m_verticalRuler->setVisible(show);
        m_canvasScene->setShowRulers(show);
    });

    viewMenu->addSeparator();
    viewMenu->addAction(tr("&Refresh from Code"), this, &MainWindow::onRefreshFromCode, QKeySequence(Qt::Key_F5));

    // Insert menu
    QMenu* insertMenu = menuBar()->addMenu(tr("&Insert"));

    insertMenu->addAction(tr("&Text Frame"), this, &MainWindow::onInsertTextFrame);
    insertMenu->addAction(tr("&Image Frame"), this, &MainWindow::onInsertImageFrame);
    insertMenu->addSeparator();
    insertMenu->addAction(tr("Add &Page"), this, &MainWindow::onAddPage);

    // Page menu
    QMenu* pageMenu = menuBar()->addMenu(tr("&Page"));
    pageMenu->addAction(tr("Add &Page"), this, &MainWindow::onAddPage);

    // LaTeX menu
    QMenu* latexMenu = menuBar()->addMenu(tr("&LaTeX"));
    latexMenu->addAction(tr("&Compile"), this, &MainWindow::onCompileLaTeX, QKeySequence(Qt::CTRL | Qt::Key_R));
    latexMenu->addAction(tr("&Update Preview"), this, &MainWindow::onUpdateLaTeX, QKeySequence(Qt::CTRL | Qt::Key_U));

    // Help menu
    QMenu* helpMenu = menuBar()->addMenu(tr("&Help"));
    helpMenu->addAction(tr("&About FKLatex"), this, [this]() {
        // Create custom About dialog with logo
        QDialog aboutDialog(this);
        aboutDialog.setWindowTitle(tr("About FKLatex"));
        aboutDialog.setFixedSize(450, 350);

        QVBoxLayout* layout = new QVBoxLayout(&aboutDialog);
        layout->setSpacing(15);
        layout->setContentsMargins(20, 20, 20, 20);

        // Logo
        QLabel* logoLabel = new QLabel(&aboutDialog);
        QPixmap logo(":/images/logo.jpg");
        if (!logo.isNull()) {
            logoLabel->setPixmap(logo.scaledToWidth(300, Qt::SmoothTransformation));
        }
        logoLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(logoLabel);

        // Title and version
        QLabel* titleLabel = new QLabel(
            tr("<h2 style='margin:0;'>FKLatex</h2>"
               "<p style='color:#666;'>Frisky Koala LaTeX - WYSIWYG LaTeX Editor</p>"
               "<p><b>Version %1</b></p>"
               "<p>A visual page layout editor that generates LaTeX code.</p>"
               "<p style='color:#888; font-size:10px;'>Built with Qt %2</p>")
            .arg(FKLatexApplication::version())
            .arg(qVersion()),
            &aboutDialog);
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setWordWrap(true);
        layout->addWidget(titleLabel);

        // OK button
        QPushButton* okButton = new QPushButton(tr("OK"), &aboutDialog);
        okButton->setFixedWidth(80);
        connect(okButton, &QPushButton::clicked, &aboutDialog, &QDialog::accept);

        QHBoxLayout* buttonLayout = new QHBoxLayout();
        buttonLayout->addStretch();
        buttonLayout->addWidget(okButton);
        buttonLayout->addStretch();
        layout->addLayout(buttonLayout);

        aboutDialog.exec();
    });
}

void MainWindow::setupToolbars() {
    // Main toolbar
    QToolBar* mainToolbar = addToolBar(tr("Main"));
    mainToolbar->setObjectName("MainToolbar");

    mainToolbar->addAction(tr("New"), this, &MainWindow::onNew);
    mainToolbar->addAction(tr("Open"), this, &MainWindow::onOpen);
    mainToolbar->addAction(tr("Save"), this, &MainWindow::onSave);

    // Tools toolbar
    QToolBar* toolsToolbar = addToolBar(tr("Tools"));
    toolsToolbar->setObjectName("ToolsToolbar");

    m_toolActionGroup = new QActionGroup(this);

    m_selectionToolAction = toolsToolbar->addAction(tr("Selection"));
    m_selectionToolAction->setCheckable(true);
    m_selectionToolAction->setChecked(true);
    m_selectionToolAction->setData(QVariant::fromValue(static_cast<void*>(m_selectionTool)));
    m_toolActionGroup->addAction(m_selectionToolAction);

    m_textFrameToolAction = toolsToolbar->addAction(tr("Text Frame"));
    m_textFrameToolAction->setCheckable(true);
    m_textFrameToolAction->setData(QVariant::fromValue(static_cast<void*>(m_textFrameTool)));
    m_toolActionGroup->addAction(m_textFrameToolAction);

    m_imageFrameToolAction = toolsToolbar->addAction(tr("Image Frame"));
    m_imageFrameToolAction->setCheckable(true);
    m_imageFrameToolAction->setData(QVariant::fromValue(static_cast<void*>(m_imageFrameTool)));
    m_toolActionGroup->addAction(m_imageFrameToolAction);

    connect(m_toolActionGroup, &QActionGroup::triggered, this, &MainWindow::onToolAction);

    // Zoom toolbar
    QToolBar* zoomToolbar = addToolBar(tr("Zoom"));
    zoomToolbar->setObjectName("ZoomToolbar");

    zoomToolbar->addAction(tr("-"), this, &MainWindow::onZoomOut);
    zoomToolbar->addAction(tr("+"), this, &MainWindow::onZoomIn);
    zoomToolbar->addAction(tr("Fit"), this, &MainWindow::onZoomFit);

    // Font toolbar
    m_fontToolBar = new FontToolBar(this);
    addToolBar(m_fontToolBar);
    connect(m_fontToolBar, &FontToolBar::formatChanged,
            this, &MainWindow::onFontFormatChanged);

    // Color/Stroke toolbar
    QToolBar* colorToolBar = addToolBar(tr("Colors"));
    colorToolBar->setObjectName("ColorsToolbar");
    m_colorStrokeBar = new ColorStrokeBar(this);
    colorToolBar->addWidget(m_colorStrokeBar);

    // Tool Options toolbar (dynamic based on selected tool)
    QToolBar* toolOptionsToolBar = addToolBar(tr("Tool Options"));
    toolOptionsToolBar->setObjectName("ToolOptionsToolbar");
    m_toolOptionsBar = new ToolOptionsBar(this);
    toolOptionsToolBar->addWidget(m_toolOptionsBar);

    // Connect tool changes to update options bar
    connect(m_toolPalette, &ToolPalette::toolSelected, m_toolOptionsBar, &ToolOptionsBar::setCurrentTool);

    // Connect tool options changes to apply to shape tools
    connect(m_toolOptionsBar, &ToolOptionsBar::polygonSidesChanged, this, [this](int sides) {
        if (m_polygonTool) m_polygonTool->setPolygonSides(sides);
    });
    connect(m_toolOptionsBar, &ToolOptionsBar::polygonIsStarChanged, this, [this](bool star) {
        if (m_polygonTool) m_polygonTool->setStarPolygon(star);
    });
    connect(m_toolOptionsBar, &ToolOptionsBar::starInnerRadiusChanged, this, [this](double ratio) {
        if (m_polygonTool) m_polygonTool->setStarInnerRadius(ratio);
    });
    connect(m_toolOptionsBar, &ToolOptionsBar::lineAngleConstrainedChanged, this, [this](bool constrain) {
        if (m_lineTool) m_lineTool->setConstrainAngle(constrain);
    });
    connect(m_toolOptionsBar, &ToolOptionsBar::cornerRadiusChanged, this, [this](double radius) {
        if (m_rectangleTool) m_rectangleTool->setCornerRadius(radius);
    });
    connect(m_toolOptionsBar, &ToolOptionsBar::constrainProportionsChanged, this, [this](bool constrain) {
        if (m_ovalTool) m_ovalTool->setConstrainProportions(constrain);
    });

    // Connect color/stroke changes to apply to selection
    connect(m_colorStrokeBar, &ColorStrokeBar::fillColorChanged, this, [this](const QColor& color) {
        QList<Frame*> selected = m_canvasScene->selectedFrames();
        DEBUG_ACTION("Fill Color Change", QString("Color: %1, Selected frames: %2")
                     .arg(color.name()).arg(selected.size()));

        if (selected.isEmpty()) {
            DEBUG_ERROR("No frames selected for fill color change");
            return;
        }

        for (Frame* frame : selected) {
            Fill fill = frame->fill();
            QString oldColor = fill.color.name();
            fill.color = color;
            // Only change type to Solid if it was None
            if (fill.type == Fill::Type::None && color.alpha() > 0) {
                fill.type = Fill::Type::Solid;
            }
            frame->setFill(fill);
            DEBUG_PROPERTY("Fill", oldColor, color.name());
        }
    });

    connect(m_colorStrokeBar, &ColorStrokeBar::fillTypeChanged, this, [this](int fillType) {
        QList<Frame*> selected = m_canvasScene->selectedFrames();
        if (selected.isEmpty()) return;

        for (Frame* frame : selected) {
            Fill fill = frame->fill();
            switch (fillType) {
                case 0: fill.type = Fill::Type::None; break;
                case 1: fill.type = Fill::Type::Solid; break;
                case 2: fill.type = Fill::Type::LinearGradient; break;
                case 3: fill.type = Fill::Type::RadialGradient; break;
            }
            frame->setFill(fill);
        }
        DEBUG_ACTION("Fill Type Change", QString("Type: %1").arg(fillType));
    });

    connect(m_colorStrokeBar, &ColorStrokeBar::gradientEndColorChanged, this, [this](const QColor& color) {
        QList<Frame*> selected = m_canvasScene->selectedFrames();
        if (selected.isEmpty()) return;

        for (Frame* frame : selected) {
            Fill fill = frame->fill();
            fill.gradientEndColor = color;
            frame->setFill(fill);
        }
        DEBUG_ACTION("Gradient End Color Change", color.name());
    });

    connect(m_colorStrokeBar, &ColorStrokeBar::gradientAngleChanged, this, [this](double angle) {
        QList<Frame*> selected = m_canvasScene->selectedFrames();
        if (selected.isEmpty()) return;

        for (Frame* frame : selected) {
            Fill fill = frame->fill();
            fill.gradientAngle = angle;
            frame->setFill(fill);
        }
        DEBUG_ACTION("Gradient Angle Change", QString::number(angle));
    });

    connect(m_colorStrokeBar, &ColorStrokeBar::strokeColorChanged, this, [this](const QColor& color) {
        QList<Frame*> selected = m_canvasScene->selectedFrames();
        DEBUG_ACTION("Stroke Color Change", QString("Color: %1, Selected frames: %2")
                     .arg(color.name()).arg(selected.size()));

        if (selected.isEmpty()) {
            DEBUG_ERROR("No frames selected for stroke color change");
            return;
        }

        for (Frame* frame : selected) {
            Stroke stroke = frame->stroke();
            QString oldColor = stroke.color.name();

            // If stroke width is 0, set it to 1 so the color is visible
            if (stroke.width <= 0) {
                DEBUG_LOG("System", "Stroke width was 0, setting to 1pt");
                stroke.width = 1;
            }

            stroke.color = color;
            frame->setStroke(stroke);
            DEBUG_PROPERTY("Stroke Color", oldColor, color.name());
        }
    });

    connect(m_colorStrokeBar, &ColorStrokeBar::strokeWidthChanged, this, [this](double width) {
        QList<Frame*> selected = m_canvasScene->selectedFrames();
        DEBUG_ACTION("Stroke Width Change", QString("Width: %1pt, Selected frames: %2")
                     .arg(width).arg(selected.size()));

        for (Frame* frame : selected) {
            Stroke stroke = frame->stroke();
            double oldWidth = stroke.width;
            stroke.width = width;
            frame->setStroke(stroke);
            DEBUG_PROPERTY("Stroke Width", QString::number(oldWidth), QString::number(width));
        }
    });

    connect(m_colorStrokeBar, &ColorStrokeBar::strokeStyleChanged, this, [this](Qt::PenStyle style) {
        QList<Frame*> selected = m_canvasScene->selectedFrames();
        DEBUG_ACTION("Stroke Style Change", QString("Style: %1, Selected frames: %2")
                     .arg(static_cast<int>(style)).arg(selected.size()));

        for (Frame* frame : selected) {
            Stroke stroke = frame->stroke();

            // If stroke width is 0, set it to 1 so the style is visible
            if (stroke.width <= 0) {
                DEBUG_LOG("System", "Stroke width was 0, setting to 1pt");
                stroke.width = 1;
            }

            stroke.style = style;
            frame->setStroke(stroke);
        }
    });

    connect(m_colorStrokeBar, &ColorStrokeBar::textColorChanged, this, [this](const QColor& color) {
        QList<Frame*> selected = m_canvasScene->selectedFrames();
        DEBUG_ACTION("Text Color Change", QString("Color: %1, Selected frames: %2")
                     .arg(color.name()).arg(selected.size()));

        for (Frame* frame : selected) {
            if (frame->type() == Frame::Type::Text) {
                TextFrame* tf = static_cast<TextFrame*>(frame);
                tf->setTextColor(color);
                DEBUG_PROPERTY("Text Color", "old", color.name());
            }
        }
    });
}

void MainWindow::setupDockWidgets() {
    // Pages panel
    m_pagesPanel = new PagesPanel(this);
    QDockWidget* pagesDock = new QDockWidget(tr("Pages"), this);
    pagesDock->setObjectName("PagesDock");
    pagesDock->setWidget(m_pagesPanel);
    addDockWidget(Qt::LeftDockWidgetArea, pagesDock);

    // Layers panel
    m_layersPanel = new LayersPanel(this);
    QDockWidget* layersDock = new QDockWidget(tr("Layers"), this);
    layersDock->setObjectName("LayersDock");
    layersDock->setWidget(m_layersPanel);
    addDockWidget(Qt::LeftDockWidgetArea, layersDock);

    // Properties panel
    m_propertiesPanel = new PropertiesPanel(this);
    QDockWidget* propertiesDock = new QDockWidget(tr("Properties"), this);
    propertiesDock->setObjectName("PropertiesDock");
    propertiesDock->setWidget(m_propertiesPanel);
    addDockWidget(Qt::RightDockWidgetArea, propertiesDock);

    // Elements panel (clipart/design elements)
    m_elementsPanel = new ElementsPanel(this);
    QDockWidget* elementsDock = new QDockWidget(tr("Design Elements"), this);
    elementsDock->setObjectName("ElementsDock");
    elementsDock->setWidget(m_elementsPanel);
    addDockWidget(Qt::RightDockWidgetArea, elementsDock);

    // Connect element insertion
    connect(m_elementsPanel, &ElementsPanel::insertElementRequested, this,
        [this](const DesignElement& element) {
            if (!m_document || m_document->pageCount() == 0) return;

            // Get current page
            Page* page = m_document->page(m_canvasView->currentPage());
            if (!page && m_document->pageCount() > 0) {
                page = m_document->page(0);
            }
            if (!page) return;

            // Create a shape frame with the element's TikZ code
            ShapeFrame* frame = new ShapeFrame(ShapeFrame::ShapeType::Rectangle);
            frame->setGeometry(QRectF(100, 100, element.defaultSize.width(), element.defaultSize.height()));
            frame->setLayer(m_document->activeLayer());

            // Store the LaTeX/TikZ code and name in custom property
            frame->setCustomLatex(element.latexCode);
            frame->setElementName(element.name);

            // Set a light fill to show the frame bounds
            Fill fill;
            fill.type = Fill::Type::Solid;
            fill.color = QColor(240, 240, 255);
            frame->setFill(fill);

            Stroke stroke;
            stroke.width = 0.5;
            stroke.color = QColor(100, 100, 150);
            stroke.style = Qt::DotLine;
            frame->setStroke(stroke);

            page->addFrame(frame);
            m_canvasScene->selectFrame(frame);

            statusBar()->showMessage(tr("Inserted: %1").arg(element.name), 3000);
            DEBUG_ACTION("Insert Element", element.name);
        });

    // Debug panel
    m_debugPanel = new DebugPanel(this);
    QDockWidget* debugDock = new QDockWidget(tr("Debug Log"), this);
    debugDock->setObjectName("DebugDock");
    debugDock->setWidget(m_debugPanel);
    addDockWidget(Qt::BottomDockWidgetArea, debugDock);

    // PDF Preview panel
    m_pdfPreview = new PDFPreview(this);
    QDockWidget* pdfDock = new QDockWidget(tr("PDF Preview"), this);
    pdfDock->setObjectName("PDFPreviewDock");
    pdfDock->setWidget(m_pdfPreview);
    addDockWidget(Qt::RightDockWidgetArea, pdfDock);
    pdfDock->hide();  // Hidden by default, shown when compiling

    // Create TeX compiler
    m_texCompiler = new TeXCompiler(this);
    connect(m_texCompiler, &TeXCompiler::finished, this, [this](bool success) {
        if (success) {
            m_pdfPreview->loadPDF(m_texCompiler->pdfData());
            // Show the PDF preview dock
            if (QDockWidget* dock = qobject_cast<QDockWidget*>(m_pdfPreview->parentWidget())) {
                dock->show();
            }
            statusBar()->showMessage(tr("Compilation successful"), 3000);
            DEBUG_LOG("Compile", "TeX compilation successful");
        } else {
            QString error = m_texCompiler->logOutput();
            DEBUG_ERROR(QString("TeX compilation failed: %1").arg(error.left(200)));
            statusBar()->showMessage(tr("Compilation failed - see debug log"), 5000);
        }
    });
    connect(m_texCompiler, &TeXCompiler::errorOccurred, this, [this](const QString& error) {
        DEBUG_ERROR(QString("TeX error: %1").arg(error));
    });
}

void MainWindow::setupStatusBar() {
    // Create measurements bar
    m_measurementsBar = new MeasurementsBar(this);
    statusBar()->addPermanentWidget(m_measurementsBar, 1);

    // Connect zoom changes
    connect(m_measurementsBar, &MeasurementsBar::zoomChanged, m_canvasView, &CanvasView::setZoomLevel);

    statusBar()->showMessage(tr("Ready"));
}

QIcon MainWindow::createToolIcon(const QString& type) {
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
    else if (type == "circle") {
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(4, 4, 16, 16);  // Perfect circle
    }
    else if (type == "line") {
        p.drawLine(4, 20, 20, 4);
    }
    else if (type == "polygon") {
        // Star shape
        QPolygonF star;
        double cx = 12, cy = 12, r1 = 10, r2 = 4;
        for (int i = 0; i < 10; ++i) {
            double angle = i * 3.14159265 / 5 - 3.14159265 / 2;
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
    else if (type == "columns") {
        // Two columns
        p.setBrush(Qt::NoBrush);
        p.drawRect(3, 4, 8, 16);
        p.drawRect(13, 4, 8, 16);
    }
    else if (type == "block") {
        // Block with title bar
        p.setBrush(QBrush(QColor(60, 120, 180)));  // Blue title
        p.drawRect(3, 4, 18, 5);
        p.setBrush(Qt::NoBrush);
        p.drawRect(3, 9, 18, 11);
    }
    else if (type == "alertblock") {
        // Alert block with red title bar
        p.setBrush(QBrush(QColor(180, 60, 60)));  // Red title
        p.drawRect(3, 4, 18, 5);
        p.setBrush(Qt::NoBrush);
        p.drawRect(3, 9, 18, 11);
    }
    else if (type == "exampleblock") {
        // Example block with green title bar
        p.setBrush(QBrush(QColor(60, 140, 60)));  // Green title
        p.drawRect(3, 4, 18, 5);
        p.setBrush(Qt::NoBrush);
        p.drawRect(3, 9, 18, 11);
    }

    return QIcon(pix);
}

void MainWindow::setupConnections() {
    connect(m_canvasScene, &CanvasScene::selectionChanged,
            this, &MainWindow::onSelectionChanged);
    connect(m_canvasScene, &CanvasScene::toolChanged,
            this, &MainWindow::onToolChanged);
    connect(m_canvasView, &CanvasView::zoomChanged,
            this, &MainWindow::onZoomChanged);

    // Connect LaTeX code edits to auto-compile after a delay
    // Use a timer to avoid compiling on every keystroke
    QTimer* autoCompileTimer = new QTimer(this);
    autoCompileTimer->setSingleShot(true);
    autoCompileTimer->setInterval(2000);  // 2 second delay

    connect(m_latexView, &LaTeXCodeView::codeEdited, autoCompileTimer, [autoCompileTimer]() {
        DEBUG_LOG("Code", "LaTeX code edited, scheduling recompile...");
        autoCompileTimer->start();
    });

    connect(autoCompileTimer, &QTimer::timeout, this, &MainWindow::onCompileLaTeX);
}

void MainWindow::loadSettings() {
    Settings* settings = fkApp->settings();

    QByteArray geometry = settings->mainWindowGeometry();
    if (!geometry.isEmpty()) {
        restoreGeometry(geometry);
    }

    QByteArray state = settings->mainWindowState();
    if (!state.isEmpty()) {
        restoreState(state);
    }

    m_showGuidesAction->setChecked(settings->showGuides());
    m_showMarginsAction->setChecked(settings->showMargins());
}

void MainWindow::saveSettings() {
    Settings* settings = fkApp->settings();

    settings->setMainWindowGeometry(saveGeometry());
    settings->setMainWindowState(saveState());
    settings->setShowGuides(m_showGuidesAction->isChecked());
    settings->setShowMargins(m_showMarginsAction->isChecked());
}

void MainWindow::newDocument() {
    if (!maybeSave()) return;

    m_document = std::make_unique<Document>();
    m_currentFilePath.clear();

    m_canvasScene->setDocument(m_document.get());
    m_pagesPanel->setDocument(m_document.get());
    m_layersPanel->setDocument(m_document.get());

    connect(m_document.get(), &Document::documentModified,
            this, &MainWindow::onDocumentModified);

    updateWindowTitle();
    updateActions();

    // Update LaTeX view
    QTimer::singleShot(100, this, &MainWindow::onUpdateLaTeX);
}

void MainWindow::openDocument(const QString& path) {
    QString filePath = path;
    if (filePath.isEmpty()) {
        filePath = QFileDialog::getOpenFileName(this,
            tr("Open Document"),
            QString(),
            tr("FKLatex Documents (*.fkl);;All Files (*)"));
    }

    if (filePath.isEmpty()) return;

    // Ensure .fkl extension
    if (!filePath.toLower().endsWith(".fkl")) {
        filePath += ".fkl";
    }

    // Load the document
    ProjectReader reader;
    QString errorMessage;
    Document* doc = reader.read(filePath, &errorMessage);

    if (!doc) {
        QMessageBox::warning(this, tr("Open Document"),
            tr("Failed to open document:\n%1").arg(errorMessage));
        return;
    }

    // Close current document
    if (!maybeSave()) {
        delete doc;
        return;
    }

    // Set new document
    m_document.reset(doc);
    m_canvasScene->setDocument(doc);
    m_currentFilePath = filePath;

    // Update panels
    m_pagesPanel->setDocument(doc);
    m_layersPanel->setDocument(doc);

    // Update LaTeX
    onUpdateLaTeX();

    updateWindowTitle();
    statusBar()->showMessage(tr("Opened %1").arg(filePath), 3000);
}

void MainWindow::saveDocument() {
    if (m_currentFilePath.isEmpty()) {
        saveDocumentAs();
    } else {
        // Save to current path
        ProjectWriter writer;
        if (writer.write(m_document.get(), m_currentFilePath)) {
            statusBar()->showMessage(tr("Saved %1").arg(m_currentFilePath), 3000);
        } else {
            QMessageBox::warning(this, tr("Save Document"),
                tr("Failed to save document."));
        }
    }
}

void MainWindow::saveDocumentAs() {
    QString filePath = QFileDialog::getSaveFileName(this,
        tr("Save Document"),
        QString(),
        tr("FKLatex Documents (*.fkl);;All Files (*)"));

    if (filePath.isEmpty()) return;

    // Ensure .fkl extension
    if (!filePath.toLower().endsWith(".fkl")) {
        filePath += ".fkl";
    }

    m_currentFilePath = filePath;

    // Save the document
    ProjectWriter writer;
    if (writer.write(m_document.get(), m_currentFilePath)) {
        statusBar()->showMessage(tr("Saved %1").arg(m_currentFilePath), 3000);
    } else {
        QMessageBox::warning(this, tr("Save Document"),
            tr("Failed to save document."));
    }

    updateWindowTitle();
}

void MainWindow::closeDocument() {
    if (!maybeSave()) return;

    m_document.reset();
    m_canvasScene->setDocument(nullptr);
    m_currentFilePath.clear();

    updateWindowTitle();
}

bool MainWindow::maybeSave() {
    if (!m_document || !m_document->isModified()) {
        return true;
    }

    QMessageBox::StandardButton result = QMessageBox::warning(this,
        tr("Unsaved Changes"),
        tr("The document has been modified. Do you want to save your changes?"),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

    if (result == QMessageBox::Save) {
        saveDocument();
        return true;
    } else if (result == QMessageBox::Discard) {
        return true;
    }

    return false;
}

void MainWindow::closeEvent(QCloseEvent* event) {
    if (maybeSave()) {
        saveSettings();
        event->accept();
    } else {
        event->ignore();
    }
}

void MainWindow::onNew() {
    if (!maybeSave()) return;

    NewDocumentDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString templateId = dialog.selectedTemplateId();
        if (!templateId.isEmpty()) {
            TemplateManager* mgr = TemplateManager::instance();
            if (mgr) {
                Document* doc = mgr->createDocumentFromTemplate(templateId);
                if (doc) {
                    m_document.reset(doc);
                    m_currentFilePath.clear();

                    m_canvasScene->setDocument(m_document.get());
                    m_pagesPanel->setDocument(m_document.get());
                    m_layersPanel->setDocument(m_document.get());

                    connect(m_document.get(), &Document::documentModified,
                            this, &MainWindow::onDocumentModified);

                    updateWindowTitle();
                    updateActions();
                    QTimer::singleShot(100, this, &MainWindow::onUpdateLaTeX);
                    return;
                }
            }
        }
    }
    // Fallback to default new document
    newDocument();
}

void MainWindow::onOpen() {
    openDocument();
}

void MainWindow::onSave() {
    saveDocument();
}

void MainWindow::onSaveAs() {
    saveDocumentAs();
}

void MainWindow::onImportTeX() {
    QString filePath = QFileDialog::getOpenFileName(this,
        tr("Import TeX File"),
        QString(),
        tr("TeX Files (*.tex);;All Files (*)"));

    if (filePath.isEmpty()) return;

    if (!maybeSave()) return;

    // Create importer
    TeXImporter importer;

    // Connect progress signals
    connect(&importer, &TeXImporter::importProgress, this, [this](int percent, const QString& msg) {
        statusBar()->showMessage(QString("%1 (%2%)").arg(msg).arg(percent));
    });

    connect(&importer, &TeXImporter::importWarning, this, [this](const QString& warning) {
        DEBUG_LOG("Import", QString("Warning: %1").arg(warning));
    });

    // Import the file
    Document* doc = importer.import(filePath);

    if (!doc) {
        QMessageBox::warning(this, tr("Import Failed"),
            tr("Could not import TeX file:\n%1").arg(importer.lastError()));
        return;
    }

    // Set the new document
    m_document.reset(doc);
    m_currentFilePath.clear();

    m_canvasScene->setDocument(m_document.get());
    m_pagesPanel->setDocument(m_document.get());
    m_layersPanel->setDocument(m_document.get());

    connect(m_document.get(), &Document::documentModified,
            this, &MainWindow::onDocumentModified);

    // Read the TeX source and display it
    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString source = in.readAll();
        file.close();
        m_latexView->setCode(source);
    }

    updateWindowTitle();
    updateActions();

    statusBar()->showMessage(tr("Imported: %1").arg(QFileInfo(filePath).fileName()), 5000);
    DEBUG_ACTION("Import TeX", filePath);

    // Offer to compile and preview
    QMessageBox::StandardButton result = QMessageBox::question(this,
        tr("Compile TeX?"),
        tr("Would you like to compile the TeX file to see a rendered preview?\n\n"
           "Note: This requires a TeX distribution to be installed."),
        QMessageBox::Yes | QMessageBox::No);

    if (result == QMessageBox::Yes) {
        onCompileLaTeX();
    }
}

void MainWindow::onExportTeX() {
    if (!m_document) return;

    QString filePath = QFileDialog::getSaveFileName(this,
        tr("Export TeX"),
        QString(),
        tr("TeX Files (*.tex);;All Files (*)"));

    if (filePath.isEmpty()) return;

    QString latex = m_latexGenerator->generate(m_document.get());

    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << latex;
        file.close();
        statusBar()->showMessage(tr("Exported to %1").arg(filePath), 3000);
    }
}

void MainWindow::onExportPDF() {
    if (!m_texCompiler) {
        QMessageBox::warning(this, tr("Export PDF"),
            tr("TeX compiler not available."));
        return;
    }

    // Get the current LaTeX code
    QString latexSource = m_latexView->toPlainText();
    if (latexSource.trimmed().isEmpty()) {
        // Generate LaTeX if not already done
        if (m_document && m_latexGenerator) {
            latexSource = m_latexGenerator->generate(m_document.get());
            m_latexView->setCode(latexSource);
        }
        if (latexSource.trimmed().isEmpty()) {
            QMessageBox::warning(this, tr("No Content"),
                tr("There is no LaTeX content to export."));
            return;
        }
    }

    // Check if compiler is already running
    if (m_texCompiler->isRunning()) {
        QMessageBox::information(this, tr("Compiling"),
            tr("A compilation is already in progress."));
        return;
    }

    // Ask user for save location
    QString defaultName = m_currentFilePath.isEmpty() ?
        tr("document.pdf") :
        QFileInfo(m_currentFilePath).completeBaseName() + ".pdf";

    QString filePath = QFileDialog::getSaveFileName(
        this,
        tr("Export PDF"),
        defaultName,
        tr("PDF Files (*.pdf)"));

    if (filePath.isEmpty()) {
        return;  // User cancelled
    }

    // Ensure .pdf extension
    if (!filePath.toLower().endsWith(".pdf")) {
        filePath += ".pdf";
    }

    // Create progress dialog
    QProgressDialog* progressDialog = new QProgressDialog(
        tr("Compiling LaTeX to PDF..."),
        tr("Cancel"),
        0, 0,  // indeterminate progress
        this);
    progressDialog->setWindowTitle(tr("Exporting PDF"));
    progressDialog->setWindowModality(Qt::WindowModal);
    progressDialog->setMinimumDuration(0);  // Show immediately
    progressDialog->setValue(0);

    // Store the file path for the completion handler
    QString exportPath = filePath;

    // Connect to cancel button
    connect(progressDialog, &QProgressDialog::canceled, this, [this]() {
        m_texCompiler->cancel();
    });

    // Create one-shot connection for this export operation
    QMetaObject::Connection* finishConn = new QMetaObject::Connection();
    QMetaObject::Connection* outputConn = new QMetaObject::Connection();

    *outputConn = connect(m_texCompiler, &TeXCompiler::outputReady, this,
        [this, exportPath, progressDialog, finishConn, outputConn](const QByteArray& pdfData) {
            // Save the PDF to file
            QFile file(exportPath);
            if (file.open(QIODevice::WriteOnly)) {
                file.write(pdfData);
                file.close();
                statusBar()->showMessage(tr("PDF exported to %1").arg(exportPath), 5000);
                DEBUG_LOG("Export", QString("PDF exported to %1").arg(exportPath));
            } else {
                QMessageBox::critical(this, tr("Export Failed"),
                    tr("Could not write PDF file:\n%1").arg(file.errorString()));
            }

            // Clean up
            progressDialog->close();
            progressDialog->deleteLater();
            disconnect(*finishConn);
            disconnect(*outputConn);
            delete finishConn;
            delete outputConn;
        });

    *finishConn = connect(m_texCompiler, &TeXCompiler::finished, this,
        [this, progressDialog, finishConn, outputConn](bool success) {
            if (!success) {
                progressDialog->close();
                progressDialog->deleteLater();

                QString errorLog = m_texCompiler->logOutput();
                QMessageBox::critical(this, tr("Export Failed"),
                    tr("LaTeX compilation failed.\n\nError log:\n%1")
                    .arg(errorLog.left(500)));

                disconnect(*finishConn);
                disconnect(*outputConn);
                delete finishConn;
                delete outputConn;
            }
            // If success, outputReady handler will clean up
        });

    // Start compilation
    DEBUG_ACTION("Export PDF", QString("Exporting to %1").arg(filePath));
    m_texCompiler->compile(latexSource);
}

void MainWindow::onUndo() {
    if (m_document) {
        m_document->undoStack()->undo();
    }
}

void MainWindow::onRedo() {
    if (m_document) {
        m_document->undoStack()->redo();
    }
}

void MainWindow::onCut() {
    onCopy();
    onDelete();
}

void MainWindow::onCopy() {
    if (!m_document || !m_canvasScene) return;

    QList<Frame*> selected = m_canvasScene->selectedFrames();
    if (selected.isEmpty()) return;

    // Serialize frames to JSON
    QJsonArray framesArray;
    for (Frame* frame : selected) {
        QJsonObject frameObj;
        frameObj["type"] = static_cast<int>(frame->type());
        frameObj["x"] = frame->geometry().x();
        frameObj["y"] = frame->geometry().y();
        frameObj["width"] = frame->geometry().width();
        frameObj["height"] = frame->geometry().height();
        frameObj["rotation"] = frame->rotation();

        // Type-specific data
        if (frame->type() == Frame::Type::Text) {
            TextFrame* tf = static_cast<TextFrame*>(frame);
            if (tf->textModel()) {
                frameObj["text"] = tf->textModel()->plainText();
            }
        } else if (frame->type() == Frame::Type::Shape) {
            ShapeFrame* sf = static_cast<ShapeFrame*>(frame);
            frameObj["shapeType"] = static_cast<int>(sf->shapeType());
            frameObj["cornerRadius"] = sf->cornerRadius();
        }

        framesArray.append(frameObj);
    }

    QJsonDocument doc(framesArray);
    QMimeData* mimeData = new QMimeData();
    mimeData->setData("application/x-fklatex-frames", doc.toJson());
    QApplication::clipboard()->setMimeData(mimeData);

    statusBar()->showMessage(tr("Copied %1 frame(s)").arg(selected.size()), 2000);
}

void MainWindow::onPaste() {
    if (!m_document || !m_canvasScene) return;

    const QMimeData* mimeData = QApplication::clipboard()->mimeData();
    if (!mimeData->hasFormat("application/x-fklatex-frames")) {
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(mimeData->data("application/x-fklatex-frames"));
    if (!doc.isArray()) return;

    // Get current page
    Page* page = m_document->page(m_canvasView->currentPage());
    if (!page) {
        if (m_document->pageCount() > 0) {
            page = m_document->page(0);
        } else {
            return;
        }
    }

    // Offset for pasted frames so they don't overlap exactly
    double offset = 10.0;

    QJsonArray framesArray = doc.array();
    QList<Frame*> newFrames;

    for (const QJsonValue& val : framesArray) {
        QJsonObject obj = val.toObject();
        Frame::Type type = static_cast<Frame::Type>(obj["type"].toInt());

        Frame* frame = nullptr;
        switch (type) {
            case Frame::Type::Text: {
                TextFrame* tf = new TextFrame();
                if (obj.contains("text") && tf->textModel()) {
                    tf->textModel()->setPlainText(obj["text"].toString());
                }
                frame = tf;
                break;
            }
            case Frame::Type::Image: {
                ImageFrame* imgf = new ImageFrame();
                if (obj.contains("imagePath") && !obj["imagePath"].toString().isEmpty()) {
                    imgf->loadImage(obj["imagePath"].toString());
                }
                frame = imgf;
                break;
            }
            case Frame::Type::Shape: {
                ShapeFrame::ShapeType shapeType = static_cast<ShapeFrame::ShapeType>(
                    obj["shapeType"].toInt());
                ShapeFrame* sf = new ShapeFrame(shapeType);
                sf->setCornerRadius(obj["cornerRadius"].toDouble());
                frame = sf;
                break;
            }
            default:
                continue;
        }

        if (frame) {
            QRectF geom(
                obj["x"].toDouble() + offset,
                obj["y"].toDouble() + offset,
                obj["width"].toDouble(),
                obj["height"].toDouble()
            );
            frame->setGeometry(geom);
            frame->setRotation(obj["rotation"].toDouble());
            frame->setLayer(m_document->activeLayer());
            page->addFrame(frame);
            newFrames.append(frame);
        }
    }

    // Select the pasted frames
    if (!newFrames.isEmpty()) {
        m_canvasScene->selectFrames(newFrames);
        statusBar()->showMessage(tr("Pasted %1 frame(s)").arg(newFrames.size()), 2000);
    }
}

void MainWindow::onDelete() {
    if (!m_canvasScene) return;

    QList<Frame*> selected = m_canvasScene->selectedFrames();
    if (selected.isEmpty()) return;

    int count = 0;
    for (Frame* frame : selected) {
        if (!frame->isLocked()) {
            Page* page = frame->page();
            if (page) {
                page->removeFrame(frame);
                count++;
            }
        }
    }

    if (count > 0) {
        statusBar()->showMessage(tr("Deleted %1 frame(s)").arg(count), 2000);
    }
}

void MainWindow::onSelectAll() {
    if (!m_document || !m_canvasScene) return;

    Page* page = m_document->page(m_canvasView->currentPage());
    if (!page) return;

    m_canvasScene->selectFrames(page->frames());
}

void MainWindow::onZoomIn() {
    m_canvasView->zoomIn();
}

void MainWindow::onZoomOut() {
    m_canvasView->zoomOut();
}

void MainWindow::onZoomFit() {
    m_canvasView->zoomToFit();
}

void MainWindow::onZoom100() {
    m_canvasView->zoomTo100();
}

void MainWindow::onToggleGuides() {
    m_canvasScene->setShowGuides(m_showGuidesAction->isChecked());
}

void MainWindow::onToggleMargins() {
    m_canvasScene->setShowMargins(m_showMarginsAction->isChecked());
}

void MainWindow::onInsertTextFrame() {
    setCurrentTool(m_textFrameTool);
    m_textFrameToolAction->setChecked(true);
}

void MainWindow::onInsertImageFrame() {
    setCurrentTool(m_imageFrameTool);
    m_imageFrameToolAction->setChecked(true);
}

void MainWindow::onAddPage() {
    if (m_document) {
        m_document->addPage();
    }
}

void MainWindow::onToolAction(QAction* action) {
    Tool* tool = static_cast<Tool*>(action->data().value<void*>());
    setCurrentTool(tool);
}

void MainWindow::onToolChanged(Tool* tool) {
    m_currentTool = tool;
    if (tool) {
        statusBar()->showMessage(tool->name());
    }
}

void MainWindow::onSelectionChanged() {
    QList<Frame*> selected = m_canvasScene->selectedFrames();
    m_propertiesPanel->setSelection(selected);
    m_measurementsBar->setSelection(selected);
    m_colorStrokeBar->setSelection(selected);
    updateActions();

    // Highlight corresponding code in LaTeX view
    if (selected.size() == 1) {
        m_latexView->highlightFrameCode(selected.first()->id());
    } else {
        m_latexView->clearHighlight();
    }
}

void MainWindow::onDocumentModified() {
    updateWindowTitle();
    onUpdateLaTeX();
}

void MainWindow::onZoomChanged(double level) {
    statusBar()->showMessage(tr("Zoom: %1%").arg(level * 100, 0, 'f', 0), 2000);
}

void MainWindow::onUpdateLaTeX() {
    if (m_document && m_latexGenerator) {
        QString latex = m_latexGenerator->generate(m_document.get());
        m_latexView->setCode(latex);
    }
}

void MainWindow::onCompileLaTeX() {
    if (!m_texCompiler) return;

    // Get the current LaTeX code
    QString latexSource = m_latexView->toPlainText();
    if (latexSource.trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("No Content"),
            tr("There is no LaTeX code to compile."));
        return;
    }

    // Check if compiler is already running
    if (m_texCompiler->isRunning()) {
        QMessageBox::information(this, tr("Compiling"),
            tr("A compilation is already in progress."));
        return;
    }

    statusBar()->showMessage(tr("Compiling LaTeX..."));
    DEBUG_ACTION("Compile LaTeX", "Starting compilation");

    // Compile the source
    m_texCompiler->compile(latexSource);
}

void MainWindow::setCurrentTool(Tool* tool) {
    m_canvasScene->setCurrentTool(tool);
}

void MainWindow::onFontFormatChanged() {
    // Apply font formatting to selected text frames
    QList<Frame*> selected = m_canvasScene->selectedFrames();

    // Get current formatting from toolbar
    QString fontFamily = m_fontToolBar->fontFamily();
    double fontSize = m_fontToolBar->fontSize();
    bool bold = m_fontToolBar->isBold();
    bool italic = m_fontToolBar->isItalic();
    bool underline = m_fontToolBar->isUnderline();

    for (Frame* frame : selected) {
        if (frame->type() == Frame::Type::Text) {
            TextFrame* textFrame = static_cast<TextFrame*>(frame);

            // Get the frame item to update the editor if it's being edited
            FrameItem* frameItem = m_canvasScene->frameItemForFrame(frame);
            TextFrameItem* textFrameItem = dynamic_cast<TextFrameItem*>(frameItem);

            if (textFrameItem && textFrameItem->isEditing()) {
                // Apply directly to the editor
                textFrameItem->setEditorFontFamily(fontFamily);
                textFrameItem->setEditorFontSize(fontSize);
                textFrameItem->setEditorBold(bold);
                textFrameItem->setEditorItalic(italic);
                textFrameItem->setEditorUnderline(underline);
            }

            // Also update the model
            TextModel* model = textFrame->textModel();
            if (model) {
                // Create a character style with the current settings
                CharacterStyle style;
                style.setFontFamily(fontFamily);
                style.setFontSize(fontSize);
                style.setBold(bold);
                style.setItalic(italic);
                style.setUnderline(underline);

                // Apply to all paragraphs/runs in the text model
                QList<Paragraph> paragraphs = model->paragraphs();
                for (int i = 0; i < paragraphs.size(); ++i) {
                    Paragraph& para = paragraphs[i];
                    QList<TextRun> runs = para.runs();
                    QList<TextRun> newRuns;
                    for (const TextRun& run : runs) {
                        TextRun newRun(run.text(), style);
                        newRuns.append(newRun);
                    }
                    para.setRuns(newRuns);
                }
                model->setParagraphs(paragraphs);

                emit textFrame->contentChanged();
            }
        }
    }

    onUpdateLaTeX();
}

void MainWindow::onRefreshFromCode() {
    // Get code from the editor
    QString latex = m_latexView->code();

    if (latex.isEmpty()) {
        statusBar()->showMessage(tr("Code editor is empty"), 3000);
        return;
    }

    // Parse the LaTeX code and update the document
    // For now, this is a simple implementation that extracts text content
    // from text frames and updates them

    if (!m_document) {
        statusBar()->showMessage(tr("No document open"), 3000);
        return;
    }

    // Look for frame markers and text content
    // Format: % Frame: <id>
    QRegularExpression frameRegex("% Frame: ([a-f0-9-]+)");
    QRegularExpression textContentRegex("\\{%\\s*([^}]*)\\s*\\}\\s*$", QRegularExpression::MultilineOption);

    bool updated = false;
    QRegularExpressionMatchIterator matches = frameRegex.globalMatch(latex);

    while (matches.hasNext()) {
        QRegularExpressionMatch match = matches.next();
        QString frameId = match.captured(1);

        // Find this frame in the document
        for (int i = 0; i < m_document->pageCount(); ++i) {
            Page* page = m_document->page(i);
            for (Frame* frame : page->frames()) {
                if (frame->id() == frameId && frame->type() == Frame::Type::Text) {
                    // Found the text frame, now try to extract its content from the code
                    // This is simplified - a full implementation would parse the LaTeX properly
                    TextFrame* textFrame = static_cast<TextFrame*>(frame);
                    textFrame->textModel()->syncToTextDocument();
                    updated = true;
                }
            }
        }
    }

    if (updated) {
        m_canvasScene->rebuildScene();
        statusBar()->showMessage(tr("Refreshed from code"), 3000);
    } else {
        statusBar()->showMessage(tr("No changes detected"), 3000);
    }
}

void MainWindow::updateWindowTitle() {
    QString title = "FKLatex";

    if (!m_currentFilePath.isEmpty()) {
        QFileInfo fi(m_currentFilePath);
        title = fi.fileName() + " - FKLatex";
    } else if (m_document) {
        title = tr("Untitled") + " - FKLatex";
    }

    if (m_document && m_document->isModified()) {
        title = "*" + title;
    }

    setWindowTitle(title);
}

void MainWindow::updateActions() {
    bool hasDoc = m_document != nullptr;
    bool hasSelection = hasDoc && !m_canvasScene->selectedFrames().isEmpty();
    bool canUndo = hasDoc && m_document->undoStack()->canUndo();
    bool canRedo = hasDoc && m_document->undoStack()->canRedo();

    m_undoAction->setEnabled(canUndo);
    m_redoAction->setEnabled(canRedo);
    m_cutAction->setEnabled(hasSelection);
    m_copyAction->setEnabled(hasSelection);
    m_pasteAction->setEnabled(hasDoc);
    m_deleteAction->setEnabled(hasSelection);
}

} // namespace fklatex
