#include "imageprocessor.h"
#include <QImage>
#include <algorithm>
#include <limits>

ImageProcessor::ImageProcessor(QObject *parent) : QObject(parent)
{
}

QPixmap ImageProcessor::fromUint16Array(const uint16_t *data, int width, int height)
{
    if (!data || width <= 0 || height <= 0) {
        return QPixmap();
    }

    QImage image(width, height, QImage::Format_Grayscale8);
    if (image.isNull()) {
        qWarning("Failed to create QImage.");
        return QPixmap();
    }

    uint16_t minVal = std::numeric_limits<uint16_t>::max();
    uint16_t maxVal = std::numeric_limits<uint16_t>::min();
    long numPixels = width * height;
    for (long i = 0; i < numPixels; ++i) {
        if (data[i] < minVal) minVal = data[i];
        if (data[i] > maxVal) maxVal = data[i];
    }

    double range = maxVal - minVal;
    if (range <= 0) range = 1.0;

    for (int y = 0; y < height; ++y) {
        const uint16_t* scanLine16 = data + y * width;
        uchar* scanLine8 = image.scanLine(y);
        for (int x = 0; x < width; ++x) {
            uint16_t originalValue = scanLine16[x];
            auto mappedValue = static_cast<uchar>(((originalValue - minVal) * 255.0) / range);
            scanLine8[x] = mappedValue;
        }
    }

    return QPixmap::fromImage(image);
}



QVector<int> ImageProcessor::calculateHistogram(const uint16_t *data, long count, int bins)
{
    if (!data || count <= 0 || bins <= 0) {
        return QVector<int>();
    }

    uint16_t minVal = std::numeric_limits<uint16_t>::max();
    uint16_t maxVal = std::numeric_limits<uint16_t>::min();
    for (long i = 0; i < count; ++i) {
        if (data[i] < minVal) minVal = data[i];
        if (data[i] > maxVal) maxVal = data[i];
    }

    QVector<int> histogram(bins, 0);
    double range = maxVal - minVal;
    if (range <= 0) range = 1.0;

    double binWidth = range / bins;
    for (long i = 0; i < count; ++i) {
        int binIndex = static_cast<int>((data[i] - minVal) / binWidth);
        if (binIndex >= bins) binIndex = bins - 1;
        if (binIndex < 0) binIndex = 0;
        histogram[binIndex]++;
    }

    return histogram;
}



QPixmap ImageProcessor::fromUint16Array(const uint16_t *data, int width, int height, int windowWidth, int windowLevel)
{
    if (!data || width <= 0 || height <= 0) {
        return QPixmap();
    }

    QImage image(width, height, QImage::Format_Grayscale8);
    if (image.isNull()) {
        qWarning("Failed to create QImage.");
        return QPixmap();
    }

    double lowerBound = windowLevel - windowWidth / 2.0;
    double upperBound = windowLevel + windowWidth / 2.0;
    double range = upperBound - lowerBound;
    if (range <= 0) range = 1.0;

    for (int y = 0; y < height; ++y) {
        const uint16_t* scanLine16 = data + y * width;
        uchar* scanLine8 = image.scanLine(y);
        for (int x = 0; x < width; ++x) {
            uint16_t originalValue = scanLine16[x];
            if (originalValue <= lowerBound) {
                scanLine8[x] = 0;
            } else if (originalValue >= upperBound) {
                scanLine8[x] = 255;
            } else {
                scanLine8[x] = static_cast<uchar>(((originalValue - lowerBound) * 255.0) / range);
            }
        }
    }
    return QPixmap::fromImage(image);
}
