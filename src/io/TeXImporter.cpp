#include "TeXImporter.h"
#include "../core/document/Document.h"
#include "../core/document/Page.h"
#include "../core/frames/TextFrame.h"
#include "../core/frames/ShapeFrame.h"
#include "../core/text/TextModel.h"
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QDebug>

namespace fklatex {

TeXImporter::TeXImporter(QObject* parent)
    : QObject(parent)
    , m_pageSize(595.28, 841.89)  // A4 default
{
}

Document* TeXImporter::import(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_lastError = tr("Could not open file: %1").arg(filePath);
        return nullptr;
    }

    QTextStream in(&file);
    QString source = in.readAll();
    file.close();

    return importFromSource(source);
}

Document* TeXImporter::importFromSource(const QString& source) {
    emit importProgress(0, tr("Parsing document..."));

    // Strip comments
    QString cleanSource = stripComments(source);

    // Parse document class
    emit importProgress(10, tr("Parsing document class..."));
    if (!parseDocumentClass(cleanSource)) {
        emit importWarning(tr("Could not parse document class, using defaults"));
    }

    // Parse geometry
    emit importProgress(20, tr("Parsing page geometry..."));
    if (!parseGeometry(cleanSource)) {
        emit importWarning(tr("Could not parse geometry, using defaults"));
    }

    // Create document
    emit importProgress(30, tr("Creating document..."));
    Document* doc = new Document();

    DocumentSettings settings = doc->settings();
    settings.pageSize = m_pageSize;
    settings.margins = Margins(m_marginTop, m_marginBottom, m_marginLeft, m_marginRight);
    doc->setSettings(settings);

    // Get the first page (created by default)
    Page* page = doc->page(0);
    if (!page) {
        m_lastError = tr("Failed to create document page");
        delete doc;
        return nullptr;
    }

    // Parse content
    emit importProgress(50, tr("Parsing content..."));
    if (!parseContent(cleanSource, page)) {
        emit importWarning(tr("Some content could not be parsed"));
    }

    emit importProgress(100, tr("Import complete"));
    return doc;
}

QString TeXImporter::stripComments(const QString& source) {
    QString result;
    QStringList lines = source.split('\n');

    for (const QString& line : lines) {
        int commentPos = -1;
        bool inString = false;

        for (int i = 0; i < line.length(); ++i) {
            if (line[i] == '%' && (i == 0 || line[i-1] != '\\')) {
                commentPos = i;
                break;
            }
        }

        if (commentPos == -1) {
            result += line + '\n';
        } else if (commentPos > 0) {
            result += line.left(commentPos) + '\n';
        }
        // Skip lines that are entirely comments
    }

    return result;
}

bool TeXImporter::parseDocumentClass(const QString& source) {
    // Match \documentclass[options]{class}
    QRegularExpression docClassRegex(R"(\\documentclass\s*(?:\[([^\]]*)\])?\s*\{([^}]+)\})");
    QRegularExpressionMatch match = docClassRegex.match(source);

    if (!match.hasMatch()) {
        return false;
    }

    QString options = match.captured(1);
    QString docClass = match.captured(2);

    // Parse options for paper size
    QStringList optList = options.split(',');
    for (const QString& opt : optList) {
        QString trimmed = opt.trimmed();
        QSizeF size = parsePageSize(trimmed);
        if (!size.isEmpty()) {
            m_pageSize = size;
            break;
        }
    }

    return true;
}

