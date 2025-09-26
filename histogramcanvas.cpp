#include "histogramcanvas.h"
#include <QPainter>
#include <algorithm>
HistogramCanvas::HistogramCanvas(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(80);
}

void HistogramCanvas::setData(const QVector<int> &data)
{
    m_data = data;
    update();
}

void HistogramCanvas::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(rect(), Qt::black);

    if (m_data.isEmpty()) {
        return;
    }

    int maxCount = *std::max_element(m_data.constBegin(), m_data.constEnd());
    if (maxCount == 0) return;

    painter.setPen(QColor(220, 220, 220));
    int binCount = m_data.size();
    float barWidth = (float)width() / binCount;

    for (int i = 0; i < binCount; ++i) {
        float barHeight = (float)m_data[i] / maxCount * height();
        painter.drawLine(QPointF(i * barWidth, height()), QPointF(i * barWidth, height() - barHeight));
    }
}
