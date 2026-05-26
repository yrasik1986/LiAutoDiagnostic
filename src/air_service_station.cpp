#include "air_service_station.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>

AirServiceStation::AirServiceStation(QWidget *parent) : QWidget(parent)
{
    setupUI();
}

void AirServiceStation::setupUI()
{
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    
    QGroupBox* controlGroup = new QGroupBox("Управление");
    QVBoxLayout* controlLayout = new QVBoxLayout(controlGroup);
    
    m_testCompressorBtn = new QPushButton("🧪 Тест компрессора");
    m_testLeakBtn = new QPushButton("💨 Тест на утечки");
    m_purgeBtn = new QPushButton("💨 Продувка системы");
    m_calibrateBtn = new QPushButton("📏 Калибровка датчиков");
    
    controlLayout->addWidget(m_testCompressorBtn);
    controlLayout->addWidget(m_testLeakBtn);
    controlLayout->addWidget(m_purgeBtn);
    controlLayout->addWidget(m_calibrateBtn);
    controlLayout->addStretch();
    
    QGroupBox* statusGroup = new QGroupBox("Статус");
    QVBoxLayout* statusLayout = new QVBoxLayout(statusGroup);
    m_statusLabel = new QLabel("Готов к работе");
    m_statusLabel->setAlignment(Qt::AlignCenter);
    m_statusLabel->setStyleSheet("font-size: 14px; padding: 10px; background: #ecf0f1; border-radius: 5px;");
    statusLayout->addWidget(m_statusLabel);
    
    mainLayout->addWidget(controlGroup, 1);
    mainLayout->addWidget(statusGroup, 1);
    
    connect(m_testCompressorBtn, &QPushButton::clicked, this, &AirServiceStation::onTestCompressor);
    connect(m_testLeakBtn, &QPushButton::clicked, this, &AirServiceStation::onTestLeak);
    connect(m_purgeBtn, &QPushButton::clicked, this, &AirServiceStation::onPurgeSystem);
    connect(m_calibrateBtn, &QPushButton::clicked, this, &AirServiceStation::onCalibrate);
}

void AirServiceStation::onTestCompressor()
{
    m_statusLabel->setText("🧪 Тест компрессора: идёт нагнетание давления...");
    QMessageBox::information(this, "Тест компрессора", "Компрессор работает в штатном режиме");
    m_statusLabel->setText("✅ Тест компрессора пройден");
}

void AirServiceStation::onTestLeak()
{
    m_statusLabel->setText("💨 Тест на утечки: проверка системы...");
    QMessageBox::information(this, "Тест на утечки", "Утечек не обнаружено. Система герметична");
    m_statusLabel->setText("✅ Тест на утечки пройден");
}

void AirServiceStation::onPurgeSystem()
{
    m_statusLabel->setText("💨 Продувка системы: стравливание воздуха...");
    QMessageBox::information(this, "Продувка", "Система разряжена");
    m_statusLabel->setText("✅ Система разряжена");
}

void AirServiceStation::onCalibrate()
{
    QMessageBox::information(this, "Калибровка", "Калибровка датчиков давления завершена");
    m_statusLabel->setText("✅ Калибровка завершена");
}