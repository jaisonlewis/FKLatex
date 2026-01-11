#ifndef FKLATEX_APPLICATION_H
#define FKLATEX_APPLICATION_H

#include <QApplication>

namespace fklatex {

class Settings;
class TemplateManager;

class FKLatexApplication : public QApplication {
    Q_OBJECT

public:
    FKLatexApplication(int& argc, char** argv);
    ~FKLatexApplication() override;

    static FKLatexApplication* instance();

    Settings* settings() { return m_settings; }
    TemplateManager* templateManager() { return m_templateManager; }

    // Application info
    static QString applicationDisplayName();
    static QString version();

    // Paths
    static QString dataPath();
    static QString texPath();

private:
    void setupStyle();
    void loadTranslations();

    Settings* m_settings;
    TemplateManager* m_templateManager;
};

#define fkApp (static_cast<FKLatexApplication*>(QCoreApplication::instance()))

} // namespace fklatex

#endif // FKLATEX_APPLICATION_H
