#include "TeXExporter.h"
#include "../core/document/Document.h"
#include "../latex/generator/LaTeXGenerator.h"
#include <QFile>

namespace fklatex {

bool TeXExporter::exportToFile(const Document* doc, const QString& filePath) {
    QString latex = exportToString(doc);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    file.write(latex.toUtf8());
    return true;
}

QString TeXExporter::exportToString(const Document* doc) {
    LaTeXGenerator generator;
    return generator.generate(doc);
}

} // namespace fklatex
