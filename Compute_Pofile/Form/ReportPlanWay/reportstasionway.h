#ifndef ReportStasionWay_H
#define ReportStasionWay_H

#include <QWidget>
#include <unordered_map>

#include "qcustomplot.h"
#include "../AxisCoord/waycoord.h"
#include "../FileData/dataprofile.h"
#include "../instrument.h"

//Ситуация на пути
class ReportStasionWay : public QObject
{
    Q_OBJECT
public:

    explicit ReportStasionWay(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent = nullptr);

private slots:

    void setup_customplot();  //Инициализация и настройка кастомплот
    void load_profdata();//Отрисовка 0 графика это лингия от начала и доконца графика
    void load_Objects();
    void load_ObjectWay(const ObjectWay *item, uint64_t id_min, uint64_t id_max);
    bool is_BorderWay(const ObjectWay *item, uint64_t id_min, uint64_t id_max);

    void setQCPItemPixmap(const ObjectWay* item);
    QPixmap setSVGRender(const QString& svg);
    QPixmap lengtPix(uint32_t id_type, double lng);

    void removeQCPItemPixmap(uint32_t key);

    void drawPattern61(QPainter &p, int width);
    void drawPattern62(QPainter &p, int width);
    void drawPattern63(QPainter &p, int width);
    void drawPattern64(QPainter &p, int width);

private:

    QCustomPlot* customplot_ = nullptr;
    QCPGraph* Gr_object_ = nullptr;
    DataProfile* dataprofile_= nullptr;
    WayCoord* x_axis_ = nullptr;

    //Примитивы
    std::map<uint32_t, QCPItemPixmap*> situation_;

    const QMap<int8_t, double> delta_y_{{0, 289.0}, {1, 280.0}, {-1, 303.0}}; //смещение по y
    static constexpr double base_ = 300;

};

#endif // ReportStasionWay_H
