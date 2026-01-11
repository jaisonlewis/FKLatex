#ifndef FKLATEX_LAYER_H
#define FKLATEX_LAYER_H

#include <QObject>
#include <QString>
#include <QColor>

namespace fklatex {

class Document;

class Layer : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString name READ name WRITE setName NOTIFY nameChanged)
    Q_PROPERTY(bool visible READ isVisible WRITE setVisible NOTIFY visibleChanged)
    Q_PROPERTY(bool locked READ isLocked WRITE setLocked NOTIFY lockedChanged)
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)

public:
    explicit Layer(const QString& name = QString(), QObject* parent = nullptr);
    ~Layer() override = default;

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    QString name() const { return m_name; }
    void setName(const QString& name);

    bool isVisible() const { return m_visible; }
    void setVisible(bool visible);

    bool isLocked() const { return m_locked; }
    void setLocked(bool locked);

    bool isPrintable() const { return m_printable; }
    void setPrintable(bool printable);

    // Layer color (for UI indicator)
    QColor color() const { return m_color; }
    void setColor(const QColor& color);

    // Z-order (higher = on top)
    int zOrder() const { return m_zOrder; }
    void setZOrder(int order);

signals:
    void nameChanged(const QString& name);
    void visibleChanged(bool visible);
    void lockedChanged(bool locked);
    void colorChanged(const QColor& color);
    void zOrderChanged(int order);

private:
    int m_id = 0;
    QString m_name;
    bool m_visible = true;
    bool m_locked = false;
    bool m_printable = true;
    QColor m_color = Qt::blue;
    int m_zOrder = 0;
};

} // namespace fklatex

#endif // FKLATEX_LAYER_H
