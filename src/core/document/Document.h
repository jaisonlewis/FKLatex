#ifndef FKLATEX_DOCUMENT_H
#define FKLATEX_DOCUMENT_H

#include <QObject>
#include <QList>
#include <QSizeF>
#include <QDateTime>
#include <QUndoStack>
#include <memory>
#include "../geometry/Units.h"

namespace fklatex {

class Page;
class Layer;
class MasterPage;

// Document settings structure
struct DocumentSettings {
    // Page size in points
    QSizeF pageSize = QSizeF(595.28, 841.89); // A4

    enum class Orientation { Portrait, Landscape };
    Orientation orientation = Orientation::Portrait;

    // Margins in points
    Margins margins = Margins(72); // 1 inch

    // Columns
    int columnCount = 1;
    double columnGutter = 12.0; // points

    // Bleed
    Margins bleed;

    // Display unit for UI
    Unit displayUnit = Unit::Millimeters;

    // LaTeX document class
    QString documentClass = "article";
    QStringList documentOptions; // e.g., "12pt", "a4paper"

    // Default is A4, but we support common sizes
    static QSizeF pageSizeForName(const QString& name);
    static QString pageSizeName(const QSizeF& size);
};

class Document : public QObject {
    Q_OBJECT

public:
    explicit Document(QObject* parent = nullptr);
    ~Document() override;

    // Metadata
    QString title() const { return m_title; }
    void setTitle(const QString& title);

    QString author() const { return m_author; }
    void setAuthor(const QString& author);

    QDateTime created() const { return m_created; }
    QDateTime modified() const { return m_modified; }

    // Document settings
    const DocumentSettings& settings() const { return m_settings; }
    void setSettings(const DocumentSettings& settings);

    // Page management
    int pageCount() const { return m_pages.size(); }
    Page* page(int index) const;
    int pageIndex(Page* page) const;
    Page* addPage(int insertAt = -1);
    void removePage(int index);
    void removePage(Page* page);
    void movePage(int from, int to);

    // Layer management
    int layerCount() const { return m_layers.size(); }
    Layer* layer(int index) const;
    Layer* layerById(int id) const;
    Layer* layerByName(const QString& name) const;
    Layer* addLayer(const QString& name = QString());
    void removeLayer(Layer* layer);
    void moveLayer(int from, int to);
    Layer* activeLayer() const { return m_activeLayer; }
    void setActiveLayer(Layer* layer);

    // Master pages
    const QList<MasterPage*>& masterPages() const { return m_masterPages; }
    MasterPage* masterPage(const QString& name) const;
    MasterPage* addMasterPage(const QString& name);
    void removeMasterPage(MasterPage* master);
    MasterPage* defaultMasterPage() const;

    // Undo/Redo
    QUndoStack* undoStack() { return &m_undoStack; }
    const QUndoStack* undoStack() const { return &m_undoStack; }

    // Document state
    bool isModified() const { return m_modified > m_lastSaved; }
    void markSaved();

    // Content queries
    bool hasImages() const;
    bool hasLinks() const;
    bool hasTables() const;
    bool hasMath() const;

signals:
    void titleChanged(const QString& title);
    void authorChanged(const QString& author);
    void settingsChanged();
    void pageAdded(int index, Page* page);
    void pageRemoved(int index);
    void pageMoved(int from, int to);
    void layerAdded(Layer* layer);
    void layerRemoved(Layer* layer);
    void layerMoved(int from, int to);
    void activeLayerChanged(Layer* layer);
    void masterPageAdded(MasterPage* master);
    void masterPageRemoved(MasterPage* master);
    void documentModified();

private:
    void updateModified();
    int nextLayerId();

    QString m_title;
    QString m_author;
    QDateTime m_created;
    QDateTime m_modified;
    QDateTime m_lastSaved;

    DocumentSettings m_settings;

    QList<Page*> m_pages;
    QList<Layer*> m_layers;
    QList<MasterPage*> m_masterPages;

    Layer* m_activeLayer = nullptr;
    int m_nextLayerId = 1;

    QUndoStack m_undoStack;
};

} // namespace fklatex

#endif // FKLATEX_DOCUMENT_H
