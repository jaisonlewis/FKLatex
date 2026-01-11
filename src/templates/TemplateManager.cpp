#include "TemplateManager.h"
#include "../core/document/Document.h"

namespace fklatex {

TemplateManager* TemplateManager::s_instance = nullptr;

TemplateManager::TemplateManager(QObject* parent)
    : QObject(parent)
{
    s_instance = this;
    loadBuiltInTemplates();
}

TemplateManager* TemplateManager::instance() {
    return s_instance;
}

void TemplateManager::loadBuiltInTemplates() {
    // A4 Portrait (210mm x 297mm = 595.28pt x 841.89pt)
    m_templates.append({
        "a4-portrait",
        tr("A4 Portrait"),
        tr("Standard A4 page in portrait orientation"),
        tr("Standard"),
        QSizeF(595.28, 841.89),
        72, 72, 72, 72,  // 1 inch margins
        1, 0
    });

    // A4 Landscape
    m_templates.append({
        "a4-landscape",
        tr("A4 Landscape"),
        tr("Standard A4 page in landscape orientation"),
        tr("Standard"),
        QSizeF(841.89, 595.28),
        72, 72, 72, 72,
        1, 0
    });

    // US Letter Portrait (8.5" x 11" = 612pt x 792pt)
    m_templates.append({
        "letter-portrait",
        tr("US Letter Portrait"),
        tr("Standard US Letter page in portrait orientation"),
        tr("Standard"),
        QSizeF(612, 792),
        72, 72, 72, 72,
        1, 0
    });

    // US Letter Landscape
    m_templates.append({
        "letter-landscape",
        tr("US Letter Landscape"),
        tr("Standard US Letter page in landscape orientation"),
        tr("Standard"),
        QSizeF(792, 612),
        72, 72, 72, 72,
        1, 0
    });

    // A3 Portrait (297mm x 420mm = 841.89pt x 1190.55pt)
    m_templates.append({
        "a3-portrait",
        tr("A3 Portrait"),
        tr("A3 page in portrait orientation"),
        tr("Standard"),
        QSizeF(841.89, 1190.55),
        72, 72, 72, 72,
        1, 0
    });

    // A3 Landscape
    m_templates.append({
        "a3-landscape",
        tr("A3 Landscape"),
        tr("A3 page in landscape orientation"),
        tr("Standard"),
        QSizeF(1190.55, 841.89),
        72, 72, 72, 72,
        1, 0
    });

    // A5 Portrait (148mm x 210mm = 419.53pt x 595.28pt)
    m_templates.append({
        "a5-portrait",
        tr("A5 Portrait"),
        tr("A5 page in portrait orientation"),
        tr("Standard"),
        QSizeF(419.53, 595.28),
        54, 54, 54, 54,
        1, 0
    });

    // A5 Landscape
    m_templates.append({
        "a5-landscape",
        tr("A5 Landscape"),
        tr("A5 page in landscape orientation"),
        tr("Standard"),
        QSizeF(595.28, 419.53),
        54, 54, 54, 54,
        1, 0
    });

    // Legal Portrait (8.5" x 14" = 612pt x 1008pt)
    m_templates.append({
        "legal-portrait",
        tr("US Legal Portrait"),
        tr("US Legal page in portrait orientation"),
        tr("Standard"),
        QSizeF(612, 1008),
        72, 72, 72, 72,
        1, 0
    });

    // Tabloid (11" x 17" = 792pt x 1224pt)
    m_templates.append({
        "tabloid",
        tr("Tabloid (11x17)"),
        tr("Tabloid/Ledger size (11\" x 17\")"),
        tr("Standard"),
        QSizeF(792, 1224),
        72, 72, 72, 72,
        1, 0
    });

    // Two Column Article
    m_templates.append({
        "two-column-article",
        tr("Two Column Article"),
        tr("A4 document with two columns, suitable for academic papers"),
        tr("Academic"),
        QSizeF(595.28, 841.89),
        72, 72, 72, 72,
        2, 18  // 18pt gutter
    });

    // Newsletter
    m_templates.append({
        "newsletter",
        tr("Newsletter"),
        tr("US Letter with three columns for newsletters"),
        tr("Publication"),
        QSizeF(612, 792),
        54, 54, 54, 54,  // Smaller margins
        3, 14
    });

    // Presentation (16:9)
    m_templates.append({
        "presentation-16-9",
        tr("Presentation (16:9)"),
        tr("Widescreen presentation slide"),
        tr("Presentation"),
        QSizeF(720, 405),  // 10" x 5.625" at 72dpi
        36, 36, 36, 36,
        1, 0
    });

    // Presentation (4:3)
    m_templates.append({
        "presentation-4-3",
        tr("Presentation (4:3)"),
        tr("Standard presentation slide"),
        tr("Presentation"),
        QSizeF(720, 540),  // 10" x 7.5" at 72dpi
        36, 36, 36, 36,
        1, 0
    });

    // Poster A3
    m_templates.append({
        "poster-a3",
        tr("Poster A3"),
        tr("A3 poster format"),
        tr("Poster"),
        QSizeF(841.89, 1190.55),  // A3
        72, 72, 72, 72,
        1, 0
    });

    // Business Card
    m_templates.append({
        "business-card",
        tr("Business Card"),
        tr("Standard business card (3.5\" x 2\")"),
        tr("Cards"),
        QSizeF(252, 144),  // 3.5" x 2" at 72dpi
        18, 18, 18, 18,
        1, 0
    });
}

QList<DocumentTemplate> TemplateManager::templatesInCategory(const QString& category) const {
    QList<DocumentTemplate> result;
    for (const auto& tmpl : m_templates) {
        if (tmpl.category == category) {
            result.append(tmpl);
        }
    }
    return result;
}

QStringList TemplateManager::categories() const {
    QStringList cats;
    for (const auto& tmpl : m_templates) {
        if (!cats.contains(tmpl.category)) {
            cats.append(tmpl.category);
        }
    }
    return cats;
}

DocumentTemplate TemplateManager::templateById(const QString& id) const {
    for (const auto& tmpl : m_templates) {
        if (tmpl.id == id) {
            return tmpl;
        }
    }
    return DocumentTemplate();
}

Document* TemplateManager::createDocumentFromTemplate(const QString& templateId) {
    DocumentTemplate tmpl = templateById(templateId);
    if (tmpl.id.isEmpty()) {
        return nullptr;
    }

    Document* doc = new Document();

    DocumentSettings settings = doc->settings();
    settings.pageSize = tmpl.pageSize;
    settings.margins = Margins(tmpl.marginTop, tmpl.marginBottom,
                                tmpl.marginLeft, tmpl.marginRight);
    doc->setSettings(settings);

    return doc;
}

} // namespace fklatex
