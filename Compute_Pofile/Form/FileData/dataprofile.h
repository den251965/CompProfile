#ifndef DATAPROFILE_H
#define DATAPROFILE_H

#include <QObject>
#include <QDebug>
#include <unordered_map>
#include <profile.h>
#include "StructDataFile.h"
#include "bdconnector.h"
#include "../../../TableFilemodel/tablemod.h"

#include "loaderdatafile.h"
#include "saverdatafile.h"
#include "set"
#include "../instrument.h"

class DataProfile : public QObject
{
        Q_OBJECT

public:    

    explicit DataProfile(const DataFiles* current_file, QObject* parent);
    ~DataProfile();

    void ClearData();

    struct CompareProf {
        bool operator()(const Profile* a, const Profile* b) const {
            double sa = a->syscoor;
            double sb = b->syscoor;

            if (std::abs(sa - sb) < 1e-9) {
                return a->id < b->id;
            }
            return sa < sb;
        }
    };

    //Компаратор, для сета отметок разметок профиля
    struct CompareSlopesPointBySyscoor {
        bool operator()(const SlopesPoint* a, const SlopesPoint* b) const {
            return CompareProf()(a->profile, b->profile);
        }
    };

    //Компаратор, для сета опорных отметок
    struct CompareBySyscoor {
        bool operator()(const ReferencePoint* a, const ReferencePoint* b) const {
            return CompareProf()(
                        a->objectway->operatorpoint->profile,
                        b->objectway->operatorpoint->profile
                    );
        }
    };

    //получение  данных с возможностью редактирования
    static std::unordered_map<uint8_t, Operatorpoint_type>& getUploadSprOperatorpoint();
    static std::unordered_map<int8_t, SPR_Side>& getUploadSprSide();
    static std::unordered_map<uint32_t, SPR_Object>& getUploadSprObject();
    static std::vector<Profile>& getUploadProfile();
    static std::map<uint64_t, OperatorPoint>& getUploadOperatorPoint();
    static std::map<uint64_t, OperatorPoint>& getUploadApplyOperatorpoint();
    static std::unordered_map<uint64_t, ObjectWay>& getUploadObjectWay();
    static CurrentAnchorPoint& getUploadCurrentAnchorPoint();
    static std::unordered_map<uint64_t, ReferencePoint>& getUploadReferencePoint();
    static std::set<const ReferencePoint*, CompareBySyscoor>& getUploadsort_referencepoint();
    static std::set<const SlopesPoint*, CompareSlopesPointBySyscoor>& getUploadsort_slopespoints();
    static std::unordered_map<uint64_t, SlopesPoint>& getUpload_slopespoints();
    static std::unordered_map<int8_t, SPR_BorderWay>& getUploadSPRBorderWay();
    static std::map<int8_t, BorderWay>& getUploadBorderWay();
    static std::map<uint64_t, Curve>& getUploadCurves();
    QString name_label(); // название графика

    //получение всех константных данных
    static const std::unordered_map<int8_t, SPR_Side>& getSprSide(); //Справочник сторонности
    static const std::unordered_map<uint32_t, SPR_Object>& getSprObject();//Справочник типов объектов
    static const std::vector<Profile>& Getprof();//Получение наших векторов для нанесения на график и работы с ними)
    static const std::map<uint64_t, OperatorPoint>& GetApplyoperatorpoint();//Получение произв отметок оператора
    static const std::map<uint64_t, OperatorPoint>& Getoperatorpoint();//получение всех данных меток оператора
    static const std::unordered_map<uint64_t, ObjectWay>& GetObjectWay();//Получение всех данных по объектам
    static const std::unordered_map<uint64_t, ReferencePoint>& GetReferencePoint();// получение всех опорных отметок
    static const CurrentAnchorPoint* GetCurrentAnchorPoint();//Получение пикетажа
    static const std::set<const SlopesPoint *, CompareSlopesPointBySyscoor>& Getsort_SlopesPoints();// получение точек спрямленных отметок в сете
    static const std::unordered_map<uint64_t, SlopesPoint>& get_slopespoints();//получение точек спрямленных отметок в мапе
    static const std::unordered_map<int8_t, SPR_BorderWay>& getSPRBorderWay();// Справочник границ пути
    static const std::map<int8_t, BorderWay>& getBorderWay();//Границы пути
    static const std::map<uint64_t, Curve> &getCurves();//Кривые

