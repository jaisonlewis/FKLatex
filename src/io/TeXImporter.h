#ifndef FKLATEX_TEXIMPORTER_H
#define FKLATEX_TEXIMPORTER_H

#include <QObject>
#include <QString>
#include <QSizeF>
#include <QRectF>
#include <QMap>

namespace fklatex {

class Document;
class Page;
class Frame;

/**
 * @brief Imports existing LaTeX files into FKLatex documents
 *
 * This is a basic importer that handles:
 * - Document class (article, report, book, etc.)
 * - Geometry package for page size and margins
 * - TikZ nodes for positioned content
 * - Basic text content
 * - minipages and parboxes
 *
 * Limitations:
 * - Does not handle complex macros or custom commands
 * - Does not parse includes (\input, \include)
 * - Text formatting is approximated
 */
class TeXImporter : public QObject {
    Q_OBJECT

public:
    explicit TeXImporter(QObject* parent = nullptr);
    ~TeXImporter() override = default;

    /**
     * @brief Import a LaTeX file
     * @param filePath Path to the .tex file
     * @return Document pointer (caller takes ownership), or nullptr on failure
     */
    Document* import(const QString& filePath);

    /**
     * @brief Import from LaTeX source string
     * @param source LaTeX source code
     * @return Document pointer (caller takes ownership), or nullptr on failure
     */
    Document* importFromSource(const QString& source);

    QString lastError() const { return m_lastError; }

signals:
    void importProgress(int percent, const QString& message);
    void importWarning(const QString& warning);

private:
    // Parsing stages
    bool parseDocumentClass(const QString& source);
    bool parseGeometry(const QString& source);
    bool parseContent(const QString& source, Page* page);

    // Content parsing
    void parseTikzPicture(const QString& tikzSource, Page* page);
    void parseTikzNode(const QString& nodeSource, Page* page);
    void parseMinipage(const QString& content, const QRectF& geometry, Page* page);
    void parseTextContent(const QString& content, Frame* frame);

    // Utility functions
    QSizeF parsePageSize(const QString& paperSize);
    double parseLength(const QString& length);
    QString extractBraces(const QString& source, int startPos);
    QString extractBrackets(const QString& source, int startPos);
    QMap<QString, QString> parseKeyValueOptions(const QString& options);
    QString stripComments(const QString& source);

    // Document properties
    QSizeF m_pageSize;
    double m_marginTop = 72;
    double m_marginBottom = 72;
    double m_marginLeft = 72;
    double m_marginRight = 72;

    QString m_lastError;
};

} // namespace fklatex

#endif // FKLATEX_TEXIMPORTER_H
