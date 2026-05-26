#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <memory>
#include "can_interface.h"
#include "uds_client.h"
#include "liauto_suspension.h"
#include "car_visualization.h"
#include "air_service_station.h"
#include "height_chart.h"
#include "pdf_exporter.h"

QT_BEGIN_NAMESPACE
class QGroupBox;
class QLabel;
class QPushButton;
class QTextEdit;
class QComboBox;
class QProgressBar;
class QTableWidget;
class QCheckBox;
class QTabWidget;
class QAction;
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onConnectClicked();
    void onDisconnectClicked();
    void onJackModeToggled(bool checked);
    void onCalibrateClicked();
    void onClearErrorsClicked();
    void onReadDTCsClicked();
    void onRefreshStatusClicked();
    void updateStatusDisplay();
    void appendLog(const QString& message, const QString& color = "black");
    void toggleTheme();
    void exportToPdf();
    void takeScreenshot();

private:
    void setupUI();
    void setupMenuBar();
    void createConnectionPanel();
    void createSuspensionPanel();
    void createDiagnosticsPanel();
    void createStatusPanel();
    void createLogPanel();
    void updateHeightsDisplay(const std::array<int, 4>& heights);
    void updateConnectionStatus(bool connected);
    void updateCarVisualization();
    void loadTheme(bool dark);
    
    // UI Components
    QGroupBox* m_connectionGroup;
    QGroupBox* m_suspensionGroup;
    QGroupBox* m_diagnosticsGroup;
    QGroupBox* m_statusGroup;
    QGroupBox* m_logGroup;
    
    QComboBox* m_interfaceCombo;
    QPushButton* m_connectBtn;
    QPushButton* m_disconnectBtn;
    QLabel* m_connectionStatusLabel;
    
    QCheckBox* m_jackModeCheckbox;
    QPushButton* m_calibrateBtn;
    QPushButton* m_clearErrorsBtn;
    QPushButton* m_readDTCsBtn;
    QPushButton* m_refreshStatusBtn;
    
    QLabel* m_frontLeftHeight;
    QLabel* m_frontRightHeight;
    QLabel* m_rearLeftHeight;
    QLabel* m_rearRightHeight;
    QLabel* m_jackModeStatus;
    QLabel* m_suspensionMode;
    QLabel* m_compressorPressure;
    QProgressBar* m_compressorBar;
    
    QTextEdit* m_logTextEdit;
    QTableWidget* m_dtcTable;
    
    QTabWidget* m_tabWidget;
    CarVisualization* m_carVisualization;
    AirServiceStation* m_airStation;
    HeightChart* m_heightChart;
    
    QTimer* m_statusTimer;
    
    // Backend
    std::unique_ptr<CANInterface> m_canInterface;
    std::unique_ptr<UDSClient> m_udsClient;
    std::unique_ptr<LiAutoSuspension> m_suspension;
    
    PDFExporter m_pdfExporter;
    QAction* m_exportPdfAction;
    QAction* m_screenshotAction;
    QAction* m_toggleThemeAction;
    QAction* m_toggleRecordingAction;
    
    bool m_isConnected;
    bool m_darkTheme;
    QString m_currentVin;
    QString m_currentModel;
};

#endif // MAINWINDOW_H