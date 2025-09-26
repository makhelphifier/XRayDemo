#ifndef HISTOGRAMWIDGET_H
#define HISTOGRAMWIDGET_H

#include <QWidget>

class QSlider;
class QLabel;
class HistogramCanvas;

class HistogramWidget : public QWidget
{
    Q_OBJECT
public:
    explicit HistogramWidget(QWidget *parent = nullptr);
    void setRange(int min, int max);
public slots:
    void setHistogramData(const QVector<int>& data);

protected:
    void paintEvent(QPaintEvent *event) override;

signals:
    void windowWidthChanged(int width);
    void windowLevelChanged(int level);

private:
    QVector<int> m_histogramData;
    QSlider *m_widthSlider;
    QSlider *m_levelSlider;
    QLabel *m_widthLabel;
    QLabel *m_levelLabel;
    HistogramCanvas *m_canvas;

};

#endif // HISTOGRAMWIDGET_H
