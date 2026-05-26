#ifndef HEIGHT_CHART_H
#define HEIGHT_CHART_H

#include <QWidget>
#include <QVector>
#include <array>

struct HeightDataPoint {
    qint64 timestamp;
    int fl, fr, rl, rr;
};

class HeightChart : public QWidget
{
    Q_OBJECT

public:
    explicit HeightChart(QWidget *parent = nullptr);
    void addDataPoint(const std::array<int, 4>& heights);
    void setRecording(bool enabled);
    bool isRecording() const { return m_recording; }
    QVector<HeightDataPoint> getData() const { return m_data; }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVector<HeightDataPoint> m_data;
    bool m_recording;
};

#endif // HEIGHT_CHART_H