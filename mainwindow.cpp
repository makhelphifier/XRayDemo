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
#include "graphtoolbarbuilder.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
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
    connect(toolBarBuilder,&GraphToolBarBuilder::rectangleToolTriggered,this,&MainWindow::enterRectangleDrawingMode);
    connect(openAction, &QAction::triggered, this, &MainWindow::openImage);
}

void MainWindow::enterRectangleDrawingMode()
{
    qDebug()<<"enterRectangleDrawingMode";
    m_currentMode = DrawRectangle;
    m_view->viewport()->setCursor(Qt::CrossCursor);
    m_view->setDragMode(QGraphicsView::NoDrag);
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