QSizeF TeXImporter::parsePageSize(const QString& paperSize) {
    QString paper = paperSize.toLower().trimmed();

    // Standard paper sizes (all in points, 1pt = 1/72 inch)
    static const QMap<QString, QSizeF> paperSizes = {
        {"a3paper", QSizeF(841.89, 1190.55)},
        {"a4paper", QSizeF(595.28, 841.89)},
        {"a5paper", QSizeF(419.53, 595.28)},
        {"a6paper", QSizeF(297.64, 419.53)},
        {"b5paper", QSizeF(498.90, 708.66)},
        {"letterpaper", QSizeF(612, 792)},
        {"legalpaper", QSizeF(612, 1008)},
        {"executivepaper", QSizeF(522, 756)},
        {"landscape", QSizeF()},  // Handled separately
    };

    if (paperSizes.contains(paper)) {
        return paperSizes[paper];
    }

    return QSizeF();
}

bool TeXImporter::parseGeometry(const QString& source) {
    // Match \usepackage[options]{geometry} or \geometry{options}
    QRegularExpression geomPkgRegex(R"(\\usepackage\s*\[([^\]]*)\]\s*\{geometry\})");
    QRegularExpression geomCmdRegex(R"(\\geometry\s*\{([^}]+)\})");

    QString options;

    QRegularExpressionMatch match = geomPkgRegex.match(source);
    if (match.hasMatch()) {
        options = match.captured(1);
    } else {
        match = geomCmdRegex.match(source);
        if (match.hasMatch()) {
            options = match.captured(1);
        }
    }

    if (options.isEmpty()) {
        return false;
    }

    QMap<QString, QString> opts = parseKeyValueOptions(options);

    // Parse paper size
    if (opts.contains("paperwidth") && opts.contains("paperheight")) {
        m_pageSize = QSizeF(parseLength(opts["paperwidth"]),
                           parseLength(opts["paperheight"]));
    } else if (opts.contains("paper")) {
        QSizeF size = parsePageSize(opts["paper"]);
        if (!size.isEmpty()) {
            m_pageSize = size;
        }
    }

    // Parse margins
    if (opts.contains("margin")) {
        double margin = parseLength(opts["margin"]);
        m_marginTop = m_marginBottom = m_marginLeft = m_marginRight = margin;
    }
    if (opts.contains("top")) {
        m_marginTop = parseLength(opts["top"]);
    }
    if (opts.contains("bottom")) {
        m_marginBottom = parseLength(opts["bottom"]);
    }
    if (opts.contains("left")) {
        m_marginLeft = parseLength(opts["left"]);
    }
    if (opts.contains("right")) {
        m_marginRight = parseLength(opts["right"]);
    }
    if (opts.contains("hmargin")) {
        double hm = parseLength(opts["hmargin"]);
        m_marginLeft = m_marginRight = hm;
    }
    if (opts.contains("vmargin")) {
        double vm = parseLength(opts["vmargin"]);
        m_marginTop = m_marginBottom = vm;
    }

    return true;
}

double TeXImporter::parseLength(const QString& length) {
    QString str = length.trimmed();

    // Extract number and unit
    QRegularExpression lengthRegex(R"((-?\d+\.?\d*)\s*(pt|in|cm|mm|bp|pc|dd|cc|sp|em|ex)?)");
    QRegularExpressionMatch match = lengthRegex.match(str);

    if (!match.hasMatch()) {
        return 0;
    }

    double value = match.captured(1).toDouble();
    QString unit = match.captured(2).toLower();

    // Convert to points
    if (unit == "pt" || unit.isEmpty()) {
        return value;
    } else if (unit == "in") {
        return value * 72.0;
    } else if (unit == "cm") {
        return value * 28.3465;
    } else if (unit == "mm") {
        return value * 2.83465;
    } else if (unit == "bp") {
        return value;  // big point = 1/72 inch (same as our point)
    } else if (unit == "pc") {
        return value * 12.0;  // pica = 12pt
    } else if (unit == "em") {
        return value * 10.0;  // approximate
    } else if (unit == "ex") {
        return value * 4.5;  // approximate
    }

    return value;
}

