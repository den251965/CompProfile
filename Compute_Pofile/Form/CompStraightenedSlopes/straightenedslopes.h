#ifndef StraightenedSlopes_H
#define StraightenedSlopes_H

#include <QWidget>
#include <unordered_map>

#include "qcustomplot.h"
#include "../AxisCoord/waycoord.h"
#include "../FileData/dataprofile.h"
#include "../instrument.h"

//Ситуация на пути


class StraightenedSlopes : public QObject
{
    Q_OBJECT
public:
    explicit StraightenedSlopes(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent = nullptr);


private slots:

    void setup_customplot();  //Инициализация и настройка кастомплот
    void load_profdata();//Отрисовка 0 графика это лингия от начала и доконца графика
    void load_straightenedslopes();//Отрисовка уклонов
    void clearing_text();// удаление лейблов

private:

    QCustomPlot* customplot_ = nullptr;
    QCPGraph* Gr_object_ = nullptr;
    QCPGraph* Gr_delta_ = nullptr;
    QCPGraph* Gr_gr_ = nullptr;
    DataProfile* dataprofile_= nullptr;
    WayCoord* x_axis_ = nullptr;

    //Примитивы
    std::vector<QCPItemText*> ukls_;
    std::vector<QCPItemText*> lens_;

};

#endif // StraightenedSlopes_H
