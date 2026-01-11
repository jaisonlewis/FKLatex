#ifndef FKLATEX_FONTTOOLBAR_H
#define FKLATEX_FONTTOOLBAR_H

#include <QToolBar>
#include <QFontComboBox>
#include <QComboBox>
#include <QToolButton>

namespace fklatex {

class FontToolBar : public QToolBar {
    Q_OBJECT

public:
    explicit FontToolBar(QWidget* parent = nullptr);
    ~FontToolBar() override = default;

    QString fontFamily() const;
    double fontSize() const;
    bool isBold() const;
    bool isItalic() const;
    bool isUnderline() const;

    void setFontFamily(const QString& family);
    void setFontSize(double size);
    void setBold(bool bold);
    void setItalic(bool italic);
    void setUnderline(bool underline);

signals:
    void fontFamilyChanged(const QString& family);
    void fontSizeChanged(double size);
    void boldChanged(bool bold);
    void italicChanged(bool italic);
    void underlineChanged(bool underline);
    void formatChanged();

private slots:
    void onFontFamilyChanged(const QFont& font);
    void onFontSizeChanged(int index);
    void onBoldToggled(bool checked);
    void onItalicToggled(bool checked);
    void onUnderlineToggled(bool checked);

private:
    void setupUI();

    QFontComboBox* m_fontCombo;
    QComboBox* m_sizeCombo;
    QToolButton* m_boldButton;
    QToolButton* m_italicButton;
    QToolButton* m_underlineButton;
};

} // namespace fklatex

#endif // FKLATEX_FONTTOOLBAR_H