QMap<QString, QString> TeXImporter::parseKeyValueOptions(const QString& options) {
    QMap<QString, QString> result;

    // Split by commas, but respect nested braces
    int depth = 0;
    int start = 0;

    for (int i = 0; i <= options.length(); ++i) {
        QChar c = (i < options.length()) ? options[i] : ',';

        if (c == '{') depth++;
        else if (c == '}') depth--;
        else if (c == ',' && depth == 0) {
            QString item = options.mid(start, i - start).trimmed();
            start = i + 1;

            if (!item.isEmpty()) {
                int eqPos = item.indexOf('=');
                if (eqPos != -1) {
                    QString key = item.left(eqPos).trimmed();
                    QString value = item.mid(eqPos + 1).trimmed();
                    result[key] = value;
                } else {
                    // Boolean option
                    result[item] = "true";
                }
            }
        }
    }

    return result;
}

bool TeXImporter::parseContent(const QString& source, Page* page) {
    // Find document body
    int beginDoc = source.indexOf("\\begin{document}");
    int endDoc = source.indexOf("\\end{document}");

    if (beginDoc == -1) {
        // No document environment, try to parse as-is
        beginDoc = 0;
        endDoc = source.length();
    } else {
        beginDoc += QString("\\begin{document}").length();
    }

    if (endDoc == -1) {
        endDoc = source.length();
    }

    QString body = source.mid(beginDoc, endDoc - beginDoc);

    // Look for TikZ pictures
    QRegularExpression tikzRegex(R"(\\begin\{tikzpicture\}([\s\S]*?)\\end\{tikzpicture\})");
    QRegularExpressionMatchIterator tikzIt = tikzRegex.globalMatch(body);

    while (tikzIt.hasNext()) {
        QRegularExpressionMatch match = tikzIt.next();
        parseTikzPicture(match.captured(1), page);
    }

    // Look for standalone text (not in special environments)
    // This is simplified - in reality we'd need to track environments

    // If no TikZ content found, create a single text frame with all content
    if (page->frames().isEmpty() && !body.trimmed().isEmpty()) {
        // Create a text frame covering the content area
        QRectF contentArea(m_marginLeft, m_marginTop,
                          m_pageSize.width() - m_marginLeft - m_marginRight,
                          m_pageSize.height() - m_marginTop - m_marginBottom);

        TextFrame* frame = new TextFrame();
        frame->setGeometry(contentArea);
        frame->setName(tr("Imported Text"));

        // Clean up the body text
        QString cleanText = body;
        // Remove common LaTeX commands
        cleanText.replace(QRegularExpression(R"(\\maketitle)"), "");
        cleanText.replace(QRegularExpression(R"(\\tableofcontents)"), "");
        cleanText.replace(QRegularExpression(R"(\\section\*?\{([^}]*)\})"), "\n\\1\n");
        cleanText.replace(QRegularExpression(R"(\\subsection\*?\{([^}]*)\})"), "\n\\1\n");
        cleanText.replace(QRegularExpression(R"(\\textbf\{([^}]*)\})"), "\\1");
        cleanText.replace(QRegularExpression(R"(\\textit\{([^}]*)\})"), "\\1");
        cleanText.replace(QRegularExpression(R"(\\emph\{([^}]*)\})"), "\\1");
        cleanText.replace(QRegularExpression(R"(\\\\)"), "\n");
        cleanText.replace(QRegularExpression(R"(\s+)"), " ");
        cleanText = cleanText.trimmed();

        if (!cleanText.isEmpty()) {
            frame->textModel()->setPlainText(cleanText);
            page->addFrame(frame);
        } else {
            delete frame;
        }
    }

    return true;
}

