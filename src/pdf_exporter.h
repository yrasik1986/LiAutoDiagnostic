#ifndef PDF_EXPORTER_H
#define PDF_EXPORTER_H

#include "src/height_chart.h"
#include "src/dtc_database.h"
#include <QList>

#include <QString>
#include <QWidget>

class PDFExporter
{
public:
    PDFExporter();
    bool exportDiagnosticReport(const QString& filename, const QString& vin, const QString& model,
                                const QVector<HeightDataPoint>& heightData,
                                const QList<DTCCode>& dtcCodes,
                                const QString& jackModeStatus, const QString& suspensionMode,
                                double compressorPressure);
    bool exportScreenshot(QWidget* widget, const QString& filename);
};

#endif // PDF_EXPORTER_H
