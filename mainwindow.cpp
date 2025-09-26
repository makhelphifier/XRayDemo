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
#include <QFile>
#include <QDataStream>
#include <vector>

#include "histogramwidget.h"
#include <QResizeEvent>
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
    QAction *openArrayAction = new QAction(tr("打开数组..."), this);
    fileMenu->addAction(openAction);
    fileMenu->addAction(openArrayAction);

    GraphToolBarBuilder* toolBarBuilder = new GraphToolBarBuilder(this);
    this->addToolBar(toolBarBuilder->buildToolBar());
    m_view->viewport()->installEventFilter(this);

    m_histogramWidget = new HistogramWidget(m_view);
    m_histogramWidget->show();

    connect(toolBarBuilder,&GraphToolBarBuilder::rectangleToolTriggered,this,&MainWindow::enterRectangleDrawingMode);
    connect(openAction, &QAction::triggered, this, &MainWindow::openImage);
    connect(openArrayAction, &QAction::triggered, this, &MainWindow::openArray);
    connect(m_histogramWidget, &HistogramWidget::windowWidthChanged, this, &MainWindow::updateWindowWidth);
    connect(m_histogramWidget, &HistogramWidget::windowLevelChanged, this, &MainWindow::updateWindowLevel);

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
    if (watched == m_view->viewport()) {
        if (m_currentMode == DrawRectangle) {
            if (event->type() == QEvent::MouseButtonPress) {
                QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
                if (mouseEvent->button() == Qt::LeftButton) {
                    QPointF scenePos = m_view->mapToScene(mouseEvent->pos());
                    qDebug() << "[MousePress] pos =" << mouseEvent->pos()
                             << " scenePos =" << scenePos;
                    if (!m_isDrawing) {
                        m_startPoint = scenePos;
                        m_isDrawing = true;
                        m_currentRectItem = new QGraphicsRectItem();
                        m_currentRectItem->setPen(QPen(Qt::red, 2));
                        m_scene->addItem(m_currentRectItem);
                        qDebug() << "  -> start drawing rect at" << m_startPoint;
                    } else {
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
                    return true;
                }
            }
            else if (event->type() == QEvent::MouseMove) {
                if (m_isDrawing && m_currentRectItem) {
                    QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
                    QPointF currentPoint = m_view->mapToScene(mouseEvent->pos());
                    QRectF rect(m_startPoint, currentPoint);
                    m_currentRectItem->setRect(rect.normalized());
                    qDebug() << "[MouseMove] current =" << currentPoint
                             << " rect =" << rect.normalized();
                    return true;
                }
            }
            else if (event->type() == QEvent::MouseButtonRelease) {
                QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
                QPointF scenePos = m_view->mapToScene(mouseEvent->pos());
                qDebug() << "[MouseRelease] pos =" << mouseEvent->pos()
                         << " scenePos =" << scenePos;
            }
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::openArray()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("打开 uint16 数组文件"), "", tr("二进制文件 (*.bin *.raw);;所有文件 (*)"));
    if (fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, tr("读取错误"), tr("无法打开文件: %1").arg(file.errorString()));
        return;
    }

    QByteArray fileContent = file.readAll();
    file.close();
    const int width = 512;
    const int height = 512;
    const int expectedSize = width * height * sizeof(uint16_t);
    if (fileContent.size() != expectedSize) {
        QMessageBox::warning(this, tr("文件大小错误"),
                             tr("文件大小 (%1 bytes) 与预期的 %2x%3 图像 (%4 bytes) 不符。")
                                 .arg(fileContent.size()).arg(width).arg(height).arg(expectedSize));
        return;
    }
    const uint16_t* arrayData = reinterpret_cast<const uint16_t*>(fileContent.constData());
    QPixmap pixmap = ImageProcessor::fromUint16Array(arrayData, width, height);

    if (!pixmap.isNull()) {
        m_pixmapItem->setPixmap(pixmap);
        m_view->fitInView(m_pixmapItem, Qt::KeepAspectRatio);
        qDebug() << "成功从数组文件创建并显示图像。";
    } else {
        QMessageBox::critical(this, tr("转换失败"), tr("无法将数组数据转换为图像。"));
    }

    long numPixels = width * height;
    if (numPixels == 0) return;
    m_imageData.resize(numPixels);
    memcpy(m_imageData.data(), fileContent.constData(), fileContent.size());

    uint16_t minVal = m_imageData[0];
    uint16_t maxVal = m_imageData[0];
    for(long i = 1; i < numPixels; ++i) {
        if (m_imageData[i] < minVal) minVal = m_imageData[i];
        if (m_imageData[i] > maxVal) maxVal = m_imageData[i];
    }
    m_histogramWidget->setRange(minVal, maxVal);
    m_windowWidth = maxVal - minVal;
    m_windowLevel = minVal + m_windowWidth / 2;
    updateImageDisplay();
    QVector<int> histogram = ImageProcessor::calculateHistogram(m_imageData.data(), numPixels);
    m_histogramWidget->setHistogramData(histogram);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    if (m_histogramWidget) {
        QSize viewSize = m_view->viewport()->size();
        QSize widgetSize = m_histogramWidget->size();
        int margin = 10;
        int x = margin;
        int y = viewSize.height() - widgetSize.height() - margin;

        m_histogramWidget->move(x, y);
    }
}

void MainWindow::updateWindowWidth(int width)
{
    m_windowWidth = width;
    updateImageDisplay();
}

void MainWindow::updateWindowLevel(int level)
{
    m_windowLevel = level;
    updateImageDisplay();
}

void MainWindow::updateImageDisplay()
{
    if (m_imageData.isEmpty()) {
        return;
    }
    const int width = 512;
    const int height = 512;
    QPixmap pixmap = ImageProcessor::fromUint16Array(m_imageData.data(), width, height, m_windowWidth, m_windowLevel);
    if (!pixmap.isNull()) {
        m_pixmapItem->setPixmap(pixmap);
    }
}