void TeXImporter::parseTikzPicture(const QString& tikzSource, Page* page) {
    // Look for nodes
    // \node[options] at (x,y) {content};
    // \node[options] (name) at (x,y) {content};
    QRegularExpression nodeRegex(
        R"(\\node\s*(?:\[([^\]]*)\])?\s*(?:\(([^)]*)\))?\s*at\s*\(([^)]+)\)\s*\{([\s\S]*?)\}\s*;)");

    QRegularExpressionMatchIterator it = nodeRegex.globalMatch(tikzSource);

    while (it.hasNext()) {
        QRegularExpressionMatch match = it.next();
        QString options = match.captured(1);
        QString name = match.captured(2);
        QString position = match.captured(3);
        QString content = match.captured(4);

        // Parse position
        QStringList coords = position.split(',');
        if (coords.size() < 2) continue;

        double x = parseLength(coords[0]);
        double y = parseLength(coords[1]);

        // In TikZ, y-axis is often inverted, and coordinates might be relative
        // For now, assume absolute coordinates in pt

        // Parse options for size
        QMap<QString, QString> opts = parseKeyValueOptions(options);
        double width = 100;
        double height = 50;

        if (opts.contains("text width")) {
            width = parseLength(opts["text width"]);
        }
        if (opts.contains("minimum width")) {
            width = parseLength(opts["minimum width"]);
        }
        if (opts.contains("minimum height")) {
            height = parseLength(opts["minimum height"]);
        }

        // Create text frame
        TextFrame* frame = new TextFrame();
        frame->setGeometry(QRectF(x, y, width, height));
        frame->setName(name.isEmpty() ? tr("TikZ Node") : name);

        // Set content
        frame->textModel()->setPlainText(content.trimmed());

        page->addFrame(frame);
    }

    // Look for draw commands for shapes
    // \draw (x1,y1) rectangle (x2,y2);
    QRegularExpression rectRegex(
        R"(\\draw\s*(?:\[([^\]]*)\])?\s*\(([^)]+)\)\s*rectangle\s*\(([^)]+)\)\s*;)");

    QRegularExpressionMatchIterator rectIt = rectRegex.globalMatch(tikzSource);

    while (rectIt.hasNext()) {
        QRegularExpressionMatch match = rectIt.next();
        QString options = match.captured(1);
        QString corner1 = match.captured(2);
        QString corner2 = match.captured(3);

        QStringList c1 = corner1.split(',');
        QStringList c2 = corner2.split(',');

        if (c1.size() < 2 || c2.size() < 2) continue;

        double x1 = parseLength(c1[0]);
        double y1 = parseLength(c1[1]);
        double x2 = parseLength(c2[0]);
        double y2 = parseLength(c2[1]);

        QRectF rect(qMin(x1, x2), qMin(y1, y2), qAbs(x2 - x1), qAbs(y2 - y1));

        ShapeFrame* frame = new ShapeFrame(ShapeFrame::ShapeType::Rectangle);
        frame->setGeometry(rect);
        frame->setName(tr("Rectangle"));

        // Parse stroke options
        QMap<QString, QString> opts = parseKeyValueOptions(options);
        Stroke stroke;
        stroke.width = 1;
        stroke.color = Qt::black;

        if (opts.contains("line width")) {
            stroke.width = parseLength(opts["line width"]);
        }
        if (opts.contains("draw")) {
            // Could parse color here
        }

        frame->setStroke(stroke);
        page->addFrame(frame);
    }

    // Look for circles/ellipses
    // \draw (x,y) circle (r);
    // \draw (x,y) ellipse (rx and ry);
    QRegularExpression circleRegex(
        R"(\\draw\s*(?:\[([^\]]*)\])?\s*\(([^)]+)\)\s*circle\s*\(([^)]+)\)\s*;)");

    QRegularExpressionMatchIterator circleIt = circleRegex.globalMatch(tikzSource);

    while (circleIt.hasNext()) {
        QRegularExpressionMatch match = circleIt.next();
        QString options = match.captured(1);
        QString center = match.captured(2);
        QString radius = match.captured(3);

        QStringList c = center.split(',');
        if (c.size() < 2) continue;

        double cx = parseLength(c[0]);
        double cy = parseLength(c[1]);
        double r = parseLength(radius);

        QRectF rect(cx - r, cy - r, r * 2, r * 2);

        ShapeFrame* frame = new ShapeFrame(ShapeFrame::ShapeType::Ellipse);
        frame->setGeometry(rect);
        frame->setName(tr("Circle"));

        Stroke stroke;
        stroke.width = 1;
        stroke.color = Qt::black;
        frame->setStroke(stroke);

        page->addFrame(frame);
    }

    // Look for lines
    // \draw (x1,y1) -- (x2,y2);
    QRegularExpression lineRegex(
        R"(\\draw\s*(?:\[([^\]]*)\])?\s*\(([^)]+)\)\s*--\s*\(([^)]+)\)\s*;)");

    QRegularExpressionMatchIterator lineIt = lineRegex.globalMatch(tikzSource);

    while (lineIt.hasNext()) {
        QRegularExpressionMatch match = lineIt.next();
        QString options = match.captured(1);
        QString point1 = match.captured(2);
        QString point2 = match.captured(3);

        QStringList p1 = point1.split(',');
        QStringList p2 = point2.split(',');

        if (p1.size() < 2 || p2.size() < 2) continue;

        double x1 = parseLength(p1[0]);
        double y1 = parseLength(p1[1]);
        double x2 = parseLength(p2[0]);
        double y2 = parseLength(p2[1]);

        QRectF rect(qMin(x1, x2), qMin(y1, y2), qAbs(x2 - x1), qAbs(y2 - y1));

        ShapeFrame* frame = new ShapeFrame(ShapeFrame::ShapeType::Line);
        frame->setGeometry(rect);
        frame->setName(tr("Line"));

        Stroke stroke;
        stroke.width = 1;
        stroke.color = Qt::black;
        frame->setStroke(stroke);

        page->addFrame(frame);
    }
}

