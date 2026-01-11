#include "FKLatexApplication.h"
#include "Settings.h"
#include "../templates/TemplateManager.h"
#include <QDir>
#include <QStandardPaths>
#include <QTranslator>
#include <QLocale>
#include <QLibraryInfo>

namespace fklatex {

FKLatexApplication::FKLatexApplication(int& argc, char** argv)
    : QApplication(argc, argv)
{
    setApplicationName("FKLatex");
    setApplicationDisplayName("FKLatex - Frisky Koala LaTeX");
    setApplicationVersion("0.1.0");
    setOrganizationName("FKLatex");
    setOrganizationDomain("fklatex.org");

    m_settings = new Settings(this);
    m_templateManager = new TemplateManager(this);

    setupStyle();
    loadTranslations();
}

FKLatexApplication::~FKLatexApplication() {
}

FKLatexApplication* FKLatexApplication::instance() {
    return static_cast<FKLatexApplication*>(QCoreApplication::instance());
}

QString FKLatexApplication::applicationDisplayName() {
    return "FKLatex";
}

QString FKLatexApplication::version() {
    return "0.1.0-beta";
}

QString FKLatexApplication::dataPath() {
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return path;
}

QString FKLatexApplication::texPath() {
    // Check for bundled TeX first
    QString bundledPath = applicationDirPath() + "/tex";
    if (QDir(bundledPath).exists()) {
        return bundledPath;
    }

    // Check in data directory
    QString dataTexPath = dataPath() + "/tex";
    if (QDir(dataTexPath).exists()) {
        return dataTexPath;
    }

    return QString();
}

void FKLatexApplication::setupStyle() {
    // Use Fusion style for consistent cross-platform look
    setStyle("Fusion");

    // Optional: Set up dark palette
    // QPalette darkPalette;
    // ...
}

void FKLatexApplication::loadTranslations() {
    // Load Qt's built-in translations
    QTranslator* qtTranslator = new QTranslator(this);
    if (qtTranslator->load(QLocale::system(), "qt", "_",
                           QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
        installTranslator(qtTranslator);
    }

    // Load application translations
    QTranslator* appTranslator = new QTranslator(this);
    QString translationsPath = applicationDirPath() + "/translations";

    // Try to load translation for system locale
    QLocale locale = QLocale::system();
    QString langCode = locale.name();  // e.g., "en_US", "de_DE", "fr_FR"

    // Try full locale first (e.g., "fklatex_de_DE")
    if (appTranslator->load("fklatex_" + langCode, translationsPath)) {
        installTranslator(appTranslator);
        return;
    }

    // Try language only (e.g., "fklatex_de")
    QString lang = langCode.left(2);
    if (appTranslator->load("fklatex_" + lang, translationsPath)) {
        installTranslator(appTranslator);
        return;
    }

    // Also check in resources
    if (appTranslator->load(":/translations/fklatex_" + langCode) ||
        appTranslator->load(":/translations/fklatex_" + lang)) {
        installTranslator(appTranslator);
    }
}

} // namespace fklatex
