#ifndef FKLATEX_ELEMENTSPANEL_H
#define FKLATEX_ELEMENTSPANEL_H

#include <QWidget>
#include <QListWidget>
#include <QComboBox>

namespace fklatex {

class Document;

// Represents a predesigned LaTeX element that can be inserted
struct DesignElement {
    QString name;
    QString category;
    QString latexCode;      // TikZ or LaTeX code for this element
    QString previewSvg;     // SVG preview (optional)
    QSize defaultSize;      // Default size in points
};

class ElementsPanel : public QWidget {
    Q_OBJECT

public:
    explicit ElementsPanel(QWidget* parent = nullptr);
    ~ElementsPanel() override = default;

    void setDocument(Document* doc);

signals:
    void elementSelected(const DesignElement& element);
    void insertElementRequested(const DesignElement& element);

private slots:
    void onCategoryChanged(int index);
    void onElementDoubleClicked(QListWidgetItem* item);
    void onElementClicked(QListWidgetItem* item);

private:
    void setupElements();
    void populateList(const QString& category);
    QPixmap createPreview(const DesignElement& element);

    Document* m_document = nullptr;
    QComboBox* m_categoryCombo;
    QListWidget* m_elementsList;
    QList<DesignElement> m_elements;
};

} // namespace fklatex

#endif // FKLATEX_ELEMENTSPANEL_H
