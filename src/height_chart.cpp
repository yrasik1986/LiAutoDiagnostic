#include "height_chart.h"
#include <QPainter>
#include <QDateTime>

HeightChart::HeightChart(QWidget *parent) : QWidget(parent), m_recording(false)
{
    setMinimumHeight(250);
}

void HeightChart::addDataPoint(const std::array<int, 4>& heights)
{
    if (!m_recording) return;
    HeightDataPoint point;
    point.timestamp = QDateTime::currentMSecsSinceEpoch();
    point.fl = heights[0];
    point.fr = heights[1];
    point.rl = heights[2];
    point.rr = heights[3];
    m_data.append(point);
    update();
}

void HeightChart::setRecording(bool enabled)
{
    m_recording = enabled;
    update();
}

void HeightChart::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(rect(), Qt::white);
    painter.drawText(rect(), Qt::AlignCenter, "График высот (запись данных)");
    if (m_recording) {
        painter.setPen(Qt::red);
        painter.drawText(10, 20, "🔴 ЗАПИСЬ...");
    }
}
