cmake_minimum_required(VERSION 3.21)
project(FKLatex VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Xml
    Concurrent
)

# Optional: Poppler for PDF preview
find_package(Poppler COMPONENTS Qt6 QUIET)
if(Poppler_FOUND)
    add_compile_definitions(FKLATEX_HAS_POPPLER)
endif()

# Build options
option(FKLATEX_BUILD_TESTS "Build unit tests" OFF)
option(FKLATEX_BUNDLE_TEX "Bundle TinyTeX distribution" ON)

# Collect source files
set(FKLATEX_SOURCES
    src/main.cpp

    # App
    src/app/FKLatexApplication.cpp
    src/app/Settings.cpp

    # Core - Geometry
    src/core/geometry/Units.cpp

    # Core - Document
    src/core/document/Document.cpp
    src/core/document/Page.cpp
    src/core/document/Layer.cpp
    src/core/document/MasterPage.cpp

    # Core - Frames
    src/core/frames/Frame.cpp
    src/core/frames/TextFrame.cpp
    src/core/frames/ImageFrame.cpp
    src/core/frames/ShapeFrame.cpp
    src/core/frames/ColumnFrame.cpp
    src/core/frames/BlockFrame.cpp

    # Core - Text
    src/core/text/TextModel.cpp
    src/core/text/CharacterStyle.cpp
    src/core/text/ParagraphStyle.cpp

    # Canvas
    src/canvas/CanvasScene.cpp
    src/canvas/CanvasView.cpp
    src/canvas/items/PageItem.cpp
    src/canvas/items/FrameItem.cpp
    src/canvas/items/TextFrameItem.cpp
    src/canvas/items/ImageFrameItem.cpp
    src/canvas/items/ShapeFrameItem.cpp
    src/canvas/items/ColumnFrameItem.cpp
    src/canvas/items/BlockFrameItem.cpp
    src/canvas/items/GuidelineItem.cpp
    src/canvas/tools/Tool.cpp
    src/canvas/tools/SelectionTool.cpp
    src/canvas/tools/FrameTool.cpp
    src/canvas/tools/ShapeTool.cpp
    src/canvas/tools/LayoutTool.cpp

    # LaTeX
    src/latex/generator/LaTeXGenerator.cpp
    src/latex/compiler/TeXCompiler.cpp

    # UI
    src/ui/MainWindow.cpp
    src/ui/panels/PagesPanel.cpp
    src/ui/panels/LayersPanel.cpp
    src/ui/panels/PropertiesPanel.cpp
    src/ui/panels/ElementsPanel.cpp
    src/ui/widgets/LaTeXCodeView.cpp
    src/ui/widgets/UnitSpinBox.cpp
    src/ui/widgets/FontToolBar.cpp
    src/ui/widgets/ToolPalette.cpp
    src/ui/widgets/MeasurementsBar.cpp
    src/ui/widgets/ColorStrokeBar.cpp
    src/ui/widgets/DebugPanel.cpp
    src/ui/widgets/ToolOptionsBar.cpp
    src/ui/widgets/RulerWidget.cpp

    # Preview
    src/preview/PDFPreview.cpp

    # IO
    src/io/ProjectReader.cpp
    src/io/ProjectWriter.cpp
    src/io/TeXExporter.cpp
    src/io/TeXImporter.cpp

    # Commands
    src/commands/MoveCommand.cpp
    src/commands/ResizeCommand.cpp
    src/commands/CreateFrameCommand.cpp
    src/commands/DeleteCommand.cpp

    # Templates
    src/templates/TemplateManager.cpp

    # Dialogs
    src/ui/dialogs/NewDocumentDialog.cpp
)

set(FKLATEX_HEADERS
    src/app/FKLatexApplication.h
    src/app/Settings.h

    src/core/geometry/Units.h

    src/core/document/Document.h
    src/core/document/Page.h
    src/core/document/Layer.h
    src/core/document/MasterPage.h

    src/core/frames/Frame.h
    src/core/frames/TextFrame.h
    src/core/frames/ImageFrame.h
    src/core/frames/ShapeFrame.h
    src/core/frames/ColumnFrame.h
    src/core/frames/BlockFrame.h

    src/core/text/TextModel.h
    src/core/text/CharacterStyle.h
    src/core/text/ParagraphStyle.h

    src/canvas/CanvasScene.h
    src/canvas/CanvasView.h
    src/canvas/items/PageItem.h
    src/canvas/items/FrameItem.h
    src/canvas/items/TextFrameItem.h
    src/canvas/items/ImageFrameItem.h
    src/canvas/items/ShapeFrameItem.h
    src/canvas/items/ColumnFrameItem.h
    src/canvas/items/BlockFrameItem.h
    src/canvas/tools/Tool.h
    src/canvas/tools/SelectionTool.h
    src/canvas/tools/FrameTool.h
    src/canvas/tools/ShapeTool.h
    src/canvas/tools/LayoutTool.h

    src/latex/generator/LaTeXGenerator.h
    src/latex/compiler/TeXCompiler.h

    src/ui/MainWindow.h
    src/ui/panels/PagesPanel.h
    src/ui/panels/LayersPanel.h
    src/ui/panels/PropertiesPanel.h
    src/ui/widgets/LaTeXCodeView.h
    src/ui/widgets/UnitSpinBox.h
    src/ui/widgets/FontToolBar.h
    src/ui/widgets/ToolPalette.h
    src/ui/widgets/MeasurementsBar.h
    src/ui/widgets/ColorStrokeBar.h
    src/ui/widgets/DebugPanel.h
    src/ui/widgets/ToolOptionsBar.h

    src/preview/PDFPreview.h

    src/io/ProjectReader.h
    src/io/ProjectWriter.h
    src/io/TeXExporter.h
    src/io/TeXImporter.h

    src/commands/MoveCommand.h
    src/commands/ResizeCommand.h
    src/commands/CreateFrameCommand.h
    src/commands/DeleteCommand.h

    src/templates/TemplateManager.h
    src/ui/dialogs/NewDocumentDialog.h
)

# Resources
set(FKLATEX_RESOURCES
    resources/fklatex.qrc
)

# Create executable
add_executable(fklatex WIN32
    ${FKLATEX_SOURCES}
    ${FKLATEX_HEADERS}
    ${FKLATEX_RESOURCES}
)

target_include_directories(fklatex PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(fklatex PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Xml
    Qt6::Concurrent
)

if(Poppler_FOUND)
    target_link_libraries(fklatex PRIVATE Poppler::Qt6)
endif()

# Installation
include(GNUInstallDirs)
install(TARGETS fklatex RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

if(FKLATEX_BUNDLE_TEX)
    install(DIRECTORY tex/ DESTINATION ${CMAKE_INSTALL_DATADIR}/fklatex/tex
            OPTIONAL)
endif()

# Copy Qt DLLs on Windows
if(WIN32)
    add_custom_command(TARGET fklatex POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:Qt6::Core>
            $<TARGET_FILE:Qt6::Gui>
            $<TARGET_FILE:Qt6::Widgets>
            $<TARGET_FILE:Qt6::Xml>
            $<TARGET_FILE:Qt6::Concurrent>
            $<TARGET_FILE_DIR:fklatex>
    )
endif()