    //получение константных указателей итемов по ид
    static const Operatorpoint_type* GetOperatorpoint_type(int8_t id);//Получение типа метки оператора
    static const SPR_Object* GetSPR_Object(uint32_t spr_obj_id);//Получение данных объекта из справочника
    static const SPR_Side* GetSPR_Side(uint8_t spr_side_id);//Получение данных сторонности
    static const Profile* GetItemProfile(uint64_t id);//Получение итема профиля
    static const OperatorPoint* GetOperatorPoint(uint64_t id);//получение метки оператора( во время проезда) кроме произвольной
    static const OperatorPoint* GetApplyePoint(uint64_t id);//Получение произвольной метки оператора
    static const ObjectWay* GetObgectWay(uint64_t object_id);//Получение объекта по ид
    static const ReferencePoint* GetReferencePoint(uint64_t id);//поиск опорной отметки по ид
    static const SPR_BorderWay* GetSPR_BorderWay(uint8_t spr_side_id);//Получение данных типов границ
    static const BorderWay* Get_BorderWay(uint8_t id);//Получение границы
    static std::tuple<uint64_t, uint64_t> Min_Max_Border();//начало и конец пути(ид профиля)

    //Спец функции
    //данные профиля
    size_t GetLenItemProf(double length, size_t index_pofile);//поик индекса(для объектов с длинной от начала к длинне
    void input_prof(QCPGraphDataContainer &t, uint64_t start = 0);//запоминаем точки на графике

    //Произвольная пользовательская отметка
    const OperatorPoint* setApplyOperatorPoint(size_t index_pofile);//создание произв отметки оператора поиндексу профиля
    const OperatorPoint* updateApplyOperatorPoint(uint64_t id, size_t index_pofile);//Обновление произв отметки оператора поиндексу профиля
    void DeleteApplyePoint(uint64_t id);  //Удаление произв точки

    //объекты пути
    const ObjectWay* setObjectWay(uint32_t spr_obj_id, uint8_t spr_side_id, QString label, uint64_t op_point,
                                  uint64_t pr_metka, double length = 0, bool parent = false, size_t index_pofile = INT_MAX, uint32_t id = INT_MAX); //создание объекта
    static ObjectWay* GetUpdateObject(uint32_t id);//Получение объекта для редактирования
    const ObjectWay* SetParent(uint32_t parent, uint32_t begin, uint32_t end); //связывание родителя и начало и конца
    void DelObject(uint32_t id); // Удаление объекта
    void ClearObjectWaBorderWay(uint32_t id); // Удаление границы к объекту
    void SetObjectWayBorderWay(uint32_t id, const BorderWay* border);// Установка границы к объекту

    //пикетаж
    void setPiketaje(uint64_t id, int km, int m);// Новый пикетаж
    void DeletePiketaje();//Удаление пикетажа
    void SaveBeginEndFile(int km, int m, int km_1, int m_1);//Обновление границ фаилов

    //Опорная отметка профиля
    const ReferencePoint* GetIdObjectWay(uint64_t obj_way);//Поиск по ид объекта
    const ReferencePoint* GetObjectWay(const ObjectWay *obj_way);//Поиск объекта
    const ReferencePoint* GetOperatorpointrReferencePoint(const OperatorPoint *opert);//Поиск опорной отметки по отметки оператора
    const ReferencePoint* GetClusterReferencePoint(const ObjectWay *obj_way);//поиск опорной отметки по объекту для ВСЕГО кластера кластеру, через отметку оператора
    const ReferencePoint* GetObgectReferencePoint(uint64_t object_id);//поиск опорной отметки по объекту
    const ReferencePoint* SetUpdateReferencePoint(uint64_t id, const ObjectWay* obj_way, double point_op);//редактирование опрной отметки профиля
    const ReferencePoint* SetCreatedReferencePoint(const ObjectWay* obj_way, double point_op);//Создание новой опрной отметки профиля
    void DeleteReferencePoint(uint64_t id);//Удаление опрной отметки

    //Границы пути
    uint32_t DeleteBorderWayUpProile(int8_t id);
    void DeleteBorderWay(int8_t id);
    const BorderWay* CreatedBorderWay(uint8_t id_spr, uint64_t id_obj);
    bool GetFilingin(int8_t id_spr);//проверяем свободны ли границы, в пределах ид справочника(2 границы)
    int8_t GetKey(int8_t id_spr);//получение свободного ид п оид справочника
    static uint32_t GetDopLength();// предел мин длинны

    //Разметка
    const SlopesPoint* SetCreatedSlopesPoint(size_t index_pofile);//Создание новой точки разметки профиля
    static const SlopesPoint* GetSlopesPoint(uint64_t id) ;//получение точки разметки
    static SlopesPoint* GetUpdatedSlopesPoint(uint64_t id);//получение точки разметки с возможностью редактирования ее
    bool GetDeleteSlopesPoint(uint64_t id);//обновление точки
    void ComputeMoverSlopesPointProfile(Profile& old, Profile& newp, SlopesPoint* item);//Перемещение точки уклона
    const SlopesPoint* SetMoverSlopesPoint(uint64_t id, size_t index_pofile);//обновление при перемещении
    void DeleteAllSlopesPoint();

    //Сохранение данных профиля
    void SaveExitData(); // сохранение опорных отметок профиля и пикетажа отметок оператора
    void Compute_Profile();//Расчет профиля

