#ifndef FKLATEX_PAGEITEM_H
#define FKLATEX_PAGEITEM_H

#include <QGraphicsRectItem>

namespace fklatex {

class Page;

class PageItem : public QGraphicsRectItem {
public:
    explicit PageItem(Page* page, QGraphicsItem* parent = nullptr);
    ~PageItem() override = default;

    Page* page() const { return m_page; }

    // Display options
    bool showMargins() const { return m_showMargins; }
    void setShowMargins(bool show);

    bool showBaseline() const { return m_showBaseline; }
    void setShowBaseline(bool show);

    // Update from page
    void updateFromPage();

    // Type identifier
    enum { Type = UserType + 1 };
    int type() const override { return Type; }

protected:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;

private:
    void drawMargins(QPainter* painter);
    void drawColumns(QPainter* painter);
    void drawBaseline(QPainter* painter);

    Page* m_page;
    bool m_showMargins = true;
    bool m_showBaseline = false;
};

} // namespace fklatex

#endif // FKLATEX_PAGEITEM_H
