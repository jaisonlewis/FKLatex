#ifndef FKLATEX_TOOLPALETTE_H
#define FKLATEX_TOOLPALETTE_H

#include <QWidget>
#include <QToolButton>
#include <QButtonGroup>
#include <QMap>

namespace fklatex {

class Tool;

class ToolPalette : public QWidget {
    Q_OBJECT

public:
    explicit ToolPalette(QWidget* parent = nullptr);
    ~ToolPalette() override = default;

    void addTool(const QString& id, const QString& tooltip, const QIcon& icon, Tool* tool);
    void addSeparator();
    void setCurrentTool(const QString& id);
    QString currentToolId() const { return m_currentToolId; }

signals:
    void toolSelected(Tool* tool);

private slots:
    void onToolButtonClicked(QAbstractButton* button);

private:
    QIcon createIcon(const QString& type);

    QButtonGroup* m_buttonGroup;
    QMap<QString, QToolButton*> m_toolButtons;
    QMap<QString, Tool*> m_tools;
    QString m_currentToolId;
};

} // namespace fklatex

#endif // FKLATEX_TOOLPALETTE_H
