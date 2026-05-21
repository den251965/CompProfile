#ifndef PROFILEPROCESSING_H
#define PROFILEPROCESSING_H

#include <QObject>
#include <QMessageBox>
#include "qcustomplot.h"
#include "../FileData/dataprofile.h"
#include "../AxisCoord/waycoord.h"
#include "../Scaled/keymovescaled.h"
#include "../instrument.h"
#include "object_contextmenu.h"
#include "picborderway.h"

//Разметка объектов на пути

class ObjectProcessing : public QObject
{
    Q_OBJECT

public:

    struct PicsObjectWay {
        QPointer<QCPItemLine> line = nullptr; //линия от точки до картинки профиля
        QPointer<QCPItemPixmap> pic = nullptr; //Основная картинка
        QPointer<QCPItemPixmap> dob_pic = nullptr; //Добавочная картинка
        QPointer<QCPItemText> label = nullptr; //надпись к объекту
        QPointer<QCPItemText> waycoord = nullptr; //путейская координата объекта
        const SPR_Object* spr_obj = nullptr;
        bool isSelected = false;

        // Запрещаем копирование
        PicsObjectWay(const PicsObjectWay&) = delete;
        PicsObjectWay& operator=(const PicsObjectWay&) = delete;

        // Разрешаем перемещение
        PicsObjectWay(PicsObjectWay&&) = default;
        PicsObjectWay& operator=(PicsObjectWay&&) = default;

        PicsObjectWay() = default;
        PicsObjectWay(QCustomPlot* customplot, uint32_t key, const SPR_Object *spr_obj);

        ~PicsObjectWay();

        void Clear();
        void SetSelect(bool sel = false);
        void SetPic(bool sel = false);
        void SetDobPic();
    };

    struct ObjectCluster {
        const OperatorPoint* metka = nullptr;
        double startX = 0;  //начало куста
        double endX = 0;  //конец куста
        QSet<uint64_t> object; // ключи объектов
        int baseShift = 0; //стартовое смещение

        bool operator<(const ObjectCluster& other) const {
            return metka < other.metka;
        }

        bool isEmpty() const {
            return object.isEmpty();
        }
    };

    enum TypeItem {
        type_object = 0,
        type_apply_metka,
        type_operator_metka,
        type_referencepoint,
        type_line,
    };
    Q_ENUM(TypeItem)


    explicit ObjectProcessing(DataProfile* dataprofile, QCustomPlot* customplot, KeyMoveScaled* scaled, WayCoord* x_axis_, QObject *parent = nullptr);
    ~ObjectProcessing();

    void update_all_objectway_lable();// Обновление путевой координаты объекта на пути

signals:

    void Created_piketaje(uint64_t id, int km, int m);
    void Created_objectway(QSet<uint64_t>& obj);
    void Deleted_objectway(QSet<uint64_t>& obj);
    void Created_mover_piketaje();

private slots:

    bool showConfirmationDialog(const ReferencePoint* referencepoint, QWidget* parent = nullptr);
    void cleanup();

    void setup_customplot();//настройка кастомплота отображения в customplot
    void setup_axiswaycoord();//Загрузка данных
    void setup_tracer();//Установки трассировки
    void load_signal_movrment();//Загрузка сигналов

    void SetupKeyTracer(QMouseEvent *event);//установка трасеров
    QCPAbstractItem* SearchCurrentSelect(const QPoint& checkPoint);
    void mousePress(QMouseEvent *event);//кнопка действия
    void LoadContexMenu(QCPAbstractItem *item, QMouseEvent *event);// контекстное меню(правая кнопка
    void LeftPress(QMouseEvent *event);// левая кнопка

    void colorSelected(QCPAbstractItem* item); //Выделение цветом объеков
    void clearCurrentSelected();//Снимаем выделение объекта
    void ObjectSelected(uint64_t key, bool sel = false); //Выделение объекта
    void ObjectSearch(uint64_t key, bool sel = false); //Выделение объекта

