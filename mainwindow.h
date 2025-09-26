#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

// 前向声明，可以减少头文件的编译依赖
class QGraphicsView;
class QGraphicsScene;
class QGraphicsPixmapItem;
class QWheelEvent;
class QMouseEvent;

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
    // 声明我们将要重写的鼠标滚轮事件处理函数
    void wheelEvent(QWheelEvent *event) override;
private slots:
    void openImage(); // 用于打开图片的槽函数
private:
    QGraphicsScene *m_scene; // 用于存放图形项的场景
    QGraphicsView *m_view;   // 用于显示场景的视图
    QGraphicsPixmapItem *m_pixmapItem; // 用于显示图像的图形项
    void enterRectangleDrawingMode();
    DrawingMode m_currentMode;
};
#endif // MAINWINDOW_H
