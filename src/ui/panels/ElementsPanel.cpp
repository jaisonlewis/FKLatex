#include "ElementsPanel.h"
#include "../../core/document/Document.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>

namespace fklatex {

ElementsPanel::ElementsPanel(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(4);

    // Category selector
    QLabel* categoryLabel = new QLabel(tr("Category:"), this);
    layout->addWidget(categoryLabel);

    m_categoryCombo = new QComboBox(this);
    m_categoryCombo->addItem(tr("All Elements"), "all");
    m_categoryCombo->addItem(tr("Mathematical"), "math");
    m_categoryCombo->addItem(tr("Formulas"), "formulas");
    m_categoryCombo->addItem(tr("Arrows & Lines"), "arrows");
    m_categoryCombo->addItem(tr("Shapes"), "shapes");
    m_categoryCombo->addItem(tr("Diagrams"), "diagrams");
    m_categoryCombo->addItem(tr("Decorative"), "decorative");
    m_categoryCombo->addItem(tr("Physics"), "physics");
    m_categoryCombo->addItem(tr("Chemistry"), "chemistry");
    layout->addWidget(m_categoryCombo);

    // Elements list
    m_elementsList = new QListWidget(this);
    m_elementsList->setIconSize(QSize(64, 64));
    m_elementsList->setViewMode(QListView::IconMode);
    m_elementsList->setFlow(QListView::LeftToRight);
    m_elementsList->setWrapping(true);
    m_elementsList->setResizeMode(QListView::Adjust);
    m_elementsList->setSpacing(8);
    m_elementsList->setMovement(QListView::Static);
    layout->addWidget(m_elementsList);

    // Setup predefined elements
    setupElements();

    // Connect signals
    connect(m_categoryCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ElementsPanel::onCategoryChanged);
    connect(m_elementsList, &QListWidget::itemDoubleClicked,
            this, &ElementsPanel::onElementDoubleClicked);
    connect(m_elementsList, &QListWidget::itemClicked,
            this, &ElementsPanel::onElementClicked);

    // Initial population
    populateList("all");
}

void ElementsPanel::setDocument(Document* doc) {
    m_document = doc;
}

void ElementsPanel::setupElements() {
    // Mathematical Elements
    m_elements.append({
        tr("Integral"), "math",
        "\\draw (0,0) node {$\\displaystyle\\int$};",
        "", QSize(40, 60)
    });
    m_elements.append({
        tr("Summation"), "math",
        "\\draw (0,0) node {$\\displaystyle\\sum$};",
        "", QSize(40, 50)
    });
    m_elements.append({
        tr("Product"), "math",
        "\\draw (0,0) node {$\\displaystyle\\prod$};",
        "", QSize(40, 50)
    });
    m_elements.append({
        tr("Fraction"), "math",
        "\\draw (0,0) node {$\\displaystyle\\frac{a}{b}$};",
        "", QSize(40, 50)
    });
    m_elements.append({
        tr("Square Root"), "math",
        "\\draw (0,0) node {$\\sqrt{x}$};",
        "", QSize(50, 40)
    });
    m_elements.append({
        tr("Limit"), "math",
        "\\draw (0,0) node {$\\displaystyle\\lim_{x\\to\\infty}$};",
        "", QSize(60, 50)
    });

    // Formulas - Common math equations
    m_elements.append({
        tr("Quadratic Formula"), "formulas",
        "\\draw (0,0) node {$x = \\frac{-b \\pm \\sqrt{b^2-4ac}}{2a}$};",
        "", QSize(180, 50)
    });
    m_elements.append({
        tr("Pythagorean Theorem"), "formulas",
        "\\draw (0,0) node {$a^2 + b^2 = c^2$};",
        "", QSize(120, 40)
    });
    m_elements.append({
        tr("Euler's Identity"), "formulas",
        "\\draw (0,0) node {$e^{i\\pi} + 1 = 0$};",
        "", QSize(100, 40)
    });
    m_elements.append({
        tr("Derivative"), "formulas",
        "\\draw (0,0) node {$\\frac{d}{dx}f(x) = \\lim_{h\\to 0}\\frac{f(x+h)-f(x)}{h}$};",
        "", QSize(220, 50)
    });
    m_elements.append({
        tr("Definite Integral"), "formulas",
        "\\draw (0,0) node {$\\int_a^b f(x)\\,dx = F(b) - F(a)$};",
        "", QSize(180, 50)
    });
    m_elements.append({
        tr("Taylor Series"), "formulas",
        "\\draw (0,0) node {$f(x) = \\sum_{n=0}^{\\infty}\\frac{f^{(n)}(a)}{n!}(x-a)^n$};",
        "", QSize(220, 50)
    });
    m_elements.append({
        tr("Binomial Theorem"), "formulas",
        "\\draw (0,0) node {$(a+b)^n = \\sum_{k=0}^{n}\\binom{n}{k}a^{n-k}b^k$};",
        "", QSize(220, 50)
    });
    m_elements.append({
        tr("Matrix 2x2"), "formulas",
        "\\draw (0,0) node {$\\begin{pmatrix} a & b \\\\ c & d \\end{pmatrix}$};",
        "", QSize(80, 60)
    });
    m_elements.append({
        tr("Matrix 3x3"), "formulas",
        "\\draw (0,0) node {$\\begin{pmatrix} a & b & c \\\\ d & e & f \\\\ g & h & i \\end{pmatrix}$};",
        "", QSize(100, 80)
    });
    m_elements.append({
        tr("Gaussian Integral"), "formulas",
        "\\draw (0,0) node {$\\int_{-\\infty}^{\\infty}e^{-x^2}dx = \\sqrt{\\pi}$};",
        "", QSize(180, 50)
    });
    m_elements.append({
        tr("E=mc^2"), "formulas",
        "\\draw (0,0) node {$E = mc^2$};",
        "", QSize(80, 40)
    });
    m_elements.append({
        tr("Schrodinger Equation"), "formulas",
        "\\draw (0,0) node {$i\\hbar\\frac{\\partial}{\\partial t}\\Psi = \\hat{H}\\Psi$};",
        "", QSize(160, 50)
    });
    m_elements.append({
        tr("Maxwell's Equations"), "formulas",
        "\\draw (0,0) node {$\\nabla \\cdot \\mathbf{E} = \\frac{\\rho}{\\epsilon_0}$};",
        "", QSize(140, 50)
    });
    m_elements.append({
        tr("Custom Formula"), "formulas",
        "\\draw (0,0) node {$f(x) = $};",
        "", QSize(100, 40)
    });

    // Arrows & Lines
    m_elements.append({
        tr("Right Arrow"), "arrows",
        "\\draw[->, thick] (0,0) -- (2,0);",
        "", QSize(80, 20)
    });
    m_elements.append({
        tr("Double Arrow"), "arrows",
        "\\draw[<->, thick] (0,0) -- (2,0);",
        "", QSize(80, 20)
    });
    m_elements.append({
        tr("Curved Arrow"), "arrows",
        "\\draw[->, thick] (0,0) to[bend left] (2,0);",
        "", QSize(80, 40)
    });
    m_elements.append({
        tr("Wavy Line"), "arrows",
        "\\draw[decorate, decoration={snake}] (0,0) -- (2,0);",
        "", QSize(80, 20)
    });
    m_elements.append({
        tr("Dashed Line"), "arrows",
        "\\draw[dashed, thick] (0,0) -- (2,0);",
        "", QSize(80, 20)
    });
    m_elements.append({
        tr("Dotted Line"), "arrows",
        "\\draw[dotted, thick] (0,0) -- (2,0);",
        "", QSize(80, 20)
    });

    // Shapes
    m_elements.append({
        tr("Circle"), "shapes",
        "\\draw (0,0) circle (1);",
        "", QSize(60, 60)
    });
    m_elements.append({
        tr("Filled Circle"), "shapes",
        "\\fill[blue!30] (0,0) circle (1);\\draw (0,0) circle (1);",
        "", QSize(60, 60)
    });
    m_elements.append({
        tr("Rectangle"), "shapes",
        "\\draw (0,0) rectangle (2,1);",
        "", QSize(80, 40)
    });
    m_elements.append({
        tr("Rounded Rect"), "shapes",
        "\\draw[rounded corners=5pt] (0,0) rectangle (2,1);",
        "", QSize(80, 40)
    });
    m_elements.append({
        tr("Triangle"), "shapes",
        "\\draw (0,0) -- (1,1.5) -- (2,0) -- cycle;",
        "", QSize(60, 50)
    });
    m_elements.append({
        tr("Diamond"), "shapes",
        "\\draw (1,0) -- (2,1) -- (1,2) -- (0,1) -- cycle;",
        "", QSize(60, 60)
    });
    m_elements.append({
        tr("Star"), "shapes",
        "\\foreach \\i in {0,72,...,288} {\\draw (\\i:1) -- (\\i+36:0.5);}",
        "", QSize(60, 60)
    });
    m_elements.append({
        tr("Hexagon"), "shapes",
        "\\draw (0:1) \\foreach \\x in {60,120,...,360} {-- (\\x:1)} -- cycle;",
        "", QSize(60, 60)
    });

    // Diagrams
    m_elements.append({
        tr("Flowchart Box"), "diagrams",
        "\\node[draw, rectangle, minimum width=2cm, minimum height=1cm] {Process};",
        "", QSize(100, 50)
    });
    m_elements.append({
        tr("Decision Diamond"), "diagrams",
        "\\node[draw, diamond, aspect=2] {Decision?};",
        "", QSize(80, 60)
    });
    m_elements.append({
        tr("Terminal (Oval)"), "diagrams",
        "\\node[draw, ellipse, minimum width=2cm] {Start/End};",
        "", QSize(100, 40)
    });
    m_elements.append({
        tr("Data (Parallelogram)"), "diagrams",
        "\\node[draw, trapezium, trapezium left angle=70, trapezium right angle=110] {Input};",
        "", QSize(100, 40)
    });
    m_elements.append({
        tr("Connector"), "diagrams",
        "\\node[draw, circle, minimum size=0.5cm] {1};",
        "", QSize(30, 30)
    });

    // Decorative
    m_elements.append({
        tr("Brace"), "decorative",
        "\\draw[decorate, decoration={brace, amplitude=10pt}] (0,0) -- (2,0);",
        "", QSize(80, 30)
    });
    m_elements.append({
        tr("Double Brace"), "decorative",
        "\\draw[decorate, decoration={brace, amplitude=10pt, mirror}] (0,0) -- (2,0);",
        "", QSize(80, 30)
    });
    m_elements.append({
        tr("Zigzag Line"), "decorative",
        "\\draw[decorate, decoration={zigzag}] (0,0) -- (2,0);",
        "", QSize(80, 20)
    });
    m_elements.append({
        tr("Coil/Spring"), "decorative",
        "\\draw[decorate, decoration={coil}] (0,0) -- (2,0);",
        "", QSize(80, 30)
    });
    m_elements.append({
        tr("Frame Border"), "decorative",
        "\\draw[double, thick] (0,0) rectangle (3,2);",
        "", QSize(120, 80)
    });

    // Physics
    m_elements.append({
        tr("Vector"), "physics",
        "\\draw[->, very thick, red] (0,0) -- (1.5,1) node[right] {$\\vec{F}$};",
        "", QSize(80, 50)
    });
    m_elements.append({
        tr("Angle Arc"), "physics",
        "\\draw (1,0) arc (0:45:1);\\draw (0,0) -- (1.5,0);\\draw (0,0) -- (1,1);",
        "", QSize(60, 60)
    });
    m_elements.append({
        tr("Spring Symbol"), "physics",
        "\\draw[decoration={aspect=0.3, segment length=2mm, amplitude=3mm, coil}, decorate] (0,0) -- (2,0);",
        "", QSize(80, 30)
    });
    m_elements.append({
        tr("Resistor"), "physics",
        "\\draw (0,0) to[R] (2,0);",
        "", QSize(80, 30)
    });
    m_elements.append({
        tr("Capacitor"), "physics",
        "\\draw (0,0) to[C] (2,0);",
        "", QSize(80, 30)
    });
    m_elements.append({
        tr("Ground"), "physics",
        "\\node[ground] at (0,0) {};",
        "", QSize(40, 40)
    });

    // Chemistry
    m_elements.append({
        tr("Reaction Arrow"), "chemistry",
        "\\draw[->, thick] (0,0) -- (2,0) node[midway, above] {heat};",
        "", QSize(100, 30)
    });
    m_elements.append({
        tr("Equilibrium"), "chemistry",
        "\\draw[transform canvas={yshift=2pt}, ->] (0,0) -- (2,0);\\draw[transform canvas={yshift=-2pt}, <-] (0,0) -- (2,0);",
        "", QSize(80, 30)
    });
    m_elements.append({
        tr("Benzene Ring"), "chemistry",
        "\\draw (0:1) \\foreach \\x in {60,120,...,360} {-- (\\x:1)} -- cycle;\\draw (0,0) circle (0.5);",
        "", QSize(60, 60)
    });
    m_elements.append({
        tr("Plus Sign"), "chemistry",
        "\\node at (0,0) {\\Large +};",
        "", QSize(30, 30)
    });
    m_elements.append({
        tr("Bond (Single)"), "chemistry",
        "\\draw (0,0) -- (1,0);",
        "", QSize(50, 10)
    });
    m_elements.append({
        tr("Bond (Double)"), "chemistry",
        "\\draw (0,0.05) -- (1,0.05);\\draw (0,-0.05) -- (1,-0.05);",
        "", QSize(50, 10)
    });
}

void ElementsPanel::onCategoryChanged(int index) {
    QString category = m_categoryCombo->itemData(index).toString();
    populateList(category);
}

void ElementsPanel::populateList(const QString& category) {
    m_elementsList->clear();

    for (int i = 0; i < m_elements.size(); ++i) {
        const DesignElement& elem = m_elements[i];

        if (category != "all" && elem.category != category) {
            continue;
        }

        QListWidgetItem* item = new QListWidgetItem(elem.name);
        item->setData(Qt::UserRole, i);  // Store index
        item->setIcon(QIcon(createPreview(elem)));
        item->setToolTip(tr("Double-click to insert\n\nLaTeX: %1").arg(elem.latexCode));
        m_elementsList->addItem(item);
    }
}

QPixmap ElementsPanel::createPreview(const DesignElement& element) {
    // Create a simple preview icon
    QPixmap pixmap(64, 64);
    pixmap.fill(Qt::white);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw a border
    painter.setPen(QPen(Qt::lightGray, 1));
    painter.drawRect(0, 0, 63, 63);

    // Draw category-specific preview
    painter.setPen(QPen(Qt::black, 2));

    if (element.category == "math") {
        painter.setFont(QFont("Times New Roman", 20, QFont::Bold));
        painter.drawText(pixmap.rect(), Qt::AlignCenter, element.name.left(3));
    }
    else if (element.category == "formulas") {
        painter.setFont(QFont("Times New Roman", 10));
        painter.drawText(pixmap.rect(), Qt::AlignCenter | Qt::TextWordWrap, "f(x)=");
    }
    else if (element.category == "arrows") {
        painter.drawLine(10, 32, 54, 32);
        // Arrow head
        painter.drawLine(44, 22, 54, 32);
        painter.drawLine(44, 42, 54, 32);
    }
    else if (element.category == "shapes") {
        if (element.name.contains("Circle")) {
            painter.drawEllipse(12, 12, 40, 40);
        } else if (element.name.contains("Rectangle") || element.name.contains("Rect")) {
            painter.drawRect(8, 18, 48, 28);
        } else if (element.name.contains("Triangle")) {
            QPolygon triangle;
            triangle << QPoint(32, 10) << QPoint(54, 54) << QPoint(10, 54);
            painter.drawPolygon(triangle);
        } else if (element.name.contains("Diamond")) {
            QPolygon diamond;
            diamond << QPoint(32, 8) << QPoint(56, 32) << QPoint(32, 56) << QPoint(8, 32);
            painter.drawPolygon(diamond);
        } else {
            // Generic shape
            painter.drawRect(12, 12, 40, 40);
        }
    }
    else if (element.category == "diagrams") {
        painter.drawRoundedRect(8, 18, 48, 28, 5, 5);
        painter.setFont(QFont("Arial", 8));
        painter.drawText(pixmap.rect(), Qt::AlignCenter, "Flow");
    }
    else if (element.category == "decorative") {
        // Draw wavy line
        QPainterPath path;
        path.moveTo(8, 32);
        for (int x = 8; x < 56; x += 8) {
            path.quadTo(x + 4, 24, x + 8, 32);
        }
        painter.drawPath(path);
    }
    else if (element.category == "physics") {
        // Draw vector arrow
        painter.drawLine(10, 50, 50, 20);
        painter.drawLine(40, 22, 50, 20);
        painter.drawLine(48, 30, 50, 20);
    }
    else if (element.category == "chemistry") {
        // Draw hexagon (benzene-like)
        QPolygon hex;
        for (int i = 0; i < 6; ++i) {
            double angle = i * M_PI / 3 - M_PI / 6;
            hex << QPoint(32 + 20 * cos(angle), 32 + 20 * sin(angle));
        }
        painter.drawPolygon(hex);
    }

    return pixmap;
}

void ElementsPanel::onElementClicked(QListWidgetItem* item) {
    int index = item->data(Qt::UserRole).toInt();
    if (index >= 0 && index < m_elements.size()) {
        emit elementSelected(m_elements[index]);
    }
}

void ElementsPanel::onElementDoubleClicked(QListWidgetItem* item) {
    int index = item->data(Qt::UserRole).toInt();
    if (index >= 0 && index < m_elements.size()) {
        emit insertElementRequested(m_elements[index]);
    }
}

} // namespace fklatex
