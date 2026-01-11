#ifndef FKLATEX_LAYERSPANEL_H
#define FKLATEX_LAYERSPANEL_H

#include <QWidget>

class QListWidget;
class QToolButton;

namespace fklatex {

class Document;
class Layer;

class LayersPanel : public QWidget {
    Q_OBJECT

public:
    explicit LayersPanel(QWidget* parent = nullptr);
    ~LayersPanel() override = default;

    void setDocument(Document* doc);

signals:
    void layerSelected(Layer* layer);

private slots:
    void onLayerAdded(Layer* layer);
    void onLayerRemoved(Layer* layer);
    void onSelectionChanged();
    void onAddLayerClicked();
    void onDeleteLayerClicked();

private:
    void updateLayerList();

    Document* m_document = nullptr;
    QListWidget* m_layerList;
    QToolButton* m_addButton;
    QToolButton* m_deleteButton;
};

} // namespace fklatex

#endif // FKLATEX_LAYERSPANEL_H
