#ifndef CAR_VISUALIZATION_H
#define CAR_VISUALIZATION_H

#include <QWidget>
#include <array>

class CarVisualization : public QWidget
{
    Q_OBJECT

public:
    explicit CarVisualization(QWidget *parent = nullptr);
    
    void setHeights(const std::array<int, 4>& heights);
    void setJackModeActive(bool active);
    
    QSize sizeHint() const override { return QSize(600, 300); }
    QSize minimumSizeHint() const override { return QSize(400, 200); }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void drawCarBody(QPainter& painter);
    void drawWheels(QPainter& painter);
    void drawHeightIndicators(QPainter& painter);
    void drawJackModeIndicator(QPainter& painter);
    
    std::array<int, 4> m_heights;
    bool m_jackModeActive;
};

#endif // CAR_VISUALIZATION_H