#ifndef ReportPlan_H
#define ReportPlan_H

#include <QWidget>
#include <unordered_map>

#include "qcustomplot.h"
#include "../AxisCoord/waycoord.h"
#include "../FileData/dataprofile.h"
#include "../instrument.h"

//Ситуация на пути
class ReportPlan : public QObject
{
    Q_OBJECT
public:

    explicit ReportPlan(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent = nullptr);

private slots:

    void setup_customplot();  //Инициализация и настройка кастомплот
    void load_profdata();//Отрисовка 0 графика это лингия от начала и доконца графика
    void set_border();

private:

    QCustomPlot* customplot_ = nullptr;
    QCPGraph* Gr_object_ = nullptr;
    DataProfile* dataprofile_= nullptr;
    WayCoord* x_axis_ = nullptr;

    //Примитивы
    std::map<uint32_t, QCPItemPixmap*> situation_;

    static constexpr double base_ = 90;
    static constexpr double base_y_slop = 20;

};

#endif // ReportPlan_H
