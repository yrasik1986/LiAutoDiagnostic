#include "car_visualization.h"
#include <QPainter>
#include <QPainterPath>
#include <cmath>

CarVisualization::CarVisualization(QWidget *parent)
    : QWidget(parent)
    , m_heights{0, 0, 0, 0}
    , m_jackModeActive(false)
{
    setMinimumHeight(250);
}

void CarVisualization::setHeights(const std::array<int, 4>& heights)
{
    m_heights = heights;
    update();
}

void CarVisualization::setJackModeActive(bool active)
{
    m_jackModeActive = active;
    update();
}

void CarVisualization::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(240, 248, 255));
    
    drawCarBody(painter);
    drawWheels(painter);
    drawHeightIndicators(painter);
    drawJackModeIndicator(painter);
}

void CarVisualization::drawCarBody(QPainter& painter)
{
    int w = width(), h = height();
    int bodyStartX = w * 0.15, bodyEndX = w * 0.85, bodyY = h * 0.4, bodyHeight = h * 0.25;
    
    painter.setBrush(QBrush(QColor(52, 73, 94)));
    painter.setPen(QPen(QColor(44, 62, 80), 2));
    QPainterPath bodyPath;
    bodyPath.addRoundedRect(bodyStartX, bodyY, bodyEndX - bodyStartX, bodyHeight, 15, 15);
    
    int roofStartX = w * 0.35, roofEndX = w * 0.65, roofY = h * 0.3, roofHeight = h * 0.15;
    bodyPath.addRoundedRect(roofStartX, roofY, roofEndX - roofStartX, roofHeight, 10, 10);
    painter.drawPath(bodyPath);
    painter.fillPath(bodyPath, QBrush(QColor(52, 73, 94)));
    
    painter.setBrush(QBrush(QColor(52, 152, 219)));
    painter.drawRect(roofStartX + 5, roofY + 5, (roofEndX - roofStartX) / 2 - 8, roofHeight - 10);
    painter.drawRect(roofStartX + (roofEndX - roofStartX) / 2 + 3, roofY + 5, (roofEndX - roofStartX) / 2 - 8, roofHeight - 10);
    
    painter.setBrush(QBrush(QColor(241, 196, 15)));
    painter.drawEllipse(bodyStartX - 5, bodyY + bodyHeight / 2 - 8, 12, 16);
    painter.setBrush(QBrush(QColor(231, 76, 60)));
    painter.drawEllipse(bodyEndX - 7, bodyY + bodyHeight / 2 - 8, 12, 16);
}

void CarVisualization::drawWheels(QPainter& painter)
{
    int w = width(), h = height(), wheelRadius = 25;
    QPoint wheelsPos[4] = {{w * 0.20, h * 0.62}, {w * 0.80, h * 0.62}, {w * 0.20, h * 0.62}, {w * 0.80, h * 0.62}};
    
    painter.setBrush(QBrush(QColor(0, 0, 0)));
    painter.setPen(QPen(QColor(80, 80, 80), 2));
    for (int i = 0; i < 4; i++) {
        painter.drawEllipse(wheelsPos[i], wheelRadius, wheelRadius);
        painter.setBrush(QBrush(QColor(120, 120, 120)));
        painter.drawEllipse(wheelsPos[i], wheelRadius - 8, wheelRadius - 8);
        painter.setBrush(QBrush(QColor(200, 200, 200)));
        painter.drawEllipse(wheelsPos[i], wheelRadius - 14, wheelRadius - 14);
        painter.setBrush(QBrush(QColor(0, 0, 0)));
    }
}

void CarVisualization::drawHeightIndicators(QPainter& painter)
{
    int w = width(), h = height();
    QPoint positions[4] = {{w * 0.12, h * 0.35}, {w * 0.88, h * 0.35}, {w * 0.12, h * 0.70}, {w * 0.88, h * 0.70}};
    QString labels[4] = {"FL", "FR", "RL", "RR"};
    
    for (int i = 0; i < 4; i++) {
        QColor color = (m_heights[i] < 120) ? QColor(231, 76, 60) : (m_heights[i] < 160) ? QColor(241, 196, 15) : QColor(46, 204, 113);
        painter.setBrush(QBrush(color));
        painter.setPen(QPen(Qt::black, 1));
        painter.drawRoundedRect(positions[i].x() - 30, positions[i].y() - 15, 60, 30, 5, 5);
        painter.setPen(QPen(Qt::white));
        painter.setFont(QFont("Arial", 9, QFont::Bold));
        painter.drawText(positions[i].x() - 25, positions[i].y() + 4, QString("%1: %2 mm").arg(labels[i]).arg(m_heights[i]));
    }
}

void CarVisualization::drawJackModeIndicator(QPainter& painter)
{
    if (!m_jackModeActive) return;
    int w = width(), h = height();
    painter.setPen(QPen(QColor(231, 76, 60), 3));
    painter.setBrush(QBrush(QColor(231, 76, 60, 50)));
    painter.drawRoundedRect(10, 10, w - 20, h - 20, 10, 10);
    painter.setPen(QPen(QColor(231, 76, 60)));
    painter.setFont(QFont("Arial", 14, QFont::Bold));
    painter.drawText(rect(), Qt::AlignCenter, "⚠️ JACK MODE ACTIVE ⚠️\nПодвеска заблокирована");
}
