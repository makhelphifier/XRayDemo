#include "histogramwidget.h"
#include <QPainter>
#include <QPaintEvent>
#include <QPainter>
#include <QPaintEvent>
#include <algorithm>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QSlider>
#include <QLabel>
#include <QGroupBox>
#include "histogramcanvas.h"

HistogramWidget::HistogramWidget(QWidget *parent) : QWidget(parent)
{
    setMinimumWidth(220);

    m_widthSlider = new QSlider(Qt::Horizontal);
    m_levelSlider = new QSlider(Qt::Horizontal);
    m_widthLabel = new QLabel("N/A");
    m_levelLabel = new QLabel("N/A");
    m_canvas = new HistogramCanvas(this);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->addWidget(m_canvas);


    QFormLayout *formLayout = new QFormLayout();
    formLayout->addRow("窗宽:", m_widthSlider);
    formLayout->addRow("WW:", m_widthLabel);
    formLayout->addRow("窗位:", m_levelSlider);
    formLayout->addRow("WL:", m_levelLabel);
    mainLayout->addLayout(formLayout);

    connect(m_widthSlider, &QSlider::valueChanged, this, [this](int value){
        m_widthLabel->setText(QString::number(value));
        emit windowWidthChanged(value);
    });
    connect(m_levelSlider, &QSlider::valueChanged, this, [this](int value){
        m_levelLabel->setText(QString::number(value));
        emit windowLevelChanged(value);
    });
}


void HistogramWidget::setRange(int min, int max)
{
    int range = max - min;
    m_widthSlider->setRange(1, range);
    m_levelSlider->setRange(min, max);

    m_widthSlider->setValue(range);
    m_levelSlider->setValue(min + range / 2);
}

void HistogramWidget::setHistogramData(const QVector<int> &data)
{
    m_canvas->setData(data);

}

void HistogramWidget::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);
}
