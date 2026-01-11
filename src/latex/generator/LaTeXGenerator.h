#ifndef FKLATEX_LATEXGENERATOR_H
#define FKLATEX_LATEXGENERATOR_H

#include <QObject>
#include <QString>
#include <QStringList>

namespace fklatex {

class Document;
class Page;
class Frame;
class TextFrame;
class ImageFrame;
class ShapeFrame;
class ColumnFrame;
class BlockFrame;

class LaTeXGenerator : public QObject {
    Q_OBJECT

public:
    explicit LaTeXGenerator(QObject* parent = nullptr);
    ~LaTeXGenerator() override = default;

    // Full document generation
    QString generate(const Document* doc) const;

    // Individual frame generation (called by Frame subclasses)
    QString generateTextFrame(const TextFrame* frame) const;
    QString generateImageFrame(const ImageFrame* frame) const;
    QString generateShapeFrame(const ShapeFrame* frame) const;
    QString generateColumnFrame(const ColumnFrame* frame) const;
    QString generateBlockFrame(const BlockFrame* frame) const;

signals:
    void warningGenerated(const QString& warning);

private:
    QString generatePreamble(const Document* doc) const;
    QString generateDocumentClass(const Document* doc) const;
    QString generatePackages(const Document* doc) const;
    QString generatePageSetup(const Document* doc) const;
    QString generateCustomCommands() const;

    QString generatePage(const Page* page, int pageIndex) const;
    QString generateFrame(const Frame* frame) const;

    QString formatText(const class TextModel* text) const;
    QString escapeLatex(const QString& text) const;

    QString pointsToTeX(double points) const;
};

} // namespace fklatex

#endif // FKLATEX_LATEXGENERATOR_H
