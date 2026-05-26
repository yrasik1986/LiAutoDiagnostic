#include "pdf_exporter.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QUrl>

PDFExporter::PDFExporter() {}

bool PDFExporter::exportDiagnosticReport(const QString& filename, const QString& vin, const QString& model,
                                         const QVector<HeightDataPoint>& heightData,
                                         const QList<DTCCode>& dtcCodes,
                                         const QString& jackModeStatus, const QString& suspensionMode,
                                         double compressorPressure)
{
    QString html = "<!DOCTYPE html><html><head><meta charset='UTF-8'><title>Li Auto Report</title>"
                   "<style>body{font-family:Arial;margin:40px}table{border-collapse:collapse;width:100%}"
                   "th,td{border:1px solid #ddd;padding:8px}th{background:#2c3e50;color:white}</style>"
                   "</head><body>"
                   "<h1>Li Auto Diagnostic Report</h1>"
                   "<p><strong>Date:</strong> " + QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss") + "</p>"
                   "<h2>Vehicle Info</h2><table><tr><th>Parameter</th><th>Value</th></tr>"
                   "<tr><td>Model</td><td>" + model + "</td></tr>"
                   "<tr><td>VIN</td><td>" + vin + "</td></tr>"
                   "<tr><td>Jack Mode</td><td>" + jackModeStatus + "</td></tr>"
                   "<tr><td>Suspension Mode</td><td>" + suspensionMode + "</td></tr>"
                   "<tr><td>Compressor Pressure</td><td>" + QString::number(compressorPressure, 'f', 1) + " bar</td></tr>"
                   "</table></body></html>";
    
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) return false;
    file.write(html.toUtf8());
    file.close();
    QDesktopServices::openUrl(QUrl::fromLocalFile(filename));
    return true;
}

bool PDFExporter::exportScreenshot(QWidget* widget, const QString& filename)
{
    QPixmap pixmap = widget->grab();
    return pixmap.save(filename, "PNG");
}
