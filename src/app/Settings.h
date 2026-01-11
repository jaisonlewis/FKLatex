#ifndef FKLATEX_SETTINGS_H
#define FKLATEX_SETTINGS_H

#include <QObject>
#include <QSettings>
#include <QSizeF>
#include "../core/geometry/Units.h"

namespace fklatex {

class Settings : public QObject {
    Q_OBJECT

public:
    explicit Settings(QObject* parent = nullptr);
    ~Settings() override = default;

    // Window state
    QByteArray mainWindowGeometry() const;
    void setMainWindowGeometry(const QByteArray& geometry);

    QByteArray mainWindowState() const;
    void setMainWindowState(const QByteArray& state);

    // Document defaults
    Unit defaultUnit() const;
    void setDefaultUnit(Unit unit);

    QSizeF defaultPageSize() const;
    void setDefaultPageSize(const QSizeF& size);

    Margins defaultMargins() const;
    void setDefaultMargins(const Margins& margins);

    // View settings
    bool showGuides() const;
    void setShowGuides(bool show);

    bool showMargins() const;
    void setShowMargins(bool show);

    bool snapToGuides() const;
    void setSnapToGuides(bool snap);

    bool snapToGrid() const;
    void setSnapToGrid(bool snap);

    double gridSize() const;
    void setGridSize(double size);

    // TeX settings
    QString texDistributionPath() const;
    void setTexDistributionPath(const QString& path);

    // Recent files
    QStringList recentFiles() const;
    void addRecentFile(const QString& path);
    void clearRecentFiles();

    static constexpr int MaxRecentFiles = 10;

signals:
    void settingsChanged();

private:
    QSettings m_settings;
};

} // namespace fklatex

#endif // FKLATEX_SETTINGS_H
