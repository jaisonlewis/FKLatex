#include "Document.h"
#include "Page.h"
#include "Layer.h"
#include "MasterPage.h"
#include "../frames/Frame.h"
#include "../frames/ImageFrame.h"

namespace fklatex {

// Standard page sizes in points (1/72 inch)
QSizeF DocumentSettings::pageSizeForName(const QString& name) {
    static const QMap<QString, QSizeF> sizes = {
        {"A4", QSizeF(595.28, 841.89)},
        {"A3", QSizeF(841.89, 1190.55)},
        {"A5", QSizeF(419.53, 595.28)},
        {"Letter", QSizeF(612, 792)},
        {"Legal", QSizeF(612, 1008)},
        {"Tabloid", QSizeF(792, 1224)},
        {"B5", QSizeF(498.9, 708.66)},
    };
    return sizes.value(name, QSizeF(595.28, 841.89));
}

QString DocumentSettings::pageSizeName(const QSizeF& size) {
    static const QMap<QString, QSizeF> sizes = {
        {"A4", QSizeF(595.28, 841.89)},
        {"A3", QSizeF(841.89, 1190.55)},
        {"A5", QSizeF(419.53, 595.28)},
        {"Letter", QSizeF(612, 792)},
        {"Legal", QSizeF(612, 1008)},
        {"Tabloid", QSizeF(792, 1224)},
        {"B5", QSizeF(498.9, 708.66)},
    };

    for (auto it = sizes.begin(); it != sizes.end(); ++it) {
        if (qAbs(it.value().width() - size.width()) < 1 &&
            qAbs(it.value().height() - size.height()) < 1) {
            return it.key();
        }
    }
    return "Custom";
}

Document::Document(QObject* parent)
    : QObject(parent)
    , m_created(QDateTime::currentDateTime())
    , m_modified(m_created)
{
    // Create default layer
    Layer* defaultLayer = new Layer(tr("Layer 1"), this);
    defaultLayer->setId(nextLayerId());
    m_layers.append(defaultLayer);
    m_activeLayer = defaultLayer;

    // Create default master page
    MasterPage* defaultMaster = new MasterPage(tr("Default"), this);
    defaultMaster->setPrefix("A");
    m_masterPages.append(defaultMaster);

    // Create first page
    addPage();
}

Document::~Document() {
    qDeleteAll(m_pages);
    qDeleteAll(m_layers);
    qDeleteAll(m_masterPages);
}

void Document::setTitle(const QString& title) {
    if (m_title != title) {
        m_title = title;
        updateModified();
        emit titleChanged(m_title);
    }
}

void Document::setAuthor(const QString& author) {
    if (m_author != author) {
        m_author = author;
        updateModified();
        emit authorChanged(m_author);
    }
}

void Document::setSettings(const DocumentSettings& settings) {
    m_settings = settings;
    updateModified();
    emit settingsChanged();
}

Page* Document::page(int index) const {
    if (index >= 0 && index < m_pages.size()) {
        return m_pages.at(index);
    }
    return nullptr;
}

int Document::pageIndex(Page* page) const {
    return m_pages.indexOf(page);
}

Page* Document::addPage(int insertAt) {
    Page* newPage = new Page(this);

    // Apply default master page
    if (!m_masterPages.isEmpty()) {
        newPage->setMasterPage(m_masterPages.first());
    }

    if (insertAt < 0 || insertAt >= m_pages.size()) {
        insertAt = m_pages.size();
        m_pages.append(newPage);
    } else {
        m_pages.insert(insertAt, newPage);
    }

    updateModified();
    emit pageAdded(insertAt, newPage);
    return newPage;
}

void Document::removePage(int index) {
    if (index >= 0 && index < m_pages.size()) {
        Page* page = m_pages.takeAt(index);
        delete page;
        updateModified();
        emit pageRemoved(index);
    }
}

void Document::removePage(Page* page) {
    int index = m_pages.indexOf(page);
    if (index >= 0) {
        removePage(index);
    }
}

void Document::movePage(int from, int to) {
    if (from >= 0 && from < m_pages.size() &&
        to >= 0 && to < m_pages.size() && from != to) {
        m_pages.move(from, to);
        updateModified();
        emit pageMoved(from, to);
    }
}

Layer* Document::layer(int index) const {
    if (index >= 0 && index < m_layers.size()) {
        return m_layers.at(index);
    }
    return nullptr;
}

Layer* Document::layerById(int id) const {
    for (Layer* layer : m_layers) {
        if (layer->id() == id) {
            return layer;
        }
    }
    return nullptr;
}

Layer* Document::layerByName(const QString& name) const {
    for (Layer* layer : m_layers) {
        if (layer->name() == name) {
            return layer;
        }
    }
    return nullptr;
}

Layer* Document::addLayer(const QString& name) {
    Layer* layer = new Layer(name.isEmpty() ? tr("Layer %1").arg(m_layers.size() + 1) : name, this);
    layer->setId(nextLayerId());
    layer->setZOrder(m_layers.size());
    m_layers.append(layer);
    updateModified();
    emit layerAdded(layer);
    return layer;
}

void Document::removeLayer(Layer* layer) {
    if (m_layers.size() <= 1) {
        return; // Keep at least one layer
    }

    int index = m_layers.indexOf(layer);
    if (index >= 0) {
        m_layers.removeAt(index);

        // Update active layer if needed
        if (m_activeLayer == layer) {
            m_activeLayer = m_layers.isEmpty() ? nullptr : m_layers.first();
            emit activeLayerChanged(m_activeLayer);
        }

        delete layer;
        updateModified();
        emit layerRemoved(layer);
    }
}

void Document::moveLayer(int from, int to) {
    if (from >= 0 && from < m_layers.size() &&
        to >= 0 && to < m_layers.size() && from != to) {
        m_layers.move(from, to);

        // Update z-orders
        for (int i = 0; i < m_layers.size(); ++i) {
            m_layers[i]->setZOrder(i);
        }

        updateModified();
        emit layerMoved(from, to);
    }
}

void Document::setActiveLayer(Layer* layer) {
    if (m_activeLayer != layer && m_layers.contains(layer)) {
        m_activeLayer = layer;
        emit activeLayerChanged(m_activeLayer);
    }
}

MasterPage* Document::masterPage(const QString& name) const {
    for (MasterPage* master : m_masterPages) {
        if (master->name() == name) {
            return master;
        }
    }
    return nullptr;
}

MasterPage* Document::addMasterPage(const QString& name) {
    MasterPage* master = new MasterPage(name, this);

    // Generate prefix
    static const char prefixes[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int index = m_masterPages.size();
    if (index < 26) {
        master->setPrefix(QString(prefixes[index]));
    } else {
        master->setPrefix(QString::number(index + 1));
    }

    m_masterPages.append(master);
    updateModified();
    emit masterPageAdded(master);
    return master;
}

void Document::removeMasterPage(MasterPage* master) {
    if (m_masterPages.size() <= 1) {
        return; // Keep at least one master page
    }

    int index = m_masterPages.indexOf(master);
    if (index >= 0) {
        // Update pages using this master
        MasterPage* replacement = m_masterPages.first();
        if (replacement == master && m_masterPages.size() > 1) {
            replacement = m_masterPages.at(1);
        }

        for (Page* page : m_pages) {
            if (page->masterPage() == master) {
                page->setMasterPage(replacement);
            }
        }

        m_masterPages.removeAt(index);
        delete master;
        updateModified();
        emit masterPageRemoved(master);
    }
}

MasterPage* Document::defaultMasterPage() const {
    return m_masterPages.isEmpty() ? nullptr : m_masterPages.first();
}

void Document::markSaved() {
    m_lastSaved = QDateTime::currentDateTime();
}

void Document::updateModified() {
    m_modified = QDateTime::currentDateTime();
    emit documentModified();
}

int Document::nextLayerId() {
    return m_nextLayerId++;
}

bool Document::hasImages() const {
    for (int i = 0; i < pageCount(); ++i) {
        Page* p = page(i);
        if (p) {
            for (Frame* frame : p->frames()) {
                if (frame->type() == Frame::Type::Image) {
                    ImageFrame* imgFrame = static_cast<ImageFrame*>(frame);
                    if (imgFrame->hasImage()) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool Document::hasLinks() const {
    // Links/hyperlinks are not yet implemented
    return false;
}

bool Document::hasTables() const {
    // Tables are not yet implemented
    return false;
}

bool Document::hasMath() const {
    // Math content detection not yet implemented
    return false;
}

} // namespace fklatex
