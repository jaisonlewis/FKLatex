#ifndef FKLATEX_NEWDOCUMENTDIALOG_H
#define FKLATEX_NEWDOCUMENTDIALOG_H

#include <QDialog>
#include <QListWidget>
#include <QLabel>
#include <QDialogButtonBox>

namespace fklatex {

class TemplateManager;

class NewDocumentDialog : public QDialog {
    Q_OBJECT

public:
    explicit NewDocumentDialog(QWidget* parent = nullptr);
    ~NewDocumentDialog() override = default;

    QString selectedTemplateId() const { return m_selectedTemplateId; }

private slots:
    void onCategoryChanged(int row);
    void onTemplateChanged(QListWidgetItem* current, QListWidgetItem* previous);
    void onTemplateDoubleClicked(QListWidgetItem* item);

private:
    void setupUI();
    void populateCategories();
    void populateTemplates(const QString& category);

    QListWidget* m_categoryList;
    QListWidget* m_templateList;
    QLabel* m_descriptionLabel;
    QLabel* m_previewLabel;
    QDialogButtonBox* m_buttonBox;

    QString m_selectedTemplateId;
};

} // namespace fklatex

#endif // FKLATEX_NEWDOCUMENTDIALOG_H
