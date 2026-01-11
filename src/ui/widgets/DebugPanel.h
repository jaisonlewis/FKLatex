#ifndef FKLATEX_DEBUGPANEL_H
#define FKLATEX_DEBUGPANEL_H

#include <QWidget>
#include <QTextEdit>
#include <QDateTime>

namespace fklatex {

class DebugPanel : public QWidget {
    Q_OBJECT

public:
    explicit DebugPanel(QWidget* parent = nullptr);
    ~DebugPanel() override = default;

    static DebugPanel* instance();

    void log(const QString& category, const QString& message);
    void logAction(const QString& action, const QString& details = QString());
    void logSelection(const QString& frameId, const QString& frameType);
    void logPropertyChange(const QString& property, const QString& oldValue, const QString& newValue);
    void logError(const QString& error);

    void clear();

private:
    QTextEdit* m_logView;
    static DebugPanel* s_instance;
};

// Convenience macros for logging
#define DEBUG_LOG(cat, msg) if (DebugPanel::instance()) DebugPanel::instance()->log(cat, msg)
#define DEBUG_ACTION(action, details) if (DebugPanel::instance()) DebugPanel::instance()->logAction(action, details)
#define DEBUG_SELECTION(id, type) if (DebugPanel::instance()) DebugPanel::instance()->logSelection(id, type)
#define DEBUG_PROPERTY(prop, oldVal, newVal) if (DebugPanel::instance()) DebugPanel::instance()->logPropertyChange(prop, oldVal, newVal)
#define DEBUG_ERROR(err) if (DebugPanel::instance()) DebugPanel::instance()->logError(err)

} // namespace fklatex

#endif // FKLATEX_DEBUGPANEL_H
