#ifndef CurvesProcessing_H
#define CurvesProcessing_H

#include <QObject>
#include <QMessageBox>
#include "qcustomplot.h"
#include "../FileData/dataprofile.h"
#include "../AxisCoord/waycoord.h"
#include "../Scaled/keymovescaled.h"
#include "../instrument.h"
#include "curves_contextmenu.h"
#include "objectcurve.h"


//Разметка объектов на пути

class CurvesProcessing : public QObject
{
    Q_OBJECT

public:

    enum Type {
        CURVE =0,
        UROVEN,
    };

    explicit CurvesProcessing(Type type, DataProfile* dataprofile, QCustomPlot* customplot, KeyMoveScaled* scaled, WayCoord* x_axis_, QObject *parent = nullptr);
    ~CurvesProcessing();

signals:

//    void Deleted_profile(QSet<uint64_t>& obj);

private slots:

    void cleanup();

    void setup_customplot();//настройка кастомплота отображения в customplot
    void setup_axiswaycoord();//Загрузка данных
//    void setup_tracer();//Установки трассировки

    void setup_pushbutton();//Настройка кнопки
    void automatic_markup();//Действие по кнопке

    void load_signal_movrment();//Загрузка сигналов

//    void SetupKeyTracer(QMouseEvent *event);//установка трасеров
//    QCPItemPixmap* SearchCurrentSelect(const QPoint &checkPoint);

    void LoadContexMenu(QCPItemPixmap *item, QMouseEvent *event);// контекстное меню(правая кнопка
//    void LeftPress(QCPItemPixmap *item);// левая кнопка

    void delete_mark(QCPItemPixmap *item);
    void all_delete_mark();

    void LoadDataPlanGraf();//Начальная загрузка профиля в кастомплот данных из фаила
    void StartWindow();//Стартовое окно
    void AllCurvePoints();//Начальная загрузка разметки кривых
    void SetCurvePoint(const Curve *item);//Нанесение точки профиля
//    void CreatedCurvePoint(QCPItemTracer *tracer_profile);//Создание точки разметки профиля

    void mousePress(QMouseEvent *event);//кнопка действия
    void MoveMetk(QMouseEvent *event);//Перетаскивание мыши
    void ReleseMetk(QMouseEvent *event);//Отпускание кнопки мыши

private:

    Type type_;
    QCustomPlot* customplot_ = nullptr;
    DataProfile* dataprofile_ = nullptr;

    QCPGraph* Gr_plan_ = nullptr;//График кривизны
    QCPGraph* Gr_plan_sr_ = nullptr;//График средней кривизны
    QCPGraph* Gr_curve_ = nullptr;//Метки оператора
    QCPItemTracer* tracer_profile_ = nullptr;//Трасер по профилю
    WayCoord* x_axis_ = nullptr;

    //Примитивы
    KeyMoveScaled* scaled_ = nullptr;

    ObjectCurve* curentselect_ = nullptr;

    std::map<uint64_t, std::unique_ptr<ObjectCurve>> metks_;

    std::unordered_map<double, size_t> indexer_profile_; //ключ syscoor    

    constexpr static double delta_x_operpoint_ = 10000;//расстояние при котром мы спамим новую произвольную точку, мм;

    QCPItemPixmap* movepoint_ = nullptr;

    QPushButton* button_ = nullptr;
};

#endif // CurvesProcessing_H
