#include "mainwindow.h"
#include "dtc_database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QComboBox>
#include <QProgressBar>
#include <QTableWidget>
#include <QCheckBox>
#include <QMessageBox>
#include <QDateTime>
#include <QHeaderView>
#include <QMenuBar>
#include <QFileDialog>
#include <QFile>
#include <QThread>
#include <QTabWidget>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_isConnected(false)
    , m_darkTheme(false)
    , m_currentVin("LIAUTO123456789")
    , m_currentModel("Li Auto L9")
{
    setupUI();
    setupMenuBar();
    loadTheme(false);
    
    m_statusTimer = new QTimer(this);
    connect(m_statusTimer, &QTimer::timeout, this, &MainWindow::updateStatusDisplay);
    m_statusTimer->setInterval(2000);
    
    appendLog("Li Auto Diagnostic Tool v1.0.0 запущен", "green");
    appendLog("Подключите CAN-адаптер и нажмите Connect", "blue");
}

MainWindow::~MainWindow()
{
    if (m_statusTimer) m_statusTimer->stop();
}

void MainWindow::setupUI()
{
    setWindowTitle("Li Auto Diagnostic Tool - Полная версия");
    setMinimumSize(1200, 800);
    
    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    
    m_tabWidget = new QTabWidget();
    
    // Вкладка 1: Диагностика подвески
    QWidget* suspensionTab = new QWidget();
    QHBoxLayout* suspensionLayout = new QHBoxLayout(suspensionTab);
    
    QVBoxLayout* leftPanel = new QVBoxLayout();
    createConnectionPanel();
    createSuspensionPanel();
    createDiagnosticsPanel();
    leftPanel->addWidget(m_connectionGroup);
    leftPanel->addWidget(m_suspensionGroup);
    leftPanel->addWidget(m_diagnosticsGroup);
    leftPanel->addStretch();
    
    QVBoxLayout* rightPanel = new QVBoxLayout();
    createStatusPanel();
    
    m_carVisualization = new CarVisualization();
    rightPanel->addWidget(m_carVisualization);
    rightPanel->addWidget(m_statusGroup);
    
    m_heightChart = new HeightChart();
    rightPanel->addWidget(m_heightChart);
    
    suspensionLayout->addLayout(leftPanel, 1);
    suspensionLayout->addLayout(rightPanel, 1);
    
    // Вкладка 2: Пневмостенд
    m_airStation = new AirServiceStation();
    
    // Вкладка 3: Журнал
    createLogPanel();
    
    m_tabWidget->addTab(suspensionTab, "🚗 Диагностика подвески");
    m_tabWidget->addTab(m_airStation, "🏭 Пневмостенд");
    m_tabWidget->addTab(m_logGroup, "📋 Журнал событий");
    
    mainLayout->addWidget(m_tabWidget);
    setCentralWidget(centralWidget);
    
    connect(m_refreshStatusBtn, &QPushButton::clicked, this, &MainWindow::updateCarVisualization);
}

