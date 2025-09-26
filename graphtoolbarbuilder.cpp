#include "graphtoolbarbuilder.h"
#include <QMainWindow>
#include <QMenu>
#include <QWidgetAction>
#include <QGridLayout>
#include <QPushButton>
#include <QColorDialog>
#include <QGuiApplication>
#include <QScreen>
#include <QMouseEvent>
#include <QApplication>
#include <QPainter>
#include <QWidgetAction>


GraphToolBarBuilder::GraphToolBarBuilder(QMainWindow *parent)

{
    m_parentWindow = parent;
    m_toolBar =new QToolBar(parent);
    createMenus();
    m_isPickingColor = false;
    m_customColorIndex = 0;

}

QToolBar *GraphToolBarBuilder::buildToolBar()
{
    return m_toolBar;
}

void GraphToolBarBuilder::createMenus()
{
    connect(m_toolBar->addAction("矩形"),&QAction::triggered,this,&GraphToolBarBuilder::onRectangleTriggered);
    m_toolBar->addSeparator();
}

void GraphToolBarBuilder::onRectangleTriggered()
{
    qDebug()<<"onRectangleTriggered";
    emit rectangleToolTriggered();
}
