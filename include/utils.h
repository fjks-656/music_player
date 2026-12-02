#ifndef UTILS_H
#define UTILS_H

#include <QString>
#include <QPixmap>
#include <QPainter>
#include <QPainterPath>
#include <QStyle>
#include <QApplication>
#include <QColor>

/**
 * @brief 通过路径获取封面QPixmap
 * @param address 图片地址
 * @param size 大小，不填默认图片大小
 * @note 如果路径不存在，或路径为"default"则使用默认封面
 * @return 获取的QPixmap
 */
inline QPixmap getCoverByAddress(QString address, QSize size = QSize())
{
    QPixmap cover = QPixmap(address);
    if (cover.isNull() or address == "default")
    {
        if (address != "default")
            qDebug() << "song cover fail to load, file name:" << address;
        cover = QPixmap(":/image/default_cover.png");
    }
    if (!size.isNull())
        cover = cover.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    return cover;
}

/**
 * @brief 将毫秒数转换为 mm:ss 格式的时间字符串
 * @param milliseconds 总毫秒数
 * @return 格式化后的时间字符串
 */
inline QString MsToMMSS(qint64 milliseconds)
{
    int totalSeconds = milliseconds / 1000;

    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;

    return QString("%1:%2")
        .arg(minutes, 2, 10, QLatin1Char('0'))
        .arg(seconds, 2, 10, QLatin1Char('0'));
}

/**
 * @brief 获取内置图形库中的icon,并重绘颜色
 * @param pixmapType 内置图形库中的icon
 * @param targetColor 重绘的颜色
 * @return 生成的QPixmap
 */
inline QPixmap recolorStyleIcon(QStyle::StandardPixmap pixmapType, const QColor &targetColor, int size = 64)
{
    // 获取 QStyle 的内置图标并转换为 QPixmap
    QIcon originalIcon = QApplication::style()->standardIcon(pixmapType);
    QPixmap pixmap = originalIcon.pixmap(QSize(size, size));

    // 使用 QPainter 进行颜色重绘
    QPainter painter(&pixmap);
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(pixmap.rect(), targetColor);
    painter.end();

    // 返回重绘后的新图标
    return pixmap;
}

/**
 * @brief 给指定QPixmap加上圆角
 * @param radius 圆角px
 * @return 生成的QPixmap
 */
inline QPixmap createRoundedPixmap(const QPixmap &source, int radius)
{
    if (source.isNull())
        return QPixmap();

    QPixmap result(source.size());
    result.fill(Qt::transparent); // 填充透明背景

    QPainter painter(&result);
    painter.setRenderHint(QPainter::Antialiasing);          // 开启抗锯齿
    painter.setRenderHint(QPainter::SmoothPixmapTransform); // 平滑变换

    // 创建圆角矩形路径
    QPainterPath path;
    path.addRoundedRect(0, 0, source.width(), source.height(), radius, radius);

    // 设置裁剪区域
    painter.setClipPath(path);

    // 绘制原图
    painter.drawPixmap(0, 0, source);
    painter.end();

    return result;
}

#endif // UTILS_H