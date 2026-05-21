#include "instrument.h"
#include <QSvgRenderer>
#include <QPainter>

QPixmap Instrument::setSVGRender(const QString& svg)
{
    if (svg.isEmpty()) {
        return QPixmap();
    }
    QSvgRenderer renderer;
    if (!renderer.load(svg.toUtf8()) || !renderer.isValid()) {
        return QPixmap();
    }
    QPixmap temp(renderer.defaultSize());
    temp.fill(Qt::transparent);
    QPainter painter(&temp);
    renderer.render(&painter);
    painter.end();
    return temp;
}

QPointF Instrument::setPointGraF(double key, double value)
{
    QPointF pos;
    pos.setX(key);
    pos.setY(value / 1000);
    return pos;
}

//Изменение цвета картинки при выделении
QPixmap Instrument::Videlenie(const QPixmap& t, QColor gh)
{
    QImage img = t.toImage();
    for (int x = 0; x < img.width(); ++x)
    {
        for (int y = 0; y < img.height(); ++y)
        {
            if (img.pixelColor(x, y).alpha() > 0)
               img.setPixelColor(x, y, gh);
        }
    }
    return QPixmap::fromImage(img);
}

QPixmap Instrument::povort(const QPixmap& px, int angle){
    QTransform m;
    m.rotate(angle);
    return px.transformed(m);
}
