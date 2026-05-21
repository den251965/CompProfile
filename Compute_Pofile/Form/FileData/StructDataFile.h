#pragma once
#ifndef STRUCTDATAFILE_H
#define STRUCTDATAFILE_H

#include <cstdint>
#include <cfloat>
#include <climits>
#include "qcustomplot.h"
#include "set"

/*Структура данных нашего фаила проезда */
struct OperatorPoint;
struct SlopesPoint;
struct BorderWay;

//Отметки профиля
struct Profile {
    uint64_t id = INT_MAX;       // ид в нашей табл.(от 1 и до беск(БЕЗ ПРОПУСКОВ ПО ИД)
    double syscoor;              //мм
    double point_abs;            // мм Абсолютный, без учета опорных отметок
    double point_op = -DBL_MAX;  // мм пределяется с учетом опорных отметок
    const OperatorPoint* operatorpoint = nullptr;//привязанная к данной точке метка оператора
    const SlopesPoint* inflectionpoint = nullptr;//привязанная точка разметки
    double uklon;                //Уклон в данной точке
    double plan;                 //План в данной точке
    double plan_sr;              //Ср.План в данной точке
    double urov;                 //Уровень в данной точке
    double urov_sr;              //Ср.Уровень в данной точке
    QCPGraphData* plotIterator = nullptr;//данные конкретной точки на графике

    Profile(uint64_t id, double syscoor, double point_abs, double uklon, double plan, double plan_sr, double urov, double urov_sr) :
        id(id), syscoor(syscoor), point_abs(point_abs), point_op(point_abs), uklon(uklon), plan(plan), plan_sr(plan_sr),
        urov(urov), urov_sr(urov_sr), plotIterator(nullptr)
    {}

    void UpdateProfile() {
        if (plotIterator)
            plotIterator->value = point_op / 1000;
    }
};

//Описание метки оператора(для нанесения на график
struct Operatorpoint_type{
    int8_t id;
    QString NAME;
    QString NAME_SOK;
};

//Отметки оператора(отмеченые ВО ВРЕМЯ ПРОЕЗДА - они const, их НЕЛЬЗЯ нанести в пост обработке и удалить, произвольные можно)
struct OperatorPoint{
   uint64_t id;                            // Ид самой отметки
   const Profile* profile = nullptr;             // struct profile
   const Operatorpoint_type* type = nullptr;    //тип(это все отбои оператора 0 - произвольная остальные константные
   int km = INT_MIN;                       // километр по путейской координате, вычисляем для тех объектовгде есть объекты
   int m = INT_MIN;                        // м по путейской координате, вычисляем для тех объектов где есть объекты
};

//Набор типовых объектов на профиле(Грузим из XML) справочник
struct SPR_Object {
    uint32_t id;
    QString labl;          // название объекта
    bool Razm_pol;         //расположение  на  профиле false ,под профилем true
    QString Razm;          //обозначение на разметке и на профиле
    QString Razm_select;   //обозначение на профиле при выделении
    QString Sitts;         //обозначение на ситуации
    bool lengt;            //true - размер(длинна) нужна,false - размер не важен
    bool dopsm;            //true - если допускается положение объекта слева с права по ситуации, в  обратном случае false(если труе,а положение 0 п оцентру сносим объект вправо)
    bool rotate;           //true - при смене сторон поворачиваем на 180 градусов, в  обратном случае false
    QString otm_labl;      //"Предлогаемое название" которое при выборе будет выводиться центра или начала
    QString otm_labl_end;  //название конца объекта...(если есть длиннна
    QString dop_Razm;      //Дополнительная картинка на профиле обозначение на разметке и на профиле(Мост металлический (фермовый) с ездой поверху )
    QString dop_Razm_select;      //Дополнительная картинка при выделении
};

//Сторона спарвочник
struct SPR_Side {
    int8_t id;
    QString NAME;           //полное название
    QString NAME_SOK;       //сокращенное название
};

//Наносимые объекты профиля
struct ObjectWay {
    uint64_t id;                            //ид наносимого объекта
    const OperatorPoint* operatorpoint = nullptr; // Привязка метки оператора или константная метка или динамическая в зависимости от типа
    const ObjectWay* parent = nullptr;            // для begin и end  тк это по сути единый объект
    const ObjectWay* begin = nullptr;             // начало(объект) для сложных объектов где начало и конец (например платформа)
    const ObjectWay* end = nullptr;               // конеу(объект) для сложных объектов где начало и конец (например платформа)
    double lengt = 0;                       //длинна объекта
    QString label;                          //Название( например номер стрелки и т.п.(центра или начала)
    const SPR_Object* spr_object = nullptr;       //его класисификатор для отображения на профиле
    const SPR_Side* spr_side = nullptr;           //левое -1 центр 0 правое 1
    const BorderWay* border = nullptr;       //
};

//Привязка пикетажа
struct CurrentAnchorPoint {
    uint64_t id = 1;
    const ObjectWay* objectway = nullptr;         //Указатель объекта
    int km = INT_MIN;
    int m = INT_MIN;

    void clear()
    {
        this->objectway = nullptr;
        this->km = INT_MIN;
        this->m = INT_MIN;
    }
};

//Опорные отметки профиля(Они всегда привязаны к объекту)
struct ReferencePoint {
    uint64_t id;                             //ид
    const ObjectWay* objectway = nullptr;    //Указатель объекта
    double point_op;                         // мм опорная отметка
};

//Разметка профиля
struct SlopesPoint {
    uint64_t id;
    const Profile* profile = nullptr;        //Указатель профиля
};

//Справочник границы путей
struct SPR_BorderWay {
    int8_t id;
    QString NAME;
};

//Границы путей
struct BorderWay {
    int8_t id;
    const ObjectWay* parent = nullptr;
    const SPR_BorderWay* type = nullptr;
};

//Разметка кривых плане или по уровню
struct CurvePoint {
    uint64_t id;
    const Profile* profile = nullptr;        //Указатель профиля
    double val;                              //Значение метки

    bool operator<(const CurvePoint& other) const {
        return profile->syscoor < other.profile->syscoor;
    }

    bool operator==(const CurvePoint& other) const {
        return profile == other.profile && id == other.id;
    }

    bool operator!=(const CurvePoint& other) const {
        return !(*this == other);
    }
};

//Кривые в плане и по уровню
struct Curve {
    uint64_t id;
    std::set<CurvePoint> planpoints;
    std::set<CurvePoint> urovenpoints;

    int IsValid() {
        if (planpoints.size() != urovenpoints.size()) //Err: Разное количество меток по плану и уровню
            return 1;
        if (planpoints.size() < 4) //Err: нет переходной или круговой кривой
            return 2;
        if (urovenpoints.size() % 2 != 0) //Err: Нехватает отметок
            return 3;
        return 0; //Ок
    }
};

#endif // STRUCTDATAFILE_H
