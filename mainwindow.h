#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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
private slots:
    void openImage();
private:
    QGraphicsScene *m_scene;
    QGraphicsView *m_view;
    QGraphicsPixmapItem *m_pixmapItem;
    void enterRectangleDrawingMode();
    DrawingMode m_currentMode;

    QPointF m_startPoint;
    QGraphicsRectItem *m_currentRectItem;
    bool m_isDrawing;
};
#endif // MAINWINDOW_H
