#include "DebugPanel.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QScrollBar>

namespace fklatex {

DebugPanel* DebugPanel::s_instance = nullptr;

DebugPanel::DebugPanel(QWidget* parent)
    : QWidget(parent)
{
    s_instance = this;

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 4, 4, 4);

    // Log view
    m_logView = new QTextEdit(this);
    m_logView->setReadOnly(true);
    m_logView->setFont(QFont("Consolas", 9));
    m_logView->setStyleSheet("QTextEdit { background-color: #1e1e1e; color: #d4d4d4; }");
    layout->addWidget(m_logView);

    // Clear button
    QPushButton* clearBtn = new QPushButton(tr("Clear Log"), this);
    connect(clearBtn, &QPushButton::clicked, this, &DebugPanel::clear);
    layout->addWidget(clearBtn);

    log("System", "Debug panel initialized");
}

DebugPanel* DebugPanel::instance() {
    return s_instance;
}

void DebugPanel::log(const QString& category, const QString& message) {
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss.zzz");
    QString color;

    if (category == "Error") {
        color = "#ff6b6b";
    } else if (category == "Action") {
        color = "#69db7c";
    } else if (category == "Selection") {
        color = "#74c0fc";
    } else if (category == "Property") {
        color = "#ffd43b";
    } else {
        color = "#d4d4d4";
    }

    QString html = QString("<span style='color:#888'>[%1]</span> "
                          "<span style='color:%2'>[%3]</span> %4<br>")
                   .arg(timestamp)
                   .arg(color)
                   .arg(category)
                   .arg(message.toHtmlEscaped());

    m_logView->insertHtml(html);

    // Auto-scroll to bottom
    QScrollBar* sb = m_logView->verticalScrollBar();
    sb->setValue(sb->maximum());
}

void DebugPanel::logAction(const QString& action, const QString& details) {
    QString msg = action;
    if (!details.isEmpty()) {
        msg += " - " + details;
    }
    log("Action", msg);
}

void DebugPanel::logSelection(const QString& frameId, const QString& frameType) {
    log("Selection", QString("Selected %1 (ID: %2)").arg(frameType).arg(frameId));
}

void DebugPanel::logPropertyChange(const QString& property, const QString& oldValue, const QString& newValue) {
    log("Property", QString("%1: '%2' -> '%3'").arg(property).arg(oldValue).arg(newValue));
}

void DebugPanel::logError(const QString& error) {
    log("Error", error);
}

void DebugPanel::clear() {
    m_logView->clear();
    log("System", "Log cleared");
}

} // namespace fklatex
