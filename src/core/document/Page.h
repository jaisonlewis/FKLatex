#ifndef FKLATEX_PAGE_H
#define FKLATEX_PAGE_H

#include <QObject>
#include <QList>
#include <QSizeF>
#include <optional>
#include "../geometry/Units.h"

namespace fklatex {

class Document;
class Frame;
class Layer;
class MasterPage;

class Page : public QObject {
    Q_OBJECT

public:
    explicit Page(Document* document = nullptr);
    ~Page() override;

    Document* document() const { return m_document; }

    int pageNumber() const;

    // Master page
    MasterPage* masterPage() const { return m_masterPage; }
    void setMasterPage(MasterPage* master);

    // Frames on this page
    const QList<Frame*>& frames() const { return m_frames; }
    QList<Frame*> framesOnLayer(Layer* layer) const;
    Frame* frameAt(const QPointF& point) const;
    Frame* frameById(const QString& id) const;

    // Frame management
    void addFrame(Frame* frame);
    void removeFrame(Frame* frame);
    void moveFrameToFront(Frame* frame);
    void moveFrameToBack(Frame* frame);
    void moveFrameForward(Frame* frame);
    void moveFrameBackward(Frame* frame);

    // Page-specific overrides (nullopt = use document settings)
    std::optional<QSizeF> pageSizeOverride() const { return m_pageSizeOverride; }
    void setPageSizeOverride(std::optional<QSizeF> size);

    std::optional<Margins> marginsOverride() const { return m_marginsOverride; }
    void setMarginsOverride(std::optional<Margins> margins);

    // Effective values (considering overrides)
    QSizeF pageSize() const;
    Margins margins() const;

signals:
    void frameAdded(Frame* frame);
    void frameRemoved(Frame* frame);
    void frameOrderChanged();
    void masterPageChanged();
    void pageSizeChanged();
    void marginsChanged();

private:
    Document* m_document = nullptr;
    MasterPage* m_masterPage = nullptr;
    QList<Frame*> m_frames;
    std::optional<QSizeF> m_pageSizeOverride;
    std::optional<Margins> m_marginsOverride;
};

} // namespace fklatex

#endif // FKLATEX_PAGE_H
