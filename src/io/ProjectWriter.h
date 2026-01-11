#ifndef FKLATEX_PROJECTWRITER_H
#define FKLATEX_PROJECTWRITER_H

#include <QString>
#include <QByteArray>
#include <QJsonObject>

namespace fklatex {

class Document;
class Frame;

class ProjectWriter {
public:
    bool write(const Document* doc, const QString& filePath);
    QByteArray toJson(const Document* doc);

private:
    QJsonObject frameToJson(const Frame* frame);
};

} // namespace fklatex

#endif // FKLATEX_PROJECTWRITER_H