    void LoadDataProfilGraf();//Начальная загрузка профиля в кастомплот данных из фаила
    void StartWindow();//Стартовое окно    

    void AllOPProfPoints();// Загрузка опорных отметок профиля
    QCPItemText* SetReferencePoint(const ReferencePoint *point);//Опорная отметка профиля

    void AllLineBorder();//Загрузка границ пути
    void SetBorder(const BorderWay* item);//Создание границы пути
    void DeletterBorder(uint8_t id);//обновление положения границ
    void UpdaterAllBorder();//обновление границ при перемещении

    void AllObjectWay();// Загрузка всех  объектов
    void SetObjectWay(uint32_t key, const ObjectWay& item);//Наносим объект на профиль
    void SetupBaseElement(uint32_t key, const SPR_Object *type);//Установка базовых элементов объекта
    void SetupAboveProfileElements(uint32_t key, const SPR_Object *type);//Объект над профилем
    void SetupBelowProfileElements(uint32_t key);//Объект под профилем
    void CreateAdditionalPixmap(uint32_t key, const SPR_Object *type);//нанесение доп картинки
    void SetupDataPixLoad(uint32_t key, const ObjectWay& item);//Загрузка данных в отображение объекта
    void SetupPixCoord(uint32_t key, const ObjectWay& item);

    double CompbaseShift(ObjectCluster& prev, ObjectCluster& next);
    void SetCluster(const ObjectWay& item, const SPR_Object* type);//Добавление объекта в класте
    void AllCompCluster();//Расчет и верхнего и нижнего мапов кластеров
    void SetCompClusterS(QMap<double, ObjectCluster>& clusters, double y);//Расчет границ всей заданной мапы кластеров/*
    void CalculateBorderCluster(ObjectCluster& cluster);//Расчет насчет границы 1-го заданного куста
    void setPosObjecWayCluster(ObjectCluster& cluster, double y);// Расстановка положения картинок 1-го заданного куста

    void AllOperatorPoints();// Загрузка всех отметок оператора
    void LoadDataoperattorPoint(const std::map<uint64_t, OperatorPoint> &operator_points, std::unordered_map<uint64_t, QCPItemText*>& lables); //Начальная загрузка в кастомплот меток ПРОИЗВОЛЬНЫХ оператора
    QCPItemText* SetOperatorPointItem(const OperatorPoint& item);// Загрузка лейбла к метки оператора

    void created_apply_operpoint(QCPItemTracer* tracer_profile);

    void delete_object(QCPAbstractItem* item);//Удаление объекта из графика и данных
    void delete_object_of_id(int64_t id);// по  ид
    void cluster_delete_object(double syscoor, uint64_t key, const SPR_Object *type);//Удаление объекта из кластера
    void delete_piketag(uint64_t id);
    void delete_lablereference_point(uint64_t id);
    void delete_reference_point_of_obj(uint64_t id);//Удаление опорной отметки п оид объекта
    void delete_reference_point(uint64_t id); //Удаление опорной отметки по ид

    void delete_object_isempyty_claster(QMap<double, ObjectCluster>& clusters, double syscoor, uint64_t key, double y);
    void delete_cluster(QMap<double, ObjectCluster>& clusters, double syscoor);
    void delete_apply_point(QCPAbstractItem* item);//Удаление произвольной отметки
    void updating_piketaje(uint64_t id, int km, int m);
    void upd_referencepoint(const ReferencePoint* referencepoint, const ObjectWay* obj_way, double reference);
    void updating_referencepoint(QCPAbstractItem* item, double reference);
    void updating_reference(QCPAbstractItem* item, double reference);
    void create_objectway(QCPAbstractItem* item, QString lable, uint8_t side_id, uint32_t spr_obj_way_id, uint64_t length, QString lable_begin, QString lable_end);

    void update_objectway_lable(PicsObjectWay& obj, uint64_t key);// Обновление путевой координаты объекта на пути

