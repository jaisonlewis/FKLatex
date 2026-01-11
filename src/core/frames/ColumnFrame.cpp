#include "ColumnFrame.h"
#include "../../latex/generator/LaTeXGenerator.h"

namespace fklatex {

ColumnFrame::ColumnFrame(QObject* parent)
    : Frame(parent)
{
    setName(tr("Columns"));
    // Initialize equal column widths for the default column count
    setEqualColumnWidths();
}

void ColumnFrame::setColumnCount(int count) {
    if (count < 1) count = 1;
    if (count > 10) count = 10;

    if (m_columnCount != count) {
        m_columnCount = count;
        setEqualColumnWidths();
        emit columnCountChanged();
        emit contentChanged();
    }
}

void ColumnFrame::setColumnWidths(const QList<double>& widths) {
    if (widths.size() != m_columnCount) {
        // Adjust to match column count
        setEqualColumnWidths();
        return;
    }

    // Normalize widths to sum to 1.0
    double total = 0;
    for (double w : widths) {
        total += w;
    }

    m_columnWidths.clear();
    for (double w : widths) {
        m_columnWidths.append(w / total);
    }

    emit columnWidthsChanged();
    emit contentChanged();
}

void ColumnFrame::setEqualColumnWidths() {
    m_columnWidths.clear();
    double width = 1.0 / m_columnCount;
    for (int i = 0; i < m_columnCount; ++i) {
        m_columnWidths.append(width);
    }
    emit columnWidthsChanged();
}

void ColumnFrame::setColumnSeparation(double sep) {
    if (sep < 0) sep = 0;
    if (!qFuzzyCompare(m_columnSeparation, sep)) {
        m_columnSeparation = sep;
        emit columnSeparationChanged();
        emit contentChanged();
    }
}

void ColumnFrame::setVerticalAlignment(VAlign align) {
    if (m_vAlign != align) {
        m_vAlign = align;
        emit contentChanged();
    }
}

QRectF ColumnFrame::columnGeometry(int columnIndex) const {
    if (columnIndex < 0 || columnIndex >= m_columnCount) {
        return QRectF();
    }

    QRectF myGeom = geometry();
    double totalSep = m_columnSeparation * (m_columnCount - 1);
    double availableWidth = myGeom.width() - totalSep;

    double x = myGeom.x();
    for (int i = 0; i < columnIndex; ++i) {
        x += availableWidth * m_columnWidths[i] + m_columnSeparation;
    }

    double colWidth = availableWidth * m_columnWidths[columnIndex];

    return QRectF(x, myGeom.y(), colWidth, myGeom.height());
}

QList<Frame*> ColumnFrame::framesInColumn(int columnIndex) const {
    QList<Frame*> result;
    for (auto it = m_frameColumnMap.constBegin(); it != m_frameColumnMap.constEnd(); ++it) {
        if (it.value() == columnIndex) {
            result.append(it.key());
        }
    }
    return result;
}

void ColumnFrame::addFrameToColumn(Frame* frame, int columnIndex) {
    if (!frame || columnIndex < 0 || columnIndex >= m_columnCount) {
        return;
    }
    m_frameColumnMap[frame] = columnIndex;
    emit contentChanged();
}

int ColumnFrame::columnForFrame(Frame* frame) const {
    return m_frameColumnMap.value(frame, -1);
}

Frame* ColumnFrame::clone() const {
    ColumnFrame* copy = new ColumnFrame();
    copyPropertiesTo(copy);

    copy->m_columnCount = m_columnCount;
    copy->m_columnWidths = m_columnWidths;
    copy->m_columnSeparation = m_columnSeparation;
    copy->m_vAlign = m_vAlign;

    return copy;
}

QString ColumnFrame::toLaTeX(const LaTeXGenerator& generator) const {
    return generator.generateColumnFrame(this);
}

} // namespace fklatex
