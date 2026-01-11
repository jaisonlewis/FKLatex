#ifndef FKLATEX_MASTERPAGE_H
#define FKLATEX_MASTERPAGE_H

#include <QObject>
#include <QList>
#include <QString>

namespace fklatex {

class Document;
class Frame;

class MasterPage : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)

public:
    explicit MasterPage(const QString& name = QString(), QObject* parent = nullptr);
    ~MasterPage() override;

    QString name() const { return m_name; }
    void setName(const QString& name);

    // Prefix shown on page panel (e.g., "A", "B")
    QString prefix() const { return m_prefix; }
    void setPrefix(const QString& prefix);

    // Master page frames (templates applied to all pages using this master)
    const QList<Frame*>& frames() const { return m_frames; }
    void addFrame(Frame* frame);
    void removeFrame(Frame* frame);

    // Based on another master page (inheritance)
    MasterPage* basedOn() const { return m_basedOn; }
    void setBasedOn(MasterPage* master);

signals:
    void nameChanged(const QString& name);
    void prefixChanged(const QString& prefix);
    void frameAdded(Frame* frame);
    void frameRemoved(Frame* frame);

private:
    QString m_name;
    QString m_prefix;
    QList<Frame*> m_frames;
    MasterPage* m_basedOn = nullptr;
};

} // namespace fklatex

#endif // FKLATEX_MASTERPAGE_H
