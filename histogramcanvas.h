#ifndef HISTOGRAMCANVAS_H
#define HISTOGRAMCANVAS_H

#include <QWidget>
#include <QVector>

class HistogramCanvas : public QWidget
{
    Q_OBJECT
public:
    explicit HistogramCanvas(QWidget *parent = nullptr);

public slots:
    void setData(const QVector<int>& data);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVector<int> m_data;
};

#endif // HISTOGRAMCANVAS_H
