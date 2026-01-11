#ifndef FKLATEX_TEMPLATEMANAGER_H
#define FKLATEX_TEMPLATEMANAGER_H

#include <QObject>
#include <QList>
#include <QString>
#include <QSizeF>

namespace fklatex {

class Document;

struct DocumentTemplate {
    QString id;
    QString name;
    QString description;
    QString category;
    QSizeF pageSize;      // in points
    double marginTop;
    double marginBottom;
    double marginLeft;
    double marginRight;
    int columns;
    double columnGutter;
};

class TemplateManager : public QObject {
    Q_OBJECT

public:
    explicit TemplateManager(QObject* parent = nullptr);
    ~TemplateManager() override = default;

    QList<DocumentTemplate> templates() const { return m_templates; }
    QList<DocumentTemplate> templatesInCategory(const QString& category) const;
    QStringList categories() const;

    DocumentTemplate templateById(const QString& id) const;
    Document* createDocumentFromTemplate(const QString& templateId);

    static TemplateManager* instance();

private:
    void loadBuiltInTemplates();

    QList<DocumentTemplate> m_templates;
    static TemplateManager* s_instance;
};

} // namespace fklatex

#endif // FKLATEX_TEMPLATEMANAGER_H
