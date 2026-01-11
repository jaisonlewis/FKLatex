#include "LayersPanel.h"
#include "../../core/document/Document.h"
#include "../../core/document/Layer.h"
#include <QListWidget>
#include <QToolButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

namespace fklatex {

LayersPanel::LayersPanel(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);

    m_layerList = new QListWidget(this);
    layout->addWidget(m_layerList);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(4);

    m_addButton = new QToolButton(this);
    m_addButton->setText("+");
    m_addButton->setToolTip(tr("Add Layer"));
    buttonLayout->addWidget(m_addButton);

    m_deleteButton = new QToolButton(this);
    m_deleteButton->setText("-");
    m_deleteButton->setToolTip(tr("Delete Layer"));
    buttonLayout->addWidget(m_deleteButton);

    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);

    connect(m_layerList, &QListWidget::currentRowChanged,
            this, &LayersPanel::onSelectionChanged);
    connect(m_addButton, &QToolButton::clicked,
            this, &LayersPanel::onAddLayerClicked);
    connect(m_deleteButton, &QToolButton::clicked,
            this, &LayersPanel::onDeleteLayerClicked);
}

void LayersPanel::setDocument(Document* doc) {
    if (m_document) {
        disconnect(m_document, nullptr, this, nullptr);
    }

    m_document = doc;

    if (m_document) {
        connect(m_document, &Document::layerAdded, this, &LayersPanel::onLayerAdded);
        connect(m_document, &Document::layerRemoved, this, &LayersPanel::onLayerRemoved);
    }

    updateLayerList();
}

void LayersPanel::updateLayerList() {
    m_layerList->clear();

    if (!m_document) return;

    for (int i = m_document->layerCount() - 1; i >= 0; --i) {
        Layer* layer = m_document->layer(i);
        QListWidgetItem* item = new QListWidgetItem(layer->name());
        item->setData(Qt::UserRole, QVariant::fromValue(static_cast<void*>(layer)));

        // Visual indicator
        if (!layer->isVisible()) {
            item->setForeground(Qt::gray);
        }
        if (layer->isLocked()) {
            item->setIcon(QIcon::fromTheme("object-locked"));
        }

        m_layerList->addItem(item);
    }

    // Select active layer
    if (m_document->activeLayer()) {
        for (int i = 0; i < m_layerList->count(); ++i) {
            Layer* layer = static_cast<Layer*>(
                m_layerList->item(i)->data(Qt::UserRole).value<void*>());
            if (layer == m_document->activeLayer()) {
                m_layerList->setCurrentRow(i);
                break;
            }
        }
    }

    m_deleteButton->setEnabled(m_document->layerCount() > 1);
}

void LayersPanel::onLayerAdded(Layer* layer) {
    Q_UNUSED(layer)
    updateLayerList();
}

void LayersPanel::onLayerRemoved(Layer* layer) {
    Q_UNUSED(layer)
    updateLayerList();
}

void LayersPanel::onSelectionChanged() {
    int row = m_layerList->currentRow();
    if (row >= 0 && m_document) {
        QListWidgetItem* item = m_layerList->item(row);
        Layer* layer = static_cast<Layer*>(item->data(Qt::UserRole).value<void*>());
        m_document->setActiveLayer(layer);
        emit layerSelected(layer);
    }
}

void LayersPanel::onAddLayerClicked() {
    if (m_document) {
        m_document->addLayer();
    }
}

void LayersPanel::onDeleteLayerClicked() {
    if (!m_document || m_document->layerCount() <= 1) return;

    Layer* active = m_document->activeLayer();
    if (active) {
        m_document->removeLayer(active);
    }
}

} // namespace fklatex