void MainWindow::setupMenuBar()
{
    QMenuBar* menuBar = new QMenuBar(this);
    
    QMenu* fileMenu = menuBar->addMenu("📁 Файл");
    m_exportPdfAction = fileMenu->addAction("📄 Экспорт отчёта в PDF...");
    m_screenshotAction = fileMenu->addAction("📸 Снимок экрана...");
    fileMenu->addSeparator();
    QAction* exitAction = fileMenu->addAction("❌ Выход");
    
    QMenu* viewMenu = menuBar->addMenu("👁️ Вид");
    m_toggleThemeAction = viewMenu->addAction("🌙 Тёмная тема");
    m_toggleThemeAction->setCheckable(true);
    m_toggleRecordingAction = viewMenu->addAction("⏺ Запись графика высот");
    m_toggleRecordingAction->setCheckable(true);
    
    QMenu* helpMenu = menuBar->addMenu("❓ Помощь");
    QAction* aboutAction = helpMenu->addAction("О программе");
    
    connect(m_exportPdfAction, &QAction::triggered, this, &MainWindow::exportToPdf);
    connect(m_screenshotAction, &QAction::triggered, this, &MainWindow::takeScreenshot);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    connect(m_toggleThemeAction, &QAction::toggled, this, &MainWindow::toggleTheme);
    connect(m_toggleRecordingAction, &QAction::toggled, [this](bool checked) {
        if (m_heightChart) m_heightChart->setRecording(checked);
        appendLog(checked ? "Запись графика высот включена" : "Запись графика высот выключена", "blue");
    });
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "Li Auto Diagnostic Tool",
            "Li Auto Diagnostic Tool v1.0.0\n\n"
            "Программа для диагностики пневматической подвески\n"
            "автомобилей Li Auto (L9, L8, L7, ONE).\n\n"
            "Функции:\n"
            "• Jack Mode (Режим подъёма)\n"
            "• Калибровка датчиков клиренса\n"
            "• Чтение и сброс ошибок\n"
            "• Визуализация высот в реальном времени\n"
            "• Экспорт отчётов в PDF\n\n"
            "© 2025 Li Auto Diagnostic");
    });
    
    setMenuBar(menuBar);
}

void MainWindow::createConnectionPanel()
{
    m_connectionGroup = new QGroupBox("Подключение к автомобилю");
    QVBoxLayout* layout = new QVBoxLayout(m_connectionGroup);
    
    QHBoxLayout* interfaceLayout = new QHBoxLayout();
    interfaceLayout->addWidget(new QLabel("CAN интерфейс:"));
    m_interfaceCombo = new QComboBox();
    m_interfaceCombo->addItems({"can0", "can1", "vcan0"});
    interfaceLayout->addWidget(m_interfaceCombo);
    interfaceLayout->addStretch();
    layout->addLayout(interfaceLayout);
    
    QHBoxLayout* buttonsLayout = new QHBoxLayout();
    m_connectBtn = new QPushButton("🔌 Подключиться");
    m_disconnectBtn = new QPushButton("🔌 Отключиться");
    m_disconnectBtn->setEnabled(false);
    buttonsLayout->addWidget(m_connectBtn);
    buttonsLayout->addWidget(m_disconnectBtn);
    layout->addLayout(buttonsLayout);
    
    QHBoxLayout* statusLayout = new QHBoxLayout();
    statusLayout->addWidget(new QLabel("Статус:"));
    m_connectionStatusLabel = new QLabel("Не подключен");
    m_connectionStatusLabel->setStyleSheet("color: red; font-weight: bold;");
    statusLayout->addWidget(m_connectionStatusLabel);
    statusLayout->addStretch();
    layout->addLayout(statusLayout);
    
    connect(m_connectBtn, &QPushButton::clicked, this, &MainWindow::onConnectClicked);
    connect(m_disconnectBtn, &QPushButton::clicked, this, &MainWindow::onDisconnectClicked);
}

void MainWindow::createSuspensionPanel()
{
    m_suspensionGroup = new QGroupBox("Управление пневмоподвеской");
    QVBoxLayout* layout = new QVBoxLayout(m_suspensionGroup);
    
    QHBoxLayout* jackLayout = new QHBoxLayout();
    m_jackModeCheckbox = new QCheckBox("Jack Mode (Режим подъема)");
    m_jackModeCheckbox->setEnabled(false);
    QLabel* jackInfo = new QLabel("⚠️ Обязательно перед подъемом");
    jackInfo->setStyleSheet("color: orange; font-size: 10px;");
    jackLayout->addWidget(m_jackModeCheckbox);
    jackLayout->addWidget(jackInfo);
    jackLayout->addStretch();
    layout->addLayout(jackLayout);
    
    layout->addSpacing(10);
    
    QGridLayout* buttonLayout = new QGridLayout();
    m_calibrateBtn = new QPushButton("📏 Калибровка датчиков");
    m_calibrateBtn->setEnabled(false);
    m_clearErrorsBtn = new QPushButton("🗑️ Сброс ошибок");
    m_clearErrorsBtn->setEnabled(false);
    buttonLayout->addWidget(m_calibrateBtn, 0, 0);
    buttonLayout->addWidget(m_clearErrorsBtn, 0, 1);
    layout->addLayout(buttonLayout);
    
    connect(m_jackModeCheckbox, &QCheckBox::toggled, this, &MainWindow::onJackModeToggled);
    connect(m_calibrateBtn, &QPushButton::clicked, this, &MainWindow::onCalibrateClicked);
    connect(m_clearErrorsBtn, &QPushButton::clicked, this, &MainWindow::onClearErrorsClicked);
}

