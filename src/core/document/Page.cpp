#include "Page.h"
#include "Document.h"
#include "Layer.h"
#include "MasterPage.h"
#include "../frames/Frame.h"

namespace fklatex {

Page::Page(Document* document)
    : QObject(document)
    , m_document(document)
{
}

Page::~Page() {
    qDeleteAll(m_frames);
}

int Page::pageNumber() const {
    if (m_document) {
        return m_document->pageIndex(const_cast<Page*>(this)) + 1;
    }
    return 0;
}

void Page::setMasterPage(MasterPage* master) {
    if (m_masterPage != master) {
        m_masterPage = master;
        emit masterPageChanged();
    }
}

QList<Frame*> Page::framesOnLayer(Layer* layer) const {
    QList<Frame*> result;
    for (Frame* frame : m_frames) {
        if (frame->layer() == layer) {
            result.append(frame);
        }
    }
    return result;
}

Frame* Page::frameAt(const QPointF& point) const {
    // Iterate in reverse to find topmost frame first
    for (int i = m_frames.size() - 1; i >= 0; --i) {
        Frame* frame = m_frames.at(i);
        if (frame->isVisible() && frame->geometry().contains(point)) {
            return frame;
        }
    }
    return nullptr;
}

Frame* Page::frameById(const QString& id) const {
    for (Frame* frame : m_frames) {
        if (frame->id() == id) {
            return frame;
        }
    }
    return nullptr;
}

void Page::addFrame(Frame* frame) {
    if (!frame || m_frames.contains(frame)) {
        return;
    }
    frame->setParent(this);
    m_frames.append(frame);

    // Connect frame signals to document modification
    if (m_document) {
        connect(frame, &Frame::contentChanged, m_document, &Document::documentModified);
        connect(frame, &Frame::geometryChanged, m_document, &Document::documentModified);
    }

    emit frameAdded(frame);

    // Notify document of modification
    if (m_document) {
        emit m_document->documentModified();
    }
}

void Page::removeFrame(Frame* frame) {
    if (m_frames.removeOne(frame)) {
        frame->setParent(nullptr);
        emit frameRemoved(frame);

        // Notify document of modification
        if (m_document) {
            emit m_document->documentModified();
        }

        delete frame;
    }
}

void Page::moveFrameToFront(Frame* frame) {
    int index = m_frames.indexOf(frame);
    if (index >= 0 && index < m_frames.size() - 1) {
        m_frames.move(index, m_frames.size() - 1);
        emit frameOrderChanged();
    }
}

void Page::moveFrameToBack(Frame* frame) {
    int index = m_frames.indexOf(frame);
    if (index > 0) {
        m_frames.move(index, 0);
        emit frameOrderChanged();
    }
}

void Page::moveFrameForward(Frame* frame) {
    int index = m_frames.indexOf(frame);
    if (index >= 0 && index < m_frames.size() - 1) {
        m_frames.swapItemsAt(index, index + 1);
        emit frameOrderChanged();
    }
}

void Page::moveFrameBackward(Frame* frame) {
    int index = m_frames.indexOf(frame);
    if (index > 0) {
        m_frames.swapItemsAt(index, index - 1);
        emit frameOrderChanged();
    }
}

void Page::setPageSizeOverride(std::optional<QSizeF> size) {
    m_pageSizeOverride = size;
    emit pageSizeChanged();
}

void Page::setMarginsOverride(std::optional<Margins> margins) {
    m_marginsOverride = margins;
    emit marginsChanged();
}

QSizeF Page::pageSize() const {
    if (m_pageSizeOverride.has_value()) {
        return m_pageSizeOverride.value();
    }
    if (m_document) {
        return m_document->settings().pageSize;
    }
    // Default A4 in points
    return QSizeF(595.28, 841.89);
}

Margins Page::margins() const {
    if (m_marginsOverride.has_value()) {
        return m_marginsOverride.value();
    }
    if (m_document) {
        return m_document->settings().margins;
    }
    return Margins(72); // 1 inch default
}

} // namespace fklatex
