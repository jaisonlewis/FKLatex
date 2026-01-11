# FKLatex

<p align="center">
  <img src="logo.jpg" alt="FKLatex Logo" width="400">
</p>

<p align="center">
  <strong>Funky Koala LaTeX - A WYSIWYG LaTeX Page Layout Editor</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/version-0.1.0--beta-blue" alt="Version">
  <img src="https://img.shields.io/badge/status-beta-orange" alt="Beta">
  <img src="https://img.shields.io/badge/platform-Windows-lightgrey" alt="Platform">
  <img src="https://img.shields.io/badge/license-Apache%202.0-green" alt="License">
</p>

<p align="center">
  <a href="#features">Features</a> •
  <a href="#installation">Installation</a> •
  <a href="#usage">Usage</a> •
  <a href="#building-from-source">Building</a> •
  <a href="#contributing">Contributing</a> •
  <a href="#license">License</a>
</p>

---

> **⚠️ BETA SOFTWARE**: This is version **0.1.0-beta**. The software is functional but may contain bugs and is under active development. Use at your own risk and please report any issues!

## About

FKLatex is a visual page layout editor similar to QuarkXPress, Adobe InDesign, and Scribus - but designed specifically for generating LaTeX output. Create professional documents visually and export them as LaTeX code that you can compile or further customize.

Perfect for:
- Creating LaTeX documents without memorizing syntax
- Designing presentations, posters, and reports visually
- Learning LaTeX by seeing the generated code
- Rapid prototyping of document layouts

## Features

### Document Design
- **Visual Canvas** - WYSIWYG editing with rulers, guidelines, and snap-to-grid
- **Multiple Page Support** - Create multi-page documents with easy navigation
- **Master Pages** - Define reusable page templates
- **Layers** - Organize content with layer management

### Frames & Objects
- **Text Frames** - Rich text editing with font formatting (bold, italic, underline)
- **Image Frames** - Import and position images with various fitting modes
- **Shape Tools** - Rectangle, ellipse, line, and polygon tools
- **Design Elements** - Pre-built LaTeX/TikZ elements (math symbols, arrows, diagrams, formulas)

### Text & Typography
- **Multi-column Text** - Create newspaper-style column layouts
- **Text Color** - Full color support for text
- **Character Styles** - Bold, italic, underline, superscript, subscript
- **Paragraph Alignment** - Left, center, right, and justified text

### Shapes & Graphics
- **Fill Options** - Solid colors, linear gradients, radial gradients
- **Stroke Styles** - Solid, dashed, dotted lines with customizable width
- **Corner Radius** - Rounded rectangles
- **Polygons & Stars** - Configurable sides and inner radius
- **Arrow Endings** - Multiple arrow styles for lines
- **Opacity Control** - Transparency support for all objects
- **Drop Shadows** - Add depth to your designs

### LaTeX Integration
- **Live Code Preview** - See generated LaTeX code in real-time
- **TikZ Output** - Precise positioning using TikZ
- **Math Formulas** - Pre-built formulas (Quadratic, Pythagorean, E=mc², etc.)
- **TeX Compilation** - Compile directly to PDF (requires TeX distribution)
- **Import/Export** - Import existing .tex files, export to .tex or PDF

### Professional Tools
- **Undo/Redo** - Full undo history
- **Copy/Paste** - Duplicate frames easily
- **Snap to Grid** - Precise alignment
- **Guidelines** - Drag from rulers to create guides
- **Measurements Bar** - See exact positions and dimensions
- **Zoom Controls** - Navigate large documents easily

## Screenshots

*Coming soon*

## Installation

### Windows

1. Download the latest release from the [Releases](../../releases) page
2. Extract the ZIP file
3. Run `fklatex.exe`

### Building from Source

