#include "LaTeXGenerator.h"
#include "../../core/document/Document.h"
#include "../../core/document/Page.h"
#include "../../core/frames/Frame.h"
#include "../../core/frames/TextFrame.h"
#include "../../core/frames/ImageFrame.h"
#include "../../core/frames/ShapeFrame.h"
#include "../../core/frames/ColumnFrame.h"
#include "../../core/frames/BlockFrame.h"
#include "../../core/text/TextModel.h"
#include <QTextStream>

namespace fklatex {

LaTeXGenerator::LaTeXGenerator(QObject* parent)
    : QObject(parent)
{
}

QString LaTeXGenerator::generate(const Document* doc) const {
    if (!doc) return QString();

    QString latex;
    QTextStream out(&latex);

    // Preamble
    out << generatePreamble(doc);

    // Begin document
    out << "\\begin{document}\n\n";

    // Generate each page
    for (int i = 0; i < doc->pageCount(); ++i) {
        if (i > 0) {
            out << "\n\\newpage\n\n";
        }
        out << generatePage(doc->page(i), i);
    }

    // End document
    out << "\n\\end{document}\n";

    return latex;
}

QString LaTeXGenerator::generatePreamble(const Document* doc) const {
    QString preamble;
    QTextStream out(&preamble);

    out << generateDocumentClass(doc) << "\n\n";
    out << generatePackages(doc) << "\n\n";
    out << generatePageSetup(doc) << "\n\n";
    out << generateCustomCommands() << "\n\n";

    return preamble;
}

QString LaTeXGenerator::generateDocumentClass(const Document* doc) const {
    const DocumentSettings& settings = doc->settings();

    QString options;
    if (!settings.documentOptions.isEmpty()) {
        options = settings.documentOptions.join(",");
    } else {
        options = "12pt,a4paper";
    }

    return QString("\\documentclass[%1]{%2}")
        .arg(options)
        .arg(settings.documentClass);
}

QString LaTeXGenerator::generatePackages(const Document* doc) const {
    Q_UNUSED(doc)

    QStringList packages;

    // Essential packages
    packages << "\\usepackage[utf8]{inputenc}";
    packages << "\\usepackage[T1]{fontenc}";
    packages << "\\usepackage{lmodern}";

    // For absolute positioning and graphics
    packages << "\\usepackage{tikz}";
    packages << "\\usetikzlibrary{decorations.pathmorphing,decorations.pathreplacing,shapes.geometric,shapes.symbols}";

    // Graphics
    packages << "\\usepackage{graphicx}";

    // Colors
    packages << "\\usepackage{xcolor}";

    // Math packages
    packages << "\\usepackage{amsmath}";
    packages << "\\usepackage{amssymb}";

    // Page geometry
    packages << "\\usepackage{geometry}";

    // For minipage vertical alignment
    packages << "\\usepackage{calc}";

    // For styled blocks (tcolorbox)
    packages << "\\usepackage{tcolorbox}";
    packages << "\\tcbuselibrary{skins}";

    return packages.join("\n");
}

QString LaTeXGenerator::generatePageSetup(const Document* doc) const {
    const DocumentSettings& settings = doc->settings();

    QString setup;
    QTextStream out(&setup);

    // Page geometry
    out << "\\geometry{\n";
    out << "  paperwidth=" << pointsToTeX(settings.pageSize.width()) << ",\n";
    out << "  paperheight=" << pointsToTeX(settings.pageSize.height()) << ",\n";
    out << "  top=" << pointsToTeX(settings.margins.top) << ",\n";
    out << "  bottom=" << pointsToTeX(settings.margins.bottom) << ",\n";
    out << "  left=" << pointsToTeX(settings.margins.left) << ",\n";
    out << "  right=" << pointsToTeX(settings.margins.right) << "\n";
    out << "}\n";

    // Disable page numbers by default
    out << "\\pagestyle{empty}\n";

    return setup;
}

QString LaTeXGenerator::generateCustomCommands() const {
    QString commands;
    QTextStream out(&commands);

    out << "% FKLatex frame positioning commands\n";
    out << "\\newcommand{\\fklframe}[5]{%\n";
    out << "  \\begin{tikzpicture}[remember picture, overlay]\n";
    out << "    \\node[anchor=north west, inner sep=0pt, outer sep=0pt] at\n";
    out << "      ([shift={(#1, -#2)}]current page.north west) {%\n";
    out << "        \\begin{minipage}[t][#4][t]{#3}\n";
    out << "          #5\n";
    out << "        \\end{minipage}%\n";
    out << "      };\n";
    out << "  \\end{tikzpicture}%\n";
    out << "}\n";

    return commands;
}

QString LaTeXGenerator::generatePage(const Page* page, int pageIndex) const {
    Q_UNUSED(pageIndex)

    QString content;
    QTextStream out(&content);

    out << "% Page " << (pageIndex + 1) << "\n";

    // Generate frames on this page
    for (Frame* frame : page->frames()) {
        if (frame->isVisible()) {
            out << generateFrame(frame) << "\n";
        }
    }

    return content;
}

QString LaTeXGenerator::generateFrame(const Frame* frame) const {
    return frame->toLaTeX(*this);
}

QString LaTeXGenerator::generateTextFrame(const TextFrame* frame) const {
    QString content;
    QTextStream out(&content);

    // Frame ID marker for code highlighting
    out << "% Frame: " << frame->id() << "\n";

    QRectF geom = frame->geometry();
    Margins inset = frame->inset();

    // Calculate content width accounting for inset
    double contentWidth = geom.width() - inset.left - inset.right;
    double contentHeight = geom.height() - inset.top - inset.bottom;

    // Position including inset offset
    double x = geom.x() + inset.left;
    double y = geom.y() + inset.top;

    out << "\\fklframe{" << pointsToTeX(x) << "}{" << pointsToTeX(y) << "}";
    out << "{" << pointsToTeX(contentWidth) << "}";
    out << "{" << pointsToTeX(contentHeight) << "}{%\n";

    // Handle rotation if present
    if (qAbs(frame->rotation()) > 0.01) {
        out << "  \\rotatebox{" << -frame->rotation() << "}{%\n";
    }

    // Text content
    out << formatText(frame->textModel());

    if (qAbs(frame->rotation()) > 0.01) {
        out << "  }%\n";
    }

    out << "}\n";

    return content;
}

QString LaTeXGenerator::generateImageFrame(const ImageFrame* frame) const {
    QString content;
    QTextStream out(&content);

    // Frame ID marker for code highlighting
    out << "% Frame: " << frame->id() << "\n";

    if (!frame->hasImage()) {
        out << "% Empty image frame\n";
        return content;
    }

    QRectF geom = frame->geometry();

    out << "\\begin{tikzpicture}[remember picture, overlay]\n";
    out << "  \\node[anchor=north west, inner sep=0pt] at\n";
    out << "    ([shift={(" << pointsToTeX(geom.x()) << ", ";
    out << "-" << pointsToTeX(geom.y()) << ")}]current page.north west) {\n";
    out << "    \\includegraphics[width=" << pointsToTeX(geom.width());
    out << ", height=" << pointsToTeX(geom.height()) << ", keepaspectratio]";
    out << "{" << escapeLatex(frame->imagePath()) << "}\n";
    out << "  };\n";
    out << "\\end{tikzpicture}\n";

    return content;
}

QString LaTeXGenerator::generateShapeFrame(const ShapeFrame* frame) const {
    QString content;
    QTextStream out(&content);

    // Frame ID marker for code highlighting
    out << "% Frame: " << frame->id() << "\n";

    QRectF geom = frame->geometry();

    // If frame has custom LaTeX/TikZ code (design element), use that
    if (frame->hasCustomLatex()) {
        out << "\\begin{tikzpicture}[remember picture, overlay]\n";
        out << "  \\begin{scope}[shift={([shift={(" << pointsToTeX(geom.x() + geom.width()/2) << ", ";
        out << "-" << pointsToTeX(geom.y() + geom.height()/2) << ")}]current page.north west)}]\n";
        out << "    " << frame->customLatex() << "\n";
        out << "  \\end{scope}\n";
        out << "\\end{tikzpicture}\n";
        return content;
    }
    Stroke stroke = frame->stroke();
    Fill fill = frame->fill();

    out << "\\begin{tikzpicture}[remember picture, overlay]\n";

    // Define colors if needed
    if (fill.isVisible()) {
        out << "  \\definecolor{fillcolor}{RGB}{"
            << fill.color.red() << "," << fill.color.green() << "," << fill.color.blue() << "}\n";
        if (fill.isGradient()) {
            out << "  \\definecolor{fillendcolor}{RGB}{"
                << fill.gradientEndColor.red() << "," << fill.gradientEndColor.green() << "," << fill.gradientEndColor.blue() << "}\n";
        }
    }
    if (stroke.isVisible()) {
        out << "  \\definecolor{strokecolor}{RGB}{"
            << stroke.color.red() << "," << stroke.color.green() << "," << stroke.color.blue() << "}\n";
    }

    // Build style
    QStringList styles;
    if (fill.isVisible() && frame->shapeType() != ShapeFrame::ShapeType::Line) {
        if (fill.isGradient()) {
            // TikZ shading for gradients
            if (fill.type == Fill::Type::LinearGradient) {
                double angle = fill.gradientAngle;
                styles << QString("shading=axis, shading angle=%1, left color=fillcolor, right color=fillendcolor").arg(angle);
            } else {
                styles << "shading=radial, inner color=fillcolor, outer color=fillendcolor";
            }
        } else {
            styles << "fill=fillcolor";
        }
    }
    if (stroke.isVisible()) {
        styles << "draw=strokecolor";
        styles << QString("line width=%1pt").arg(stroke.width);

        // Line style
        switch (stroke.style) {
            case Qt::DashLine:
                styles << "dashed";
                break;
            case Qt::DotLine:
                styles << "dotted";
                break;
            case Qt::DashDotLine:
                styles << "dash dot";
                break;
            case Qt::DashDotDotLine:
                styles << "dash dot dot";
                break;
            default:
                break;
        }
    }

    QString styleStr = styles.isEmpty() ? "" : "[" + styles.join(", ") + "]";

    switch (frame->shapeType()) {
        case ShapeFrame::ShapeType::Rectangle:
            if (frame->cornerRadius() > 0) {
                styles << QString("rounded corners=%1").arg(pointsToTeX(frame->cornerRadius()));
                styleStr = "[" + styles.join(", ") + "]";
            }
            out << "  \\draw" << styleStr << " ";
            out << "([shift={(" << pointsToTeX(geom.x()) << ", ";
            out << "-" << pointsToTeX(geom.y()) << ")}]current page.north west) ";
            out << "rectangle +(" << pointsToTeX(geom.width()) << ", ";
            out << "-" << pointsToTeX(geom.height()) << ");\n";
            break;

        case ShapeFrame::ShapeType::Ellipse:
            out << "  \\draw" << styleStr << " ";
            out << "([shift={(" << pointsToTeX(geom.x() + geom.width()/2) << ", ";
            out << "-" << pointsToTeX(geom.y() + geom.height()/2) << ")}]current page.north west) ";
            out << "ellipse (" << pointsToTeX(geom.width()/2) << " and ";
            out << pointsToTeX(geom.height()/2) << ");\n";
            break;

        case ShapeFrame::ShapeType::Line: {
            // Use actual line start/end points for precise positioning
            QPointF lineStart = frame->lineStart();
            QPointF lineEnd = frame->lineEnd();

            // Convert frame-local coordinates to page coordinates
            double startX = geom.x() + lineStart.x();
            double startY = geom.y() + lineStart.y();
            double endX = geom.x() + lineEnd.x();
            double endY = geom.y() + lineEnd.y();

            out << "  \\draw" << styleStr << " ";
            out << "([shift={(" << pointsToTeX(startX) << ", ";
            out << "-" << pointsToTeX(startY) << ")}]current page.north west) -- ";
            out << "([shift={(" << pointsToTeX(endX) << ", ";
            out << "-" << pointsToTeX(endY) << ")}]current page.north west);\n";
            break;
        }

        case ShapeFrame::ShapeType::Polygon: {
            // Generate polygon/star path using TikZ
            int sides = frame->polygonSides();
            bool isStar = frame->isStarPolygon();
            double innerRatio = frame->starInnerRadius();

            double cx = geom.x() + geom.width() / 2;
            double cy = geom.y() + geom.height() / 2;
            double rx = geom.width() / 2;
            double ry = geom.height() / 2;

            out << "  \\draw" << styleStr << " ";

            if (isStar) {
                // Star polygon with alternating inner/outer points
                for (int i = 0; i < sides * 2; ++i) {
                    double angle = i * M_PI / sides - M_PI / 2;
                    double r = (i % 2 == 0) ? 1.0 : innerRatio;
                    double px = cx + rx * r * cos(angle);
                    double py = cy + ry * r * sin(angle);

                    if (i == 0) {
                        out << "([shift={(" << pointsToTeX(px) << ", -" << pointsToTeX(py) << ")}]current page.north west)";
                    } else {
                        out << " -- ([shift={(" << pointsToTeX(px) << ", -" << pointsToTeX(py) << ")}]current page.north west)";
                    }
                }
            } else {
                // Regular polygon
                for (int i = 0; i < sides; ++i) {
                    double angle = i * 2 * M_PI / sides - M_PI / 2;
                    double px = cx + rx * cos(angle);
                    double py = cy + ry * sin(angle);

                    if (i == 0) {
                        out << "([shift={(" << pointsToTeX(px) << ", -" << pointsToTeX(py) << ")}]current page.north west)";
                    } else {
                        out << " -- ([shift={(" << pointsToTeX(px) << ", -" << pointsToTeX(py) << ")}]current page.north west)";
                    }
                }
            }
            out << " -- cycle;\n";
            break;
        }

        default:
            out << "  % Unsupported shape type\n";
            break;
    }

    out << "\\end{tikzpicture}\n";

    return content;
}

QString LaTeXGenerator::formatText(const TextModel* text) const {
    if (!text) return QString();

    QString result;
    QTextStream out(&result);

    for (const Paragraph& para : text->paragraphs()) {
        const ParagraphStyle& pStyle = para.style();

        // Paragraph alignment
        switch (pStyle.alignment()) {
            case Qt::AlignLeft:
                out << "\\raggedright\n";
                break;
            case Qt::AlignCenter:
                out << "\\centering\n";
                break;
            case Qt::AlignRight:
                out << "\\raggedleft\n";
                break;
            default:
                // Justify is default in LaTeX
                break;
        }

        // Process text runs
        for (const TextRun& run : para.runs()) {
            QString formatted = escapeLatex(run.text());
            const CharacterStyle& cStyle = run.style();

            if (cStyle.isBold()) {
                formatted = "\\textbf{" + formatted + "}";
            }
            if (cStyle.isItalic()) {
                formatted = "\\textit{" + formatted + "}";
            }
            if (cStyle.isUnderline()) {
                formatted = "\\underline{" + formatted + "}";
            }
            if (cStyle.isSmallCaps()) {
                formatted = "\\textsc{" + formatted + "}";
            }
            if (cStyle.isSuperscript()) {
                formatted = "\\textsuperscript{" + formatted + "}";
            }
            if (cStyle.isSubscript()) {
                formatted = "\\textsubscript{" + formatted + "}";
            }

            out << formatted;
        }

        out << "\n\n"; // Paragraph break
    }

    return result;
}

QString LaTeXGenerator::escapeLatex(const QString& text) const {
    QString result = text;

    // Order matters - backslash first
    result.replace("\\", "\\textbackslash{}");
    result.replace("{", "\\{");
    result.replace("}", "\\}");
    result.replace("$", "\\$");
    result.replace("&", "\\&");
    result.replace("#", "\\#");
    result.replace("_", "\\_");
    result.replace("^", "\\^{}");
    result.replace("~", "\\~{}");
    result.replace("%", "\\%");

    return result;
}

QString LaTeXGenerator::pointsToTeX(double points) const {
    // LaTeX uses bp (big points, 1/72 inch) which is what we use internally
    return QString::number(points, 'f', 2) + "bp";
}

QString LaTeXGenerator::generateColumnFrame(const ColumnFrame* frame) const {
    QString content;
    QTextStream out(&content);

    // Frame ID marker for code highlighting
    out << "% Frame: " << frame->id() << "\n";

    QRectF geom = frame->geometry();
    int colCount = frame->columnCount();

    out << "\\begin{tikzpicture}[remember picture, overlay]\n";
    out << "  \\node[anchor=north west, inner sep=0pt] at\n";
    out << "    ([shift={(" << pointsToTeX(geom.x()) << ", ";
    out << "-" << pointsToTeX(geom.y()) << ")}]current page.north west) {\n";
    out << "    \\begin{minipage}[t]{" << pointsToTeX(geom.width()) << "}\n";

    // Use minipage-based columns for compatibility
    QList<double> widths = frame->columnWidths();
    double sepWidth = frame->columnSeparation();

    for (int i = 0; i < colCount; ++i) {
        double colWidthFraction = (i < widths.size()) ? widths[i] : (1.0 / colCount);
        double colWidth = geom.width() * colWidthFraction - sepWidth;

        out << "      \\begin{minipage}[t]{" << pointsToTeX(colWidth) << "}\n";

        // Generate frames in this column
        QList<Frame*> colFrames = frame->framesInColumn(i);
        if (colFrames.isEmpty()) {
            out << "        % Column " << (i + 1) << " content\n";
        } else {
            for (Frame* childFrame : colFrames) {
                out << "        " << generateFrame(childFrame);
            }
        }

        out << "      \\end{minipage}\n";

        // Add separator space
        if (i < colCount - 1) {
            out << "      \\hspace{" << pointsToTeX(sepWidth) << "}\n";
        }
    }

    out << "    \\end{minipage}\n";
    out << "  };\n";
    out << "\\end{tikzpicture}\n";

    return content;
}

QString LaTeXGenerator::generateBlockFrame(const BlockFrame* frame) const {
    QString content;
    QTextStream out(&content);

    // Frame ID marker for code highlighting
    out << "% Frame: " << frame->id() << "\n";

    QRectF geom = frame->geometry();

    out << "\\begin{tikzpicture}[remember picture, overlay]\n";
    out << "  \\node[anchor=north west, inner sep=0pt] at\n";
    out << "    ([shift={(" << pointsToTeX(geom.x()) << ", ";
    out << "-" << pointsToTeX(geom.y()) << ")}]current page.north west) {\n";
    out << "    \\begin{minipage}[t]{" << pointsToTeX(geom.width()) << "}\n";

    // Determine block type
    QString blockEnv;
    switch (frame->blockType()) {
        case BlockFrame::BlockType::Alert:
            blockEnv = "alertblock";
            break;
        case BlockFrame::BlockType::Example:
            blockEnv = "exampleblock";
            break;
        case BlockFrame::BlockType::Definition:
            blockEnv = "block";  // Use block with different styling
            break;
        case BlockFrame::BlockType::Theorem:
            blockEnv = "block";  // Use block with different styling
            break;
        default:
            blockEnv = "block";
            break;
    }

    // For standalone documents, use tcolorbox instead of Beamer blocks
    // This provides similar styling without requiring Beamer document class

    // Get block colors
    QColor titleBg = frame->titleBackgroundColor();
    QColor contentBg = frame->contentBackgroundColor();
    QColor titleText = frame->titleTextColor();
    QColor contentText = frame->contentTextColor();

    // Use tcolorbox for flexible block styling
    out << "      \\begin{tcolorbox}[\n";
    out << "        colback={rgb,255:red," << contentBg.red() << ";green," << contentBg.green() << ";blue," << contentBg.blue() << "},\n";
    out << "        colframe={rgb,255:red," << titleBg.red() << ";green," << titleBg.green() << ";blue," << titleBg.blue() << "},\n";
    out << "        coltitle={rgb,255:red," << titleText.red() << ";green," << titleText.green() << ";blue," << titleText.blue() << "},\n";
    out << "        coltext={rgb,255:red," << contentText.red() << ";green," << contentText.green() << ";blue," << contentText.blue() << "},\n";
    out << "        title={" << escapeLatex(frame->title()) << "},\n";
    out << "        fonttitle=\\bfseries,\n";
    out << "        arc=" << pointsToTeX(frame->cornerRadius()) << ",\n";
    out << "        boxrule=0pt,\n";
    out << "        toptitle=3pt,\n";
    out << "        bottomtitle=3pt,\n";
    out << "        left=5pt,\n";
    out << "        right=5pt,\n";
    out << "        top=5pt,\n";
    out << "        bottom=5pt\n";
    out << "      ]\n";
    out << "        " << escapeLatex(frame->content()) << "\n";
    out << "      \\end{tcolorbox}\n";

    out << "    \\end{minipage}\n";
    out << "  };\n";
    out << "\\end{tikzpicture}\n";

    return content;
}

} // namespace fklatex
