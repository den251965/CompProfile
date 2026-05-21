#ifndef ProfileMrkProcessing_H
#define ProfileMrkProcessing_H

#include <QObject>
#include <QMessageBox>
#include "qcustomplot.h"
#include "../FileData/dataprofile.h"
#include "../AxisCoord/waycoord.h"
#include "../Scaled/keymovescaled.h"
#include "../instrument.h"
#include "profile_contextmenu.h"


//Разметка объектов на пути

class ProfileMrkProcessing : public QObject
{
    Q_OBJECT

public:

    explicit ProfileMrkProcessing(DataProfile* dataprofile, QCustomPlot* customplot, KeyMoveScaled* scaled, WayCoord* x_axis_, QObject *parent = nullptr);
    ~ProfileMrkProcessing();

signals:

    void Deleted_profile(QSet<uint64_t>& obj);

private slots:

    void cleanup();

    void setup_customplot();//настройка кастомплота отображения в customplot
    void setup_axiswaycoord();//Загрузка данных
    void setup_tracer();//Установки трассировки

    void setup_pushbutton();//Настройка кнопки
    void automatic_markup();//Действие по кнопке

    void load_signal_movrment();//Загрузка сигналов

    void SetupKeyTracer(QMouseEvent *event);//установка трасеров
    QCPItemPixmap* SearchCurrentSelect(const QPoint &checkPoint);
    void mousePress(QMouseEvent *event);//кнопка действия
    void LoadContexMenu(QCPItemPixmap *item, QMouseEvent *event);// контекстное меню(правая кнопка
    void LeftPress(QCPItemPixmap *item);// левая кнопка

    void delete_mark(QCPItemPixmap *item);
    void all_delete_mark();

    void LoadDataProfilGraf();//Начальная загрузка профиля в кастомплот данных из фаила
    void StartWindow();//Стартовое окно
    void AllInflectionPoints();//Начальная загрузка разметки профиля
    void SetInflectionPoint(const SlopesPoint *item);////Нанесение точки профиля
    void CreatedInflectionPoint(QCPItemTracer *tracer_profile);//Создание точки разметки профиля



//    void StartTrackingMovement(QCPAbstractItem* pixmapItem);//старт отслеживания перемещения при перетаскивании кнопки мыши
    void MoveMetk(QMouseEvent *event);//Перетаскивание мыши
    void ReleseMetk(QMouseEvent *event);//Отпускание кнопки мыши

private:

    QCustomPlot* customplot_ = nullptr;
    DataProfile* dataprofile_ = nullptr;

    QCPGraph* Gr_profil_ = nullptr;//График профиля
    QCPGraph* Gr_infpoints_ = nullptr;//Метки оператора

    QCPItemTracer* tracer_profile_ = nullptr;//Трасер по профилю
    WayCoord* x_axis_ = nullptr;

    //Примитивы
    KeyMoveScaled* scaled_ = nullptr;

    static const QString metka_;
    QPixmap sel_metka_;
    QPixmap unc_metka_;
    QPixmap mov_metka_;
    QCPItemPixmap* curentselect_ = nullptr;

    std::map<uint64_t, QCPItemPixmap*> metks_;

    std::unordered_map<double, size_t> indexer_profile_; //ключ syscoor    

    constexpr static double delta_x_operpoint_ = 10000;//расстояние при котром мы спамим новую произвольную точку, мм;

    QCPItemPixmap* movepoint_ = nullptr;

    QPushButton* button_ = nullptr;

    template<typename T>
    void clearprimitive(T *&pixmapItem);
};

#endif // ProfileMrkProcessing_H
