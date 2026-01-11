#include "NewDocumentDialog.h"
#include "../../templates/TemplateManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QPainter>

namespace fklatex {

NewDocumentDialog::NewDocumentDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("New Document"));
    setMinimumSize(600, 400);
    setupUI();
    populateCategories();
}

void NewDocumentDialog::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    QHBoxLayout* contentLayout = new QHBoxLayout();

    // Category list
    QGroupBox* categoryGroup = new QGroupBox(tr("Category"), this);
    QVBoxLayout* categoryLayout = new QVBoxLayout(categoryGroup);
    m_categoryList = new QListWidget(this);
    m_categoryList->setMaximumWidth(150);
    categoryLayout->addWidget(m_categoryList);
    contentLayout->addWidget(categoryGroup);

    // Template list
    QGroupBox* templateGroup = new QGroupBox(tr("Templates"), this);
    QVBoxLayout* templateLayout = new QVBoxLayout(templateGroup);
    m_templateList = new QListWidget(this);
    templateLayout->addWidget(m_templateList);
    contentLayout->addWidget(templateGroup);

    // Preview/Description
    QGroupBox* previewGroup = new QGroupBox(tr("Preview"), this);
    QVBoxLayout* previewLayout = new QVBoxLayout(previewGroup);
    m_previewLabel = new QLabel(this);
    m_previewLabel->setMinimumSize(150, 200);
    m_previewLabel->setAlignment(Qt::AlignCenter);
    m_previewLabel->setStyleSheet("background-color: white; border: 1px solid #ccc;");
    previewLayout->addWidget(m_previewLabel);
    m_descriptionLabel = new QLabel(this);
    m_descriptionLabel->setWordWrap(true);
    previewLayout->addWidget(m_descriptionLabel);
    previewGroup->setMaximumWidth(200);
    contentLayout->addWidget(previewGroup);

    mainLayout->addLayout(contentLayout);

    // Buttons
    m_buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    m_buttonBox->button(QDialogButtonBox::Ok)->setText(tr("Create"));
    m_buttonBox->button(QDialogButtonBox::Ok)->setEnabled(false);
    mainLayout->addWidget(m_buttonBox);

    connect(m_categoryList, &QListWidget::currentRowChanged,
            this, &NewDocumentDialog::onCategoryChanged);
    connect(m_templateList, &QListWidget::currentItemChanged,
            this, &NewDocumentDialog::onTemplateChanged);
    connect(m_templateList, &QListWidget::itemDoubleClicked,
            this, &NewDocumentDialog::onTemplateDoubleClicked);
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void NewDocumentDialog::populateCategories() {
    TemplateManager* mgr = TemplateManager::instance();
    if (!mgr) return;

    m_categoryList->clear();
    for (const QString& cat : mgr->categories()) {
        m_categoryList->addItem(cat);
    }

    if (m_categoryList->count() > 0) {
        m_categoryList->setCurrentRow(0);
    }
}

void NewDocumentDialog::populateTemplates(const QString& category) {
    TemplateManager* mgr = TemplateManager::instance();
    if (!mgr) return;

    m_templateList->clear();
    for (const auto& tmpl : mgr->templatesInCategory(category)) {
        QListWidgetItem* item = new QListWidgetItem(tmpl.name);
        item->setData(Qt::UserRole, tmpl.id);
        m_templateList->addItem(item);
    }

    if (m_templateList->count() > 0) {
        m_templateList->setCurrentRow(0);
    }
}

void NewDocumentDialog::onCategoryChanged(int row) {
    if (row < 0) return;
    QString category = m_categoryList->item(row)->text();
    populateTemplates(category);
}

void NewDocumentDialog::onTemplateChanged(QListWidgetItem* current, QListWidgetItem* previous) {
    Q_UNUSED(previous)

    if (!current) {
        m_selectedTemplateId.clear();
        m_descriptionLabel->clear();
        m_buttonBox->button(QDialogButtonBox::Ok)->setEnabled(false);
        return;
    }

    m_selectedTemplateId = current->data(Qt::UserRole).toString();

    TemplateManager* mgr = TemplateManager::instance();
    if (mgr) {
        DocumentTemplate tmpl = mgr->templateById(m_selectedTemplateId);
        m_descriptionLabel->setText(tmpl.description);

        // Draw simple preview
        QPixmap preview(140, 180);
        preview.fill(Qt::white);
        QPainter painter(&preview);
        painter.setPen(QPen(Qt::gray, 1));
        painter.drawRect(0, 0, 139, 179);

        // Draw page proportions
        double aspect = tmpl.pageSize.width() / tmpl.pageSize.height();
        int previewW, previewH;
        if (aspect > 1) {
            previewW = 120;
            previewH = static_cast<int>(120 / aspect);
        } else {
            previewH = 160;
            previewW = static_cast<int>(160 * aspect);
        }
        int x = (140 - previewW) / 2;
        int y = (180 - previewH) / 2;

        painter.setBrush(QColor(240, 240, 255));
        painter.drawRect(x, y, previewW, previewH);

        // Draw margin area
        double marginScale = previewW / tmpl.pageSize.width();
        int ml = static_cast<int>(tmpl.marginLeft * marginScale);
        int mr = static_cast<int>(tmpl.marginRight * marginScale);
        int mt = static_cast<int>(tmpl.marginTop * marginScale);
        int mb = static_cast<int>(tmpl.marginBottom * marginScale);

        painter.setPen(QPen(Qt::blue, 1, Qt::DotLine));
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(x + ml, y + mt, previewW - ml - mr, previewH - mt - mb);

        // Draw columns
        if (tmpl.columns > 1) {
            int contentW = previewW - ml - mr;
            int gutterW = static_cast<int>(tmpl.columnGutter * marginScale);
            int colW = (contentW - gutterW * (tmpl.columns - 1)) / tmpl.columns;

            for (int i = 0; i < tmpl.columns; ++i) {
                int colX = x + ml + i * (colW + gutterW);
                painter.drawRect(colX, y + mt, colW, previewH - mt - mb);
            }
        }

        m_previewLabel->setPixmap(preview);
    }

    m_buttonBox->button(QDialogButtonBox::Ok)->setEnabled(true);
}

void NewDocumentDialog::onTemplateDoubleClicked(QListWidgetItem* item) {
    if (item) {
        accept();
    }
}

} // namespace fklatex
