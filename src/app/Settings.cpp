#include "Settings.h"
#include <QSizeF>

namespace fklatex {

Settings::Settings(QObject* parent)
    : QObject(parent)
    , m_settings("FKLatex", "FKLatex")
{
}

QByteArray Settings::mainWindowGeometry() const {
    return m_settings.value("MainWindow/Geometry").toByteArray();
}

void Settings::setMainWindowGeometry(const QByteArray& geometry) {
    m_settings.setValue("MainWindow/Geometry", geometry);
}

QByteArray Settings::mainWindowState() const {
    return m_settings.value("MainWindow/State").toByteArray();
}

void Settings::setMainWindowState(const QByteArray& state) {
    m_settings.setValue("MainWindow/State", state);
}

Unit Settings::defaultUnit() const {
    QString unit = m_settings.value("Document/DefaultUnit", "mm").toString();
    return UnitConverter::unitFromString(unit);
}

void Settings::setDefaultUnit(Unit unit) {
    m_settings.setValue("Document/DefaultUnit", UnitConverter::unitToString(unit));
}

QSizeF Settings::defaultPageSize() const {
    double w = m_settings.value("Document/DefaultPageWidth", 595.28).toDouble();
    double h = m_settings.value("Document/DefaultPageHeight", 841.89).toDouble();
    return QSizeF(w, h);
}

void Settings::setDefaultPageSize(const QSizeF& size) {
    m_settings.setValue("Document/DefaultPageWidth", size.width());
    m_settings.setValue("Document/DefaultPageHeight", size.height());
}

Margins Settings::defaultMargins() const {
    double t = m_settings.value("Document/DefaultMarginTop", 72.0).toDouble();
    double b = m_settings.value("Document/DefaultMarginBottom", 72.0).toDouble();
    double l = m_settings.value("Document/DefaultMarginLeft", 72.0).toDouble();
    double r = m_settings.value("Document/DefaultMarginRight", 72.0).toDouble();
    return Margins(t, b, l, r);
}

void Settings::setDefaultMargins(const Margins& margins) {
    m_settings.setValue("Document/DefaultMarginTop", margins.top);
    m_settings.setValue("Document/DefaultMarginBottom", margins.bottom);
    m_settings.setValue("Document/DefaultMarginLeft", margins.left);
    m_settings.setValue("Document/DefaultMarginRight", margins.right);
}

bool Settings::showGuides() const {
    return m_settings.value("View/ShowGuides", true).toBool();
}

void Settings::setShowGuides(bool show) {
    m_settings.setValue("View/ShowGuides", show);
}

bool Settings::showMargins() const {
    return m_settings.value("View/ShowMargins", true).toBool();
}

void Settings::setShowMargins(bool show) {
    m_settings.setValue("View/ShowMargins", show);
}

bool Settings::snapToGuides() const {
    return m_settings.value("View/SnapToGuides", true).toBool();
}

void Settings::setSnapToGuides(bool snap) {
    m_settings.setValue("View/SnapToGuides", snap);
}

bool Settings::snapToGrid() const {
    return m_settings.value("View/SnapToGrid", false).toBool();
}

void Settings::setSnapToGrid(bool snap) {
    m_settings.setValue("View/SnapToGrid", snap);
}

double Settings::gridSize() const {
    return m_settings.value("View/GridSize", 10.0).toDouble();
}

void Settings::setGridSize(double size) {
    m_settings.setValue("View/GridSize", size);
}

QString Settings::texDistributionPath() const {
    return m_settings.value("TeX/DistributionPath").toString();
}

void Settings::setTexDistributionPath(const QString& path) {
    m_settings.setValue("TeX/DistributionPath", path);
}

QStringList Settings::recentFiles() const {
    return m_settings.value("RecentFiles").toStringList();
}

void Settings::addRecentFile(const QString& path) {
    QStringList files = recentFiles();
    files.removeAll(path);
    files.prepend(path);

    while (files.size() > MaxRecentFiles) {
        files.removeLast();
    }

    m_settings.setValue("RecentFiles", files);
}

void Settings::clearRecentFiles() {
    m_settings.remove("RecentFiles");
}

} // namespace fklatex