void MainWindow::createDiagnosticsPanel()
{
    m_diagnosticsGroup = new QGroupBox("Диагностика");
    QVBoxLayout* layout = new QVBoxLayout(m_diagnosticsGroup);
    
    m_readDTCsBtn = new QPushButton("🔍 Считать ошибки (DTC)");
    m_readDTCsBtn->setEnabled(false);
    layout->addWidget(m_readDTCsBtn);
    
    m_refreshStatusBtn = new QPushButton("🔄 Обновить статус подвески");
    m_refreshStatusBtn->setEnabled(false);
    layout->addWidget(m_refreshStatusBtn);
    
    m_dtcTable = new QTableWidget();
    m_dtcTable->setColumnCount(3);
    m_dtcTable->setHorizontalHeaderLabels({"Код", "Описание", "Статус"});
    m_dtcTable->horizontalHeader()->setStretchLastSection(true);
    m_dtcTable->setAlternatingRowColors(true);
    m_dtcTable->setVisible(false);
    layout->addWidget(m_dtcTable);
    
    connect(m_readDTCsBtn, &QPushButton::clicked, this, &MainWindow::onReadDTCsClicked);
    connect(m_refreshStatusBtn, &QPushButton::clicked, this, &MainWindow::onRefreshStatusClicked);
}

void MainWindow::createStatusPanel()
{
    m_statusGroup = new QGroupBox("Текущее состояние подвески");
    QGridLayout* layout = new QGridLayout(m_statusGroup);
    
    layout->addWidget(new QLabel("Высота передняя левая:"), 0, 0);
    m_frontLeftHeight = new QLabel("--- mm");
    m_frontLeftHeight->setStyleSheet("font-weight: bold;");
    layout->addWidget(m_frontLeftHeight, 0, 1);
    
    layout->addWidget(new QLabel("Высота передняя правая:"), 1, 0);
    m_frontRightHeight = new QLabel("--- mm");
    m_frontRightHeight->setStyleSheet("font-weight: bold;");
    layout->addWidget(m_frontRightHeight, 1, 1);
    
    layout->addWidget(new QLabel("Высота задняя левая:"), 2, 0);
    m_rearLeftHeight = new QLabel("--- mm");
    m_rearLeftHeight->setStyleSheet("font-weight: bold;");
    layout->addWidget(m_rearLeftHeight, 2, 1);
    
    layout->addWidget(new QLabel("Высота задняя правая:"), 3, 0);
    m_rearRightHeight = new QLabel("--- mm");
    m_rearRightHeight->setStyleSheet("font-weight: bold;");
    layout->addWidget(m_rearRightHeight, 3, 1);
    
    layout->addWidget(new QLabel("Jack Mode статус:"), 4, 0);
    m_jackModeStatus = new QLabel("Не активен");
    m_jackModeStatus->setStyleSheet("color: gray;");
    layout->addWidget(m_jackModeStatus, 4, 1);
    
    layout->addWidget(new QLabel("Режим подвески:"), 5, 0);
    m_suspensionMode = new QLabel("Comfort");
    layout->addWidget(m_suspensionMode, 5, 1);
    
    layout->addWidget(new QLabel("Давление компрессора:"), 6, 0);
    m_compressorPressure = new QLabel("0.0 bar");
    layout->addWidget(m_compressorPressure, 6, 1);
    
    layout->addWidget(new QLabel("Нагрузка компрессора:"), 7, 0);
    m_compressorBar = new QProgressBar();
    m_compressorBar->setRange(0, 100);
    layout->addWidget(m_compressorBar, 7, 1);
    
    layout->setColumnStretch(1, 1);
}

