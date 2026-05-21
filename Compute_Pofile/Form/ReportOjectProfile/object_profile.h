#ifndef REPORTOQBJECTPROFILE_H
#define REPORTOQBJECTPROFILE_H

#include <QObject>
#include <QMessageBox>
#include "qcustomplot.h"
#include "../FileData/dataprofile.h"
#include "../AxisCoord/waycoord.h"
#include "../Scaled/keymovescaled.h"
#include "../instrument.h"

//Разметка объектов на пути

class ReportObjectProfile : public QObject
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
    };
    Q_ENUM(TypeItem)


    explicit ReportObjectProfile(DataProfile* dataprofile, QCustomPlot* customplot, KeyMoveScaled* scaled, WayCoord* x_axis_, QObject *parent = nullptr);
    ~ReportObjectProfile();

    void StartWindow();//Стартовое окно

private slots:

    void cleanup();

    void name_lable_report();//Имя графика отчета

    void setup_customplot();//настройка кастомплота отображения в customplot
    void setup_axiswaycoord();//Загрузка данных

    void LoadDataProfilGraf();//Начальная загрузка профиля в кастомплот данных из фаила      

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

private:

    QCustomPlot* customplot_ = nullptr;
    DataProfile* dataprofile_ = nullptr;

    QCPGraph* Gr_profil_= nullptr;//График профиля
    KeyMoveScaled* scaled_ = nullptr;
    WayCoord* x_axis_ = nullptr;

    std::unordered_map<uint64_t, PicsObjectWay> pic_objectway_;

    constexpr static int32_t angle = 270;// Угол поворота

    QMap<double, ObjectCluster> above_clusters_; //Над профилем   ключ syscoor
    QMap<double, ObjectCluster> below_clusters_; //Под профилем   ключ syscoor

    constexpr static double clusterSpacing_ = 32000.0; // размер выделяемый под картинку в кусте
    constexpr static double ySpacing_ = 2000.0;// расстояние от профиля до картинки

    template<typename T>
    void clearprimitive(T *&pixmapItem);
};

#endif // REPORTOQBJECTPROFILE_H
