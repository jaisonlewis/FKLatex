#ifndef FKLATEX_PAGESPANEL_H
#define FKLATEX_PAGESPANEL_H

#include <QWidget>
#include <QPixmap>

class QListWidget;
class QToolButton;

namespace fklatex {

class Document;
class Page;

class PagesPanel : public QWidget {
    Q_OBJECT

public:
    explicit PagesPanel(QWidget* parent = nullptr);
    ~PagesPanel() override = default;

    void setDocument(Document* doc);

signals:
    void pageSelected(int index);
    void requestAddPage();
    void requestDeletePage(int index);

private slots:
    void onPageAdded(int index);
    void onPageRemoved(int index);
    void onSelectionChanged();
    void onAddPageClicked();
    void onDeletePageClicked();

private:
    void updatePageList();
    QPixmap generateThumbnail(Page* page);

    Document* m_document = nullptr;
    QListWidget* m_pageList;
    QToolButton* m_addButton;
    QToolButton* m_deleteButton;
};

} // namespace fklatex

#endif // FKLATEX_PAGESPANEL_H
