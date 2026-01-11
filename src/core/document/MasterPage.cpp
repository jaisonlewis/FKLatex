#include "MasterPage.h"
#include "../frames/Frame.h"

namespace fklatex {

MasterPage::MasterPage(const QString& name, QObject* parent)
    : QObject(parent)
    , m_name(name.isEmpty() ? tr("Master Page") : name)
    , m_prefix("A")
{
}

MasterPage::~MasterPage() {
    qDeleteAll(m_frames);
}

void MasterPage::setName(const QString& name) {
    if (m_name != name) {
        m_name = name;
        emit nameChanged(m_name);
    }
}

void MasterPage::setPrefix(const QString& prefix) {
    if (m_prefix != prefix) {
        m_prefix = prefix;
        emit prefixChanged(m_prefix);
    }
}

void MasterPage::addFrame(Frame* frame) {
    if (!frame || m_frames.contains(frame)) {
        return;
    }
    frame->setParent(this);
    m_frames.append(frame);
    emit frameAdded(frame);
}

void MasterPage::removeFrame(Frame* frame) {
    if (m_frames.removeOne(frame)) {
        frame->setParent(nullptr);
        emit frameRemoved(frame);
    }
}

void MasterPage::setBasedOn(MasterPage* master) {
    m_basedOn = master;
}

} // namespace fklatex
