#ifndef WAYCOORD_H
#define WAYCOORD_H

#pragma once
#include <climits>
#include <unordered_map>
#include <qcustomplot.h>
#include "../FileData/dataprofile.h"
#include "../../data_apr.h"
#include <QObject>
#include <QDebug>

/*Точка привязки пикетажа, и расчеты
 * связанные с ней(сетка и переводы в системную координату и путейскую координату)
 * */

/* ВАЖНО : Принимаем каноническую форму , а именно то что syskoor всегда возврастает  по возврастанию километража!!!!!!!!!!!!!! */


class WayCoord
{
public:    

    explicit WayCoord(DATA_APR* data_apr, DataProfile* dataprofile);

    bool isValid() const;
    void SetCurrentAnchorPoint(const CurrentAnchorPoint* currentanchorpoin);
    QSharedPointer<QCPAxisTickerWay>& GetpAxis();
    QString GetLabelWayPoint(int km, int m);//Координата км и м пути
    QString GetLabelWayPointPiketaj(int km, int m);//Пикетаж пути
    void ComputeNewApplyOperatorpoint(OperatorPoint& apply_operpoin); //Обсчет новой точки

    void ComputeBinding();
    void Updating();//Обновление при перемещении

private slots:

    int64_t ComputeBeginUpNomSyscoor();// Системная координата начала нашего направления( первого КМ )
    void clear();// Очистка данных в CurrentAnchorPoint
    void ComputeAxisWay();    
    void ClearOperatorpoint(std::map<uint64_t, OperatorPoint> &oper_points);
    void ClearAllOperatorpoint();
    void ComputeOperatorpoint(std::map<uint64_t, OperatorPoint> &oper_points);
    void ComputeAllOperatorpoint();
    size_t Search_index(double syscoor);// поиск километра
    std::tuple<int, int> KM_M_toSescoor(double syscoor); //Вывод Км и метра по системной координате
    void BeginEndFile();// Сохранение текущих границ измерения в путевой координате

private:

    static const QString lableTemplate_;
    static const QString Piketaj_;
    static constexpr uint32_t LENGTH_PIKET = 100000;//Длинна пикета
    DATA_APR* data_apr_ = nullptr;
    DataProfile* dataprofile_ = nullptr;
    QSharedPointer<QCPAxisTickerWay> pAxis_;// наша разметка километровых столбов и пикетов на сетке QCPAxisTickerWay(введена в Costomplot)
    std::vector<int64_t> KM_;// системная координата наших километров из БД

    const CurrentAnchorPoint* currentanchorpoin_ = nullptr;//текущая привязка пикетажа
};

#endif // WAYCOORD_H