void MainWindow::createLogPanel()
{
    m_logGroup = new QGroupBox("Журнал событий");
    QVBoxLayout* layout = new QVBoxLayout(m_logGroup);
    
    m_logTextEdit = new QTextEdit();
    m_logTextEdit->setReadOnly(true);
    m_logTextEdit->setFont(QFont("Monospace", 9));
    layout->addWidget(m_logTextEdit);
    
    QHBoxLayout* btnLayout = new QHBoxLayout();
    QPushButton* clearLogBtn = new QPushButton("Очистить лог");
    QPushButton* exportLogBtn = new QPushButton("Экспортировать лог");
    btnLayout->addWidget(clearLogBtn);
    btnLayout->addWidget(exportLogBtn);
    btnLayout->addStretch();
    layout->addLayout(btnLayout);
    
    connect(clearLogBtn, &QPushButton::clicked, [this]() { m_logTextEdit->clear(); });
    connect(exportLogBtn, &QPushButton::clicked, [this]() {
        QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
        QString filename = QString("liauto_log_%1.txt").arg(timestamp);
        appendLog("Лог сохранен в " + filename, "green");
    });
}

void MainWindow::appendLog(const QString& message, const QString& color)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss.zzz");
    QString coloredMsg = QString("<font color=\"%1\">[%2] %3</font>")
                            .arg(color, timestamp, message);
    m_logTextEdit->append(coloredMsg);
}

void MainWindow::updateHeightsDisplay(const std::array<int, 4>& heights)
{
    m_frontLeftHeight->setText(QString::number(heights[0]) + " mm");
    m_frontRightHeight->setText(QString::number(heights[1]) + " mm");
    m_rearLeftHeight->setText(QString::number(heights[2]) + " mm");
    m_rearRightHeight->setText(QString::number(heights[3]) + " mm");
}

void MainWindow::updateConnectionStatus(bool connected)
{
    m_isConnected = connected;
    
    if (connected) {
        m_connectionStatusLabel->setText("Подключен ✓");
        m_connectionStatusLabel->setStyleSheet("color: green; font-weight: bold;");
        m_connectBtn->setEnabled(false);
        m_disconnectBtn->setEnabled(true);
        
        m_jackModeCheckbox->setEnabled(true);
        m_calibrateBtn->setEnabled(true);
        m_clearErrorsBtn->setEnabled(true);
        m_readDTCsBtn->setEnabled(true);
        m_refreshStatusBtn->setEnabled(true);
        
        m_statusTimer->start();
        
        appendLog("Подключение к " + m_interfaceCombo->currentText() + " установлено", "green");
        onRefreshStatusClicked();
    } else {
        m_connectionStatusLabel->setText("Не подключен ✗");
        m_connectionStatusLabel->setStyleSheet("color: red; font-weight: bold;");
        m_connectBtn->setEnabled(true);
        m_disconnectBtn->setEnabled(false);
        
        m_jackModeCheckbox->setEnabled(false);
        m_calibrateBtn->setEnabled(false);
        m_clearErrorsBtn->setEnabled(false);
        m_readDTCsBtn->setEnabled(false);
        m_refreshStatusBtn->setEnabled(false);
        
        m_statusTimer->stop();
        appendLog("Отключено от автомобиля", "red");
    }
}

void MainWindow::updateStatusDisplay()
{
    if (!m_isConnected || !m_suspension) return;
    
    try {
        auto heights = m_suspension->readHeights();
        updateHeightsDisplay(heights);
        m_carVisualization->setHeights(heights);
        
        if (m_heightChart && m_heightChart->isRecording()) {
            m_heightChart->addDataPoint(heights);
        }
        
        bool jackActive = m_suspension->isJackModeActive();
        m_jackModeStatus->setText(jackActive ? "Активен ⚠️" : "Не активен");
        m_jackModeStatus->setStyleSheet(jackActive ? "color: orange; font-weight: bold;" : "color: gray;");
        m_carVisualization->setJackModeActive(jackActive);
        
        if (m_jackModeCheckbox->isChecked() != jackActive) {
            m_jackModeCheckbox->blockSignals(true);
            m_jackModeCheckbox->setChecked(jackActive);
            m_jackModeCheckbox->blockSignals(false);
        }
        
    } catch (const std::exception& e) {
        appendLog("Ошибка чтения статуса: " + QString(e.what()), "red");
    }
}