    void all_update();//при вводе удалении опорной отметки профиля надо поднимать или опускать графики и все объекты
    void update_operator_point_item(double old_key, const OperatorPoint& newpoint, QCPItemText* gr_point);
    void update_operator_point(const std::map<uint64_t, OperatorPoint>& op, std::unordered_map<uint64_t, QCPItemText*>& lable_operatorpoint);

    void StartTrackingMovement(QCPAbstractItem* pixmapItem);//старт отслеживания перемещения при перетаскивании кнопки мыши
    void MoveMetk(QMouseEvent *event);//Перетаскивание мыши
    void ReleseMetk(QMouseEvent *event);//Отпускание кнопки мыши

    void updateDistance(QMouseEvent *event);//смещение
    void linemover(QCPItemLine *&line, QCPGraphData* plotIterator);
    const QSet<uint64_t> Claster_mover(double old, double newkey, QMap<double, ObjectCluster>& clustersj);//перемещение кластеров
    void Compute_point_mov(const OperatorPoint *newpoint, double syscoor);//проврка и пермещение  с ОПОРНОЙ ТОЧКОЙ ее объектов
    void Compute_point_mov_of_objway(uint64_t newpoint, double syscoor);//проврка и пермещение  с  ОБЪКТОМ  ее объектов
    void Compute_childpoint(QSet<uint64_t>& objs, int64_t delta, QMap<double, ObjectCluster>& clusters, double y);//Запуск пересчета концов длинных объектов
    QSet<uint64_t> Updater_situation(const QSet<uint64_t> &gener, QSet<uint64_t>& child);

    void delete_border(uint8_t id);//удаление границы
    void created_border(uint8_t id_spr, uint64_t id_obj);//Создание границы

private:

    QCustomPlot* customplot_ = nullptr;
    DataProfile* dataprofile_ = nullptr;

    QCPGraph* Gr_profil_= nullptr;//График профиля
    QCPGraph* Gr_metoper_ = nullptr;//Метки оператора
    QCPGraph* Gr_opprofil_ = nullptr;//Опорные отметки
    QCPItemTracer* tracer_operatorpoint_ = nullptr;//Трасер по отбитым меткам оператора
    QCPItemTracer* tracer_profile_ = nullptr;//Трасер по профилю
    KeyMoveScaled* scaled_ = nullptr;
    WayCoord* x_axis_ = nullptr;

    //Примитивы

    std::unordered_map<double, size_t> indexer_profile_; //ключ syscoor

    std::unordered_map<uint64_t, QCPItemText*> lable_apply_operatorpoint_;
    std::unordered_map<uint64_t, QCPItemText*> lable_operatorpoint_;
    std::unordered_map<uint64_t, QCPItemText*> lable_referencepoint_;

    std::unordered_map<uint64_t, PicsObjectWay> pic_objectway_;
    uint64_t selectedwayobj_ = INT_MAX;

    constexpr static int32_t angle = 270;// Угол поворота

    QMap<double, ObjectCluster> above_clusters_; //Над профилем   ключ syscoor
    QMap<double, ObjectCluster> below_clusters_; //Под профилем   ключ syscoor

    constexpr static double clusterSpacing_ = 32000.0; // размер выделяемый под картинку в кусте
    constexpr static double ySpacing_ = 15000.0;// расстояние от профиля до картинки

    constexpr static double delta_x_operpoint_ = 10000;//расстояние при котром мы спамим новую произвольную точку, мм;

    const OperatorPoint* currentmovepoint_ = nullptr;//для расчета расстояния

    QCPItemText* cornerText_ = nullptr;
    QCPItemLine *begin_ = nullptr;
    QCPItemLine *end_ = nullptr;

    std::unordered_map<uint64_t, std::unique_ptr<PicBorderWay>> line_border_; //Границы пути

    template<typename T>
    void clearprimitive(T *&pixmapItem);
};

#endif // PROFILEPROCESSING_H
