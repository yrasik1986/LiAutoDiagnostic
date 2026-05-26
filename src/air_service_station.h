#ifndef AIR_SERVICE_STATION_H
#define AIR_SERVICE_STATION_H
#include <QPushButton>
#include <QLabel>


#include <QWidget>

class AirServiceStation : public QWidget
{
    Q_OBJECT

public:
    explicit AirServiceStation(QWidget *parent = nullptr);

private slots:
    void onTestCompressor();
    void onTestLeak();
    void onPurgeSystem();
    void onCalibrate();

private:
    void setupUI();
    
    QPushButton* m_testCompressorBtn;
    QPushButton* m_testLeakBtn;
    QPushButton* m_purgeBtn;
    QPushButton* m_calibrateBtn;
    QLabel* m_statusLabel;
};

#endif // AIR_SERVICE_STATION_H
