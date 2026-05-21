#ifndef STASIONWAY_H
#define STASIONWAY_H

#include <QWidget>
#include <unordered_map>

#include "qcustomplot.h"
#include "../AxisCoord/waycoord.h"
#include "../FileData/dataprofile.h"
#include "../instrument.h"

//Ситуация на пути


class StasionWay : public QObject
{
    Q_OBJECT
public:
    explicit StasionWay(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent = nullptr);

    void Delete_selected_object_way(QSet<uint64_t>& obj);//Удаление по сигналу  разметки
    void Create_selected_object_way(QSet<uint64_t>& obj);//Нанесение по сигналу с разметки

private slots:

    void setup_customplot();  //Инициализация и настройка кастомплот
    void load_profdata();//Отрисовка 0 графика это лингия от начала и доконца графика
    void load_Objects();
    void load_ObjectWay(const ObjectWay *item);

    void setQCPItemPixmap(const ObjectWay* item);
    QPixmap setSVGRender(const QString& svg);
    QPixmap lengtPix(uint32_t id_type, double lng);

    void removeQCPItemPixmap(uint32_t key);
    void Delete_All();

    void drawPattern61(QPainter &p, int width);
    void drawPattern62(QPainter &p, int width);
    void drawPattern63(QPainter &p, int width);
    void drawPattern64(QPainter &p, int width);

private:

    const QMap<int8_t, double> delta_y_{{0, -6.0}, {1, -14.0}, {-1, 5}}; //смещение по y
    QCustomPlot* customplot_ = nullptr;
    QCPGraph* Gr_object_ = nullptr;
    DataProfile* dataprofile_= nullptr;
    WayCoord* x_axis_ = nullptr;

    //Примитивы
    std::map<uint32_t, QCPItemPixmap*> situation_;

};

#endif // STASIONWAY_H