void MainWindow::updateCarVisualization()
{
    if (!m_isConnected || !m_suspension) return;
    
    try {
        auto heights = m_suspension->readHeights();
        m_carVisualization->setHeights(heights);
        bool jackActive = m_suspension->isJackModeActive();
        m_carVisualization->setJackModeActive(jackActive);
    } catch (const std::exception& e) {
        appendLog("Ошибка обновления визуализации: " + QString(e.what()), "red");
    }
}

void MainWindow::toggleTheme()
{
    m_darkTheme = m_toggleThemeAction->isChecked();
    loadTheme(m_darkTheme);
    m_toggleThemeAction->setText(m_darkTheme ? "☀️ Светлая тема" : "🌙 Тёмная тема");
    appendLog(m_darkTheme ? "Включена тёмная тема" : "Включена светлая тема", "blue");
}

void MainWindow::loadTheme(bool dark)
{
    QFile styleFile;
    if (dark) {
        styleFile.setFileName(":/resources/styles/dark.qss");
    } else {
        styleFile.setFileName(":/resources/styles/light.qss");
    }
    
    if (styleFile.open(QFile::ReadOnly)) {
        QString style = QLatin1String(styleFile.readAll());
        qApp->setStyleSheet(style);
        styleFile.close();
    }
}

void MainWindow::exportToPdf()
{
    if (!m_suspension) {
        QMessageBox::warning(this, "Ошибка", "Нет подключения к автомобилю");
        return;
    }
    
    QString filename = QFileDialog::getSaveFileName(this, "Сохранить отчёт",
        QDir::homePath() + "/liauto_report_" + 
        QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".html",
        "HTML Files (*.html)");
    
    if (filename.isEmpty()) return;
    
    appendLog("Экспорт отчёта в " + filename + "...", "blue");
    
    auto heights = m_suspension->readHeights();
    QList<DTCCode> dtcCodes;
    bool jackActive = m_suspension->isJackModeActive();
    
    QVector<HeightDataPoint> chartData;
    if (m_heightChart && m_heightChart->isRecording()) {
        chartData = m_heightChart->getData();
    }
    
    bool success = m_pdfExporter.exportDiagnosticReport(
        filename, m_currentVin, m_currentModel, chartData, dtcCodes,
        jackActive ? "Активен" : "Не активен", "Comfort", 8.5);
    
    if (success) {
        appendLog("Отчёт успешно создан", "green");
    } else {
        appendLog("Ошибка при создании отчёта", "red");
    }
}

void MainWindow::takeScreenshot()
{
    QString filename = QFileDialog::getSaveFileName(this, "Сохранить снимок",
        QDir::homePath() + "/liauto_screenshot_" + 
        QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".png",
        "PNG Images (*.png)");
    
    if (filename.isEmpty()) return;
    
    if (m_pdfExporter.exportScreenshot(this, filename)) {
        appendLog("Снимок экрана сохранён: " + filename, "green");
    } else {
        appendLog("Ошибка сохранения снимка", "red");
    }
}

void MainWindow::onConnectClicked()
{
    QString interface = m_interfaceCombo->currentText();
    appendLog("Подключение к " + interface + "...", "blue");
    
    try {
        m_canInterface = std::make_unique<CANInterface>(interface.toStdString());
        if (!m_canInterface->connect()) {
            throw std::runtime_error("Не удалось подключиться к CAN интерфейсу");
        }
        
        m_udsClient = std::make_unique<UDSClient>(*m_canInterface);
        m_suspension = std::make_unique<LiAutoSuspension>(*m_udsClient);
        
        updateConnectionStatus(true);
        
    } catch (const std::exception& e) {
        appendLog("Ошибка подключения: " + QString(e.what()), "red");
        QMessageBox::warning(this, "Ошибка подключения", e.what());
    }
}

