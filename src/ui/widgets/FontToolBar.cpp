#include "FontToolBar.h"
#include <QFont>

namespace fklatex {

FontToolBar::FontToolBar(QWidget* parent)
    : QToolBar(tr("Font"), parent)
{
    setObjectName("FontToolBar");
    setupUI();
}

void FontToolBar::setupUI() {
    // Font family combo
    m_fontCombo = new QFontComboBox(this);
    m_fontCombo->setCurrentFont(QFont("Times New Roman"));
    m_fontCombo->setMinimumWidth(150);
    addWidget(m_fontCombo);
    connect(m_fontCombo, &QFontComboBox::currentFontChanged,
            this, &FontToolBar::onFontFamilyChanged);

    addSeparator();

    // Font size combo
    m_sizeCombo = new QComboBox(this);
    m_sizeCombo->setEditable(true);
    m_sizeCombo->setMinimumWidth(60);
    QStringList sizes = {"6", "7", "8", "9", "10", "11", "12", "14", "16", "18",
                         "20", "22", "24", "26", "28", "32", "36", "48", "72"};
    m_sizeCombo->addItems(sizes);
    m_sizeCombo->setCurrentText("12");
    addWidget(m_sizeCombo);
    connect(m_sizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &FontToolBar::onFontSizeChanged);

    addSeparator();

    // Bold button
    m_boldButton = new QToolButton(this);
    m_boldButton->setText(tr("B"));
    m_boldButton->setCheckable(true);
    m_boldButton->setToolTip(tr("Bold"));
    QFont boldFont = m_boldButton->font();
    boldFont.setBold(true);
    m_boldButton->setFont(boldFont);
    addWidget(m_boldButton);
    connect(m_boldButton, &QToolButton::toggled,
            this, &FontToolBar::onBoldToggled);

    // Italic button
    m_italicButton = new QToolButton(this);
    m_italicButton->setText(tr("I"));
    m_italicButton->setCheckable(true);
    m_italicButton->setToolTip(tr("Italic"));
    QFont italicFont = m_italicButton->font();
    italicFont.setItalic(true);
    m_italicButton->setFont(italicFont);
    addWidget(m_italicButton);
    connect(m_italicButton, &QToolButton::toggled,
            this, &FontToolBar::onItalicToggled);

    // Underline button
    m_underlineButton = new QToolButton(this);
    m_underlineButton->setText(tr("U"));
    m_underlineButton->setCheckable(true);
    m_underlineButton->setToolTip(tr("Underline"));
    QFont underlineFont = m_underlineButton->font();
    underlineFont.setUnderline(true);
    m_underlineButton->setFont(underlineFont);
    addWidget(m_underlineButton);
    connect(m_underlineButton, &QToolButton::toggled,
            this, &FontToolBar::onUnderlineToggled);
}

QString FontToolBar::fontFamily() const {
    return m_fontCombo->currentFont().family();
}

double FontToolBar::fontSize() const {
    return m_sizeCombo->currentText().toDouble();
}

bool FontToolBar::isBold() const {
    return m_boldButton->isChecked();
}

bool FontToolBar::isItalic() const {
    return m_italicButton->isChecked();
}

bool FontToolBar::isUnderline() const {
    return m_underlineButton->isChecked();
}

void FontToolBar::setFontFamily(const QString& family) {
    m_fontCombo->blockSignals(true);
    m_fontCombo->setCurrentFont(QFont(family));
    m_fontCombo->blockSignals(false);
}

void FontToolBar::setFontSize(double size) {
    m_sizeCombo->blockSignals(true);
    m_sizeCombo->setCurrentText(QString::number(size, 'f', 0));
    m_sizeCombo->blockSignals(false);
}

void FontToolBar::setBold(bool bold) {
    m_boldButton->blockSignals(true);
    m_boldButton->setChecked(bold);
    m_boldButton->blockSignals(false);
}

void FontToolBar::setItalic(bool italic) {
    m_italicButton->blockSignals(true);
    m_italicButton->setChecked(italic);
    m_italicButton->blockSignals(false);
}

void FontToolBar::setUnderline(bool underline) {
    m_underlineButton->blockSignals(true);
    m_underlineButton->setChecked(underline);
    m_underlineButton->blockSignals(false);
}

void FontToolBar::onFontFamilyChanged(const QFont& font) {
    emit fontFamilyChanged(font.family());
    emit formatChanged();
}

void FontToolBar::onFontSizeChanged(int index) {
    Q_UNUSED(index)
    emit fontSizeChanged(fontSize());
    emit formatChanged();
}

void FontToolBar::onBoldToggled(bool checked) {
    emit boldChanged(checked);
    emit formatChanged();
}

void FontToolBar::onItalicToggled(bool checked) {
    emit italicChanged(checked);
    emit formatChanged();
}

void FontToolBar::onUnderlineToggled(bool checked) {
    emit underlineChanged(checked);
    emit formatChanged();
}

} // namespace fklatex
