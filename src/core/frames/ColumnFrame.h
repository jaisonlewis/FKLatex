#ifndef FKLATEX_COLUMNFRAME_H
#define FKLATEX_COLUMNFRAME_H

#include "Frame.h"
#include <QList>
#include <QMap>

namespace fklatex {

/**
 * @brief A container frame that arranges child frames in columns
 *
 * Similar to Beamer's columns environment, this frame divides its area
 * into multiple columns where other frames can be placed.
 */
class ColumnFrame : public Frame {
    Q_OBJECT

public:
    explicit ColumnFrame(QObject* parent = nullptr);
    ~ColumnFrame() override = default;

    Type type() const override { return Type::Column; }
    QString typeName() const override { return tr("Columns"); }

    // Number of columns
    int columnCount() const { return m_columnCount; }
    void setColumnCount(int count);

    // Column widths as fractions (should sum to ~1.0)
    QList<double> columnWidths() const { return m_columnWidths; }
    void setColumnWidths(const QList<double>& widths);

    // Set equal column widths
    void setEqualColumnWidths();

    // Separation between columns (in points)
    double columnSeparation() const { return m_columnSeparation; }
    void setColumnSeparation(double sep);

    // Vertical alignment: top, center, bottom
    enum class VAlign { Top, Center, Bottom };
    Q_ENUM(VAlign)
    VAlign verticalAlignment() const { return m_vAlign; }
    void setVerticalAlignment(VAlign align);

    // Get the geometry for a specific column (0-indexed)
    QRectF columnGeometry(int columnIndex) const;

    // Child frames in each column
    QList<Frame*> framesInColumn(int columnIndex) const;
    void addFrameToColumn(Frame* frame, int columnIndex);
    int columnForFrame(Frame* frame) const;

    // Frame cloning
    Frame* clone() const override;

    // LaTeX generation
    QString toLaTeX(const LaTeXGenerator& generator) const override;

signals:
    void columnCountChanged();
    void columnWidthsChanged();
    void columnSeparationChanged();

private:
    void updateColumnWidths();

    int m_columnCount = 2;
    QList<double> m_columnWidths;  // Fractions, e.g., {0.5, 0.5}
    double m_columnSeparation = 18;  // Default 18pt (about 0.25 inch)
    VAlign m_vAlign = VAlign::Top;

    // Map frames to their column indices
    QMap<Frame*, int> m_frameColumnMap;
};

} // namespace fklatex

#endif // FKLATEX_COLUMNFRAME_H