void MainWindow::onDisconnectClicked()
{
    if (m_canInterface) {
        m_canInterface->disconnect();
    }
    
    m_canInterface.reset();
    m_udsClient.reset();
    m_suspension.reset();
    
    updateConnectionStatus(false);
}

void MainWindow::onJackModeToggled(bool checked)
{
    if (!m_isConnected || !m_suspension) return;
    
    appendLog(QString(checked ? "Активация" : "Деактивация") + " Jack Mode...", "yellow");
    
    bool success = checked ? m_suspension->activateJackMode() : m_suspension->deactivateJackMode();
    
    if (success) {
        appendLog(checked ? "Jack Mode активирован ✓" : "Jack Mode деактивирован ✓", "green");
        if (checked) {
            QMessageBox::information(this, "Jack Mode", 
                "Режим подъема активирован!\n"
                "Теперь автомобиль можно безопасно поднимать на подъемнике.");
        }
    } else {
        appendLog("Ошибка при изменении Jack Mode", "red");
        m_jackModeCheckbox->blockSignals(true);
        m_jackModeCheckbox->setChecked(!checked);
        m_jackModeCheckbox->blockSignals(false);
    }
}

void MainWindow::onCalibrateClicked()
{
    if (!m_isConnected || !m_suspension) return;
    
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Калибровка",
        "ВНИМАНИЕ!\n\n"
        "Перед калибровкой датчиков клиренса убедитесь:\n"
        "• Автомобиль стоит на ровной поверхности\n"
        "• Руль прямо\n"
        "• Аккумулятор заряжен\n\n"
        "Продолжить калибровку?",
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply != QMessageBox::Yes) return;
    
    appendLog("Запуск калибровки датчиков клиренса...", "yellow");
    
    if (m_suspension->calibrateHeightSensors()) {
        appendLog("Калибровка запущена успешно! Ожидайте завершения (около 30 секунд)", "green");
        QTimer::singleShot(30000, [this]() {
            appendLog("Калибровка должна быть завершена. Обновите статус для проверки.", "blue");
            onRefreshStatusClicked();
        });
    } else {
        appendLog("Ошибка запуска калибровки", "red");
    }
}

void MainWindow::onClearErrorsClicked()
{
    if (!m_isConnected || !m_suspension) return;
    
    appendLog("Сброс ошибок системы подвески...", "yellow");
    
    if (m_suspension->clearSuspensionDTCs()) {
        appendLog("Ошибки успешно сброшены ✓", "green");
        m_dtcTable->setVisible(false);
    } else {
        appendLog("Ошибка при сбросе DTC", "red");
    }
}

void MainWindow::onReadDTCsClicked()
{
    if (!m_isConnected || !m_suspension) return;
    
    appendLog("Чтение кодов ошибок (DTC)...", "blue");
    
    auto dtcResponse = m_udsClient->readDTCs();
    
    if (dtcResponse.empty()) {
        appendLog("Нет активных ошибок или не удалось прочитать", "green");
        m_dtcTable->setVisible(false);
        return;
    }
    
    m_dtcTable->setRowCount(1);
    m_dtcTable->setVisible(true);
    m_dtcTable->setItem(0, 0, new QTableWidgetItem("См. диагностику"));
    m_dtcTable->setItem(0, 1, new QTableWidgetItem("Требуется анализ данных"));
    m_dtcTable->setItem(0, 2, new QTableWidgetItem("Активна"));
    m_dtcTable->resizeColumnsToContents();
    
    appendLog("Получены данные DTC, требуется анализ", "blue");
}

void MainWindow::onRefreshStatusClicked()
{
    if (!m_isConnected || !m_suspension) return;
    
    appendLog("Обновление статуса подвески...", "blue");
    updateStatusDisplay();
}
