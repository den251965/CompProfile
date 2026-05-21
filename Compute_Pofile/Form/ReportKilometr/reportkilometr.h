#ifndef ReportKilometr_H
#define ReportKilometr_H

#include <QWidget>
#include <unordered_map>

#include "qcustomplot.h"
#include "../AxisCoord/waycoord.h"
#include "../FileData/dataprofile.h"
#include "../instrument.h"

//Ситуация на пути
class ReportKilometr : public QObject
{
    Q_OBJECT
public:

    explicit ReportKilometr(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent = nullptr);

private slots:

    void setup_customplot();  //Инициализация и настройка кастомплот
    void set_kilometr();
    void set_pikets();
    void set_border();

private:

    QCustomPlot* customplot_ = nullptr;
    QCPGraph* Gr_object_ = nullptr;
    DataProfile* dataprofile_= nullptr;
    WayCoord* x_axis_ = nullptr;

    //Примитивы
    std::map<uint32_t, QCPItemPixmap*> situation_;

    static constexpr double base_ = 80;

};

#endif // ReportKilometr_H
