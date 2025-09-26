#ifndef IMAGEPROCESSOR_H
#define IMAGEPROCESSOR_H

#include <QObject>
#include <QPixmap>
#include <vector>

class ImageProcessor : public QObject
{
    Q_OBJECT
public:
    explicit ImageProcessor(QObject *parent = nullptr);

    /**
     * @brief 将 uint16 数组转换为 8位灰度 QPixmap
     * @param data 原始 uint16 像素数据指针
     * @param width 图像宽度
     * @param height 图像高度
     * @return 转换后的 QPixmap
     */
    static QPixmap fromUint16Array(const uint16_t* data, int width, int height);


    /**
     * @brief 从 uint16 数组计算直方图
     * @param data 原始 uint16 像素数据指针
     * @param count 像素总数
     * @param bins 要划分的区间数量（例如 256）
     * @return 一个 QVector，每个元素代表一个区间的像素数量
     */
    static QVector<int> calculateHistogram(const uint16_t* data, long count, int bins = 256);


    /**
     * @brief 使用窗宽(WW)和窗位(WL)将 uint16 数组转换为 8位灰度 QPixmap
     * @param data 原始 uint16 像素数据指针
     * @param width 图像宽度
     * @param height 图像高度
     * @param windowWidth 窗宽
     * @param windowLevel 窗位
     * @return 转换后的 QPixmap
     */
    static QPixmap fromUint16Array(const uint16_t* data, int width, int height, int windowWidth, int windowLevel);


    // static QPixmap fromFloat32Array(const float* data, int width, int height);
};

#endif // IMAGEPROCESSOR_H