QString TeXImporter::extractBraces(const QString& source, int startPos) {
    if (startPos >= source.length() || source[startPos] != '{') {
        return QString();
    }

    int depth = 0;
    int start = startPos;

    for (int i = startPos; i < source.length(); ++i) {
        if (source[i] == '{') depth++;
        else if (source[i] == '}') {
            depth--;
            if (depth == 0) {
                return source.mid(start + 1, i - start - 1);
            }
        }
    }

    return QString();
}

QString TeXImporter::extractBrackets(const QString& source, int startPos) {
    if (startPos >= source.length() || source[startPos] != '[') {
        return QString();
    }

    int depth = 0;
    int start = startPos;

    for (int i = startPos; i < source.length(); ++i) {
        if (source[i] == '[') depth++;
        else if (source[i] == ']') {
            depth--;
            if (depth == 0) {
                return source.mid(start + 1, i - start - 1);
            }
        }
    }

    return QString();
}

void TeXImporter::parseMinipage(const QString& content, const QRectF& geometry, Page* page) {
    TextFrame* frame = new TextFrame();
    frame->setGeometry(geometry);
    frame->setName(tr("Minipage"));

    // Clean up content
    QString cleanText = content;
    cleanText.replace(QRegularExpression(R"(\\textbf\{([^}]*)\})"), "\\1");
    cleanText.replace(QRegularExpression(R"(\\textit\{([^}]*)\})"), "\\1");
    cleanText.replace(QRegularExpression(R"(\\emph\{([^}]*)\})"), "\\1");
    cleanText.replace(QRegularExpression(R"(\\\\)"), "\n");
    cleanText = cleanText.trimmed();

    frame->textModel()->setPlainText(cleanText);
    page->addFrame(frame);
}

void TeXImporter::parseTextContent(const QString& content, Frame* frame) {
    // This would apply formatting to the frame's text
    // For now, just set plain text
    if (TextFrame* tf = dynamic_cast<TextFrame*>(frame)) {
        tf->textModel()->setPlainText(content);
    }
}

} // namespace fklatex
