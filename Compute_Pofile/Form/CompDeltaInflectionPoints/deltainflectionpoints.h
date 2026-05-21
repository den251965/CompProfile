#ifndef DeltaInflectionPoints_H
#define DeltaInflectionPoints_H

#include <QWidget>
#include <unordered_map>

#include "qcustomplot.h"
#include "../AxisCoord/waycoord.h"
#include "../FileData/dataprofile.h"
#include "../instrument.h"

//Ситуация на пути


class DeltaInflectionPoints : public QObject
{
    Q_OBJECT
public:
    explicit DeltaInflectionPoints(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent = nullptr);

private slots:

    void setup_customplot();  //Инициализация и настройка кастомплот
    void load_profdata();//Отрисовка 0 графика это лингия от начала и доконца графика

    void all_deltarezults();//отрисовка всех отклонений

private:

    QCustomPlot* customplot_ = nullptr;
    QCPGraph* Gr_object_ = nullptr;
    QCPGraph* Gr_delta_ = nullptr;
    DataProfile* dataprofile_= nullptr;
    WayCoord* x_axis_ = nullptr;

};

#endif // DeltaInflectionPoints_H
