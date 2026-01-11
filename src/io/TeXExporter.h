#ifndef FKLATEX_TEXEXPORTER_H
#define FKLATEX_TEXEXPORTER_H

#include <QString>

namespace fklatex {

class Document;

class TeXExporter {
public:
    bool exportToFile(const Document* doc, const QString& filePath);
    QString exportToString(const Document* doc);
};

} // namespace fklatex

#endif // FKLATEX_TEXEXPORTER_H