See [Building from Source](#building-from-source) below.

## Usage

### Quick Start

1. **Launch FKLatex** - The splash screen will appear, then the main window
2. **Create a New Document** - File > New (or use the default blank document)
3. **Add Content**:
   - Select the **Text Frame** tool (T) and draw a text area
   - Double-click to edit text
   - Use the **Shape** tools to add rectangles, ellipses, lines
   - Open **Design Elements** panel to insert math symbols and formulas
4. **Style Your Content**:
   - Use the **Colors** toolbar to set fill and stroke colors
   - Adjust properties in the **Properties** panel
5. **Export**:
   - View generated LaTeX in the code panel on the right
   - File > Export TeX to save as .tex file
   - File > Export PDF to compile and save as PDF

### Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| `V` | Selection Tool |
| `T` | Text Frame Tool |
| `R` | Rectangle Tool |
| `O` | Oval Tool |
| `L` | Line Tool |
| `Ctrl+N` | New Document |
| `Ctrl+O` | Open Document |
| `Ctrl+S` | Save Document |
| `Ctrl+Z` | Undo |
| `Ctrl+Y` | Redo |
| `Ctrl+R` | Compile LaTeX |
| `Ctrl++` | Zoom In |
| `Ctrl+-` | Zoom Out |
| `Delete` | Delete Selection |

### Design Elements

The **Design Elements** panel provides pre-built LaTeX/TikZ elements organized by category:

- **Mathematical** - Integral, Summation, Product, Fraction, Square Root, Limit
- **Formulas** - Quadratic Formula, Pythagorean Theorem, E=mc², Maxwell's Equations, etc.
- **Arrows & Lines** - Various arrow styles, wavy lines, dashed lines
- **Shapes** - Circle, Rectangle, Triangle, Diamond, Star, Hexagon
- **Diagrams** - Flowchart boxes, decision diamonds, connectors
- **Decorative** - Braces, zigzag lines, coils, borders
- **Physics** - Vectors, circuits symbols, angle arcs
- **Chemistry** - Reaction arrows, benzene rings, bonds

Double-click any element to insert it into your document.

## Building from Source

### Prerequisites

- **Qt 6.5+** (Core, Gui, Widgets, Xml, Concurrent)
- **CMake 3.21+**
- **C++20 compatible compiler**:
  - Windows: MSVC 2022
  - Linux: GCC 11+
- **Optional**: Poppler-Qt6 (for PDF preview)
- **Optional**: TeX distribution (TinyTeX, MiKTeX, or TeX Live) for compilation

### Build Instructions

#### Windows (MSVC)

```bash
# Clone the repository
git clone https://github.com/yourusername/fklatex.git
cd fklatex

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake .. -DCMAKE_PREFIX_PATH=C:/Qt/6.7.0/msvc2019_64

# Build
cmake --build . --config Release

# Run
./Release/fklatex.exe
```

#### Linux

```bash
# Install dependencies (Ubuntu/Debian)
sudo apt install qt6-base-dev qt6-tools-dev cmake build-essential

# Clone and build
git clone https://github.com/yourusername/fklatex.git
cd fklatex
mkdir build && cd build
cmake ..
make -j$(nproc)

# Run
./fklatex
```

### Project Structure

```
fklatex/
├── CMakeLists.txt          # Build configuration
├── README.md               # This file
├── logo.jpg                # Application logo
├── src/
│   ├── main.cpp            # Application entry point
│   ├── app/                # Application & settings
│   ├── core/               # Document model, frames, text
│   ├── canvas/             # Graphics view, tools, items
│   ├── latex/              # LaTeX generation & compilation
│   ├── ui/                 # Main window, panels, widgets
│   ├── preview/            # PDF preview
│   ├── io/                 # File I/O (project, TeX import/export)
│   ├── commands/           # Undo/redo commands
│   └── templates/          # Document templates
├── resources/
│   └── fklatex.qrc         # Qt resources
└── tex/                    # Bundled TeX distribution (optional)
```

## File Formats

- **`.fkl`** - FKLatex project format (JSON-based)
- **`.tex`** - LaTeX source export
- **`.pdf`** - PDF export (requires TeX distribution)

## Roadmap

- [ ] Linked text frames (text flow between frames)
- [ ] More document templates
- [ ] Style sheets (reusable character/paragraph styles)
- [ ] Table support
- [ ] SVG import
- [ ] Plugin system
- [ ] Linux/macOS installers

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## License

This project is licensed under the **Apache License 2.0** - see the [LICENSE](LICENSE) file for details.

**Attribution Required**: If you fork or use this software, you must:
- Include the LICENSE and NOTICE files
- Retain all copyright notices
- Indicate any modifications made
- Provide attribution to "FKLatex" in derivative works

## Acknowledgments

- Built with [Qt](https://www.qt.io/)
- LaTeX positioning powered by [TikZ/PGF](https://github.com/pgf-tikz/pgf)
- Inspired by QuarkXPress, Adobe InDesign, and Scribus

---

<p align="center">
  Made with ❤️ for the LaTeX community
</p>