    std::pair<QSet<uint64_t>, bool> GetobjectUpdatedSit(QSet<uint64_t> aboved, int64_t delta); //Выборка объектов для обновления(длинных если мы перетаскиваем за начало или конец)
    const ObjectWay* GetObgectWayMover(uint64_t object_id, int64_t delta); //перемещение объекта по профилю

    double Normativ();//Норматив на нахождение перегибов
    double Max_Heght_Deviation(size_t id_start, size_t id_end);//Максимальное отклонение на участке
    void Compute_Profile_marks();//Расчет разметки профиля

    //Кривые
    void Clear_Curves_marks();//Удаление всех кривых
    void Clear_IdCurve_mark(uint64_t id);//Удаление метки по ид
    void Compute_Curves_marks();//Разметка кривых в плане
    void Created_Curve(const Profile *profile);//создание кривой
    void InsertNew_CurvePoint(uint64_t id, const Profile *profile, double val);//вносим на кривую новую точку
    void Normalizated_Curves();// Нормализация всех кривых
    void Normalizated_CurveID(uint64_t id);//нормализуем по ид
    void Normal_Curve(Curve& cur);//нормализуем конкретную кривую
    void Normal_Set(std::set<CurvePoint> &temp, bool ty);//Нормализуем сет
    double Curve_radius(const Profile* beg, const Profile* aft, bool ty);//Расчет радиуса

signals:

    void UpdatePiketaje();
    void UpdateOperatorPointWayCoor(OperatorPoint& apply_operpoint);
    void Del_Border(uint8_t id);//Сигнал на удалении  границы пути на графике , при удалении объекта
    void all_deltarezults();//отрисовка всех отклонений(график deltainflectionpoints.h)
    void BeginENDModel(int km, int m, int km_1, int m_1);// обновление границ в моделе и темпфиле
    void UrovenAll();//Обновление уровня кривых

private slots:

    void InstallDataLoader();
    void InstallDataSaver();    
    void Cliring_reference_Profile();//Очистка опорного профиля
    void lifting_Profile(double delta_y);//поднятие профиля( если 1 точка
    double Delta_syscoor(const ReferencePoint* rp, const ReferencePoint* rp_1);//расчет угла подъема    
    Profile* findFirstFreeProfilePoint(uint64_t startIndex = 0);
    bool isvalidmover(int64_t current, int64_t delta);

    void Created_compslopespoint(uint64_t id, uint64_t id_new);

private:

    QString def_lab = "Не определено";

    const DataFiles* current_file_ = nullptr;
    std::unique_ptr<BDConnector> file_congress_;
    std::unique_ptr<LoaderDataFile> loader_; //Загрузка данных из фаила
    std::unique_ptr<SaverDataFile> saver_;//Сохранение данных в фаил

    static std::vector<Profile> profile_; //данные отметок профиля

    static std::unordered_map<uint8_t, Operatorpoint_type> spr_operatorpoint_; // справочник по отметка(км  произвольня точка и тд)
    static std::map<uint64_t, OperatorPoint> operatorpoint_; // Данные отметки зафиксированные во время проезда
    static std::map<uint64_t, OperatorPoint> apply_operatorpoint_;// Данные отметки только во время обрабогтки проезда

    static std::unordered_map<uint32_t, SPR_Object> spr_object_;// Стандартные типовые объекты которые мы наносим на профиль
    static std::unordered_map<int8_t, SPR_Side> spr_side_;// Справочник сторонности объектов
    static std::unordered_map<int8_t, SPR_BorderWay> spr_border_way_;//Справочник границ

    static std::unordered_map<uint64_t, ObjectWay> objectway_;// Объекты пути
    static CurrentAnchorPoint currentanchorpoin_;//Точка привязки пикетажа

    static std::unordered_map<uint64_t, ReferencePoint> referencepoint_;//опорная отметка профиля
    static std::set<const ReferencePoint*, CompareBySyscoor> sort_referencepoint_;//для расчета опорного профиля

    static std::unordered_map<uint64_t, SlopesPoint> id_index_slopespoints_;//разметка профиля для поиска по индексу меток профиля
    static std::set<const SlopesPoint*, CompareSlopesPointBySyscoor> sort_slopespoints_;//отсортированные отметки разметки профиля
    static std::map<int8_t, BorderWay> border_way_;//Границы пути

    static constexpr uint32_t pr_ = 3; // предел мин длинны
    static constexpr int sg_ = 250; // наш шаг съемки мм+50мм
    static constexpr double min_len_ = 100000.0; // минимальный шаг между метками мм, 1 пикет(профиль)
    static constexpr double min_len_curve_ = 60000.0; //минимальный шаг переходной кривой 20 м

    static std::map<uint64_t, Curve> curves_;// Кривые


};

#endif // DATAPROFILE_H
