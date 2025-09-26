#include "mainwindow.h"

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QGraphicsLineItem>
#include <QGraphicsLineItem>
#include <QFileDialog>
#include <QMenuBar>
#include <QMessageBox>
#include "graphtoolbarbuilder.h"
#include <QGraphicsRectItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_currentMode(NoMode), m_currentRectItem(nullptr), m_isDrawing(false)
{
    m_scene = new QGraphicsScene(this);
    m_pixmapItem = new QGraphicsPixmapItem();
    m_scene->addItem(m_pixmapItem);
    m_view = new QGraphicsView(m_scene);
    m_view->setRenderHint(QPainter::Antialiasing);
    m_view->setRenderHint(QPainter::SmoothPixmapTransform);
    m_view->setDragMode(QGraphicsView::ScrollHandDrag);

    setCentralWidget(m_view);
    resize(800, 600);

    QMenu *fileMenu = menuBar()->addMenu(tr("&文件"));
    QAction *openAction = new QAction(tr("&打开..."), this);
    fileMenu->addAction(openAction);
    GraphToolBarBuilder* toolBarBuilder = new GraphToolBarBuilder(this);
    this->addToolBar(toolBarBuilder->buildToolBar());
    m_view->viewport()->installEventFilter(this);
    connect(toolBarBuilder,&GraphToolBarBuilder::rectangleToolTriggered,this,&MainWindow::enterRectangleDrawingMode);
    connect(openAction, &QAction::triggered, this, &MainWindow::openImage);
}

void MainWindow::enterRectangleDrawingMode()
{
    if (m_pixmapItem->pixmap().isNull()) {
        QMessageBox::warning(this, tr("提示"), tr("请先打开一张图片，再进行绘制。"));
        return;
    }
    qDebug()<<"enterRectangleDrawingMode";
    m_currentMode = DrawRectangle;
    m_isDrawing = false;

    m_view->setDragMode(QGraphicsView::NoDrag);
    m_view->viewport()->setCursor(Qt::CrossCursor);
}

MainWindow::~MainWindow()
{
}

void MainWindow::wheelEvent(QWheelEvent *event)
{
    const double scaleFactor = 1.15;
    if (event->angleDelta().y() > 0) {
        m_view->scale(scaleFactor, scaleFactor);
    } else {
        m_view->scale(1.0 / scaleFactor, 1.0 / scaleFactor);
    }
}
void MainWindow::openImage()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("打开图片"), "", tr("图片文件 (*.png *.jpg *.bmp)"));
    if (!fileName.isEmpty()) {
        QPixmap pixmap(fileName);
        if (!pixmap.isNull()) {
            m_pixmapItem->setPixmap(pixmap);
            m_view->fitInView(m_pixmapItem, Qt::KeepAspectRatio);
        }
    }
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    // 只处理来自 m_view 视口的事件
    if (watched == m_view->viewport()) {
        // 只在矩形绘制模式下处理
        if (m_currentMode == DrawRectangle) {
            // 处理鼠标按下事件
            if (event->type() == QEvent::MouseButtonPress) {
                QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
                if (mouseEvent->button() == Qt::LeftButton) {
                    QPointF scenePos = m_view->mapToScene(mouseEvent->pos());
                    qDebug() << "[MousePress] pos =" << mouseEvent->pos()
                             << " scenePos =" << scenePos;

                    if (!m_isDrawing) {
                        // 第一次点击：开始绘制
                        m_startPoint = scenePos;
                        m_isDrawing = true;
                        m_currentRectItem = new QGraphicsRectItem();
                        m_currentRectItem->setPen(QPen(Qt::red, 2));
                        m_scene->addItem(m_currentRectItem);
                        qDebug() << "  -> start drawing rect at" << m_startPoint;
                    } else {
                        // 第二次点击：完成绘制
                        QPointF endPoint = m_view->mapToScene(mouseEvent->pos());
                        QRectF rect(m_startPoint, endPoint);
                        if (m_currentRectItem) {
                            m_currentRectItem->setRect(rect.normalized());
                            qDebug() << "  -> finish drawing rect =" << rect.normalized();
                        }

                        m_isDrawing = false;
                        m_currentMode = NoMode;
                        m_view->viewport()->setCursor(Qt::ArrowCursor);
                        m_view->setDragMode(QGraphicsView::ScrollHandDrag);
                        m_currentRectItem = nullptr;
                    }

                    return true; // 事件已处理，不再向下传递
                }
            }
            // 处理鼠标移动事件
            else if (event->type() == QEvent::MouseMove) {
                if (m_isDrawing && m_currentRectItem) {
                    QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
                    QPointF currentPoint = m_view->mapToScene(mouseEvent->pos());
                    QRectF rect(m_startPoint, currentPoint);
                    m_currentRectItem->setRect(rect.normalized());
                    qDebug() << "[MouseMove] current =" << currentPoint
                             << " rect =" << rect.normalized();
                    return true; // 事件已处理
                }
            }
            // 处理鼠标释放事件（加日志看看）
            else if (event->type() == QEvent::MouseButtonRelease) {
                QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
                QPointF scenePos = m_view->mapToScene(mouseEvent->pos());
                qDebug() << "[MouseRelease] pos =" << mouseEvent->pos()
                         << " scenePos =" << scenePos;
            }
        }
    }
    // 对于其他事件，调用基类的默认处理
    return QMainWindow::eventFilter(watched, event);
}














