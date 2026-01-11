#ifndef FKLATEX_PROJECTREADER_H
#define FKLATEX_PROJECTREADER_H

#include <QString>
#include <QJsonObject>

namespace fklatex {

class Document;
class Frame;

class ProjectReader {
public:
    Document* read(const QString& filePath, QString* errorMessage = nullptr);
    Document* readFromData(const QByteArray& data, QString* errorMessage = nullptr);

private:
    Frame* frameFromJson(const QJsonObject& obj, Document* doc);
};

} // namespace fklatex

#endif // FKLATEX_PROJECTREADER_H
