#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "imageprocessor.h"
class HistogramWidget;
class QGraphicsView;
class QGraphicsScene;
class QGraphicsPixmapItem;
class QWheelEvent;
class QMouseEvent;
class QGraphicsRectItem;
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    enum DrawingMode {
        NoMode,
        DrawText,
        DrawLine,
        DrawPolyline,
        DrawRectangle,
        DrawEllipse,
        DrawArc,
        DrawPolygon
    };
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void wheelEvent(QWheelEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void openImage();
    void openArray();
    void updateWindowWidth(int width);
    void updateWindowLevel(int level);
private:
    QGraphicsScene *m_scene;
    QGraphicsView *m_view;
    QGraphicsPixmapItem *m_pixmapItem;
    void enterRectangleDrawingMode();
    DrawingMode m_currentMode;
    void updateImageDisplay();
    QPointF m_startPoint;
    QGraphicsRectItem *m_currentRectItem;
    bool m_isDrawing;
    HistogramWidget *m_histogramWidget;
    QVector<uint16_t> m_imageData;
    int m_windowWidth;
    int m_windowLevel;
};
#endif // MAINWINDOW_H
