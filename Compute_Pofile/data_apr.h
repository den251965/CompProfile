#ifndef DATA_APR_H
#define DATA_APR_H

#include <QObject>
#include <QMap>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

#include <algorithm>
#include <vector>

#include "bdconnector.h"
#include "../TableFilemodel/tablemod.h"

/* Загрузка априорных данных из БД */

//Километры
struct KM {
    int Km;
    int beg_M;
    int end_M;
    int length;
    int64_t prefix_km; //Координата пути от начала направления в ММ
};
Q_DECLARE_METATYPE(KM)
Q_DECLARE_METATYPE(KM*)
Q_DECLARE_METATYPE(const KM*)

class DATA_APR
{
public:

    DATA_APR(BDConnector* apriorBD, const DataFiles* current_file);

    bool IsCoordInRange(int km, int m);//Проверяем попадает ли координата на в наш километраж (true - все ок Метр лежит на данном километре false - за пределами километра лежит

    const KM* Findkilometers(int Km);//Поиск Km в векторе по номеру KM

    const std::vector<KM>& GetKilometers() const;

private slots:

    void PrepringQuery(QSqlQuery &query);
    void Input_KM();//Заполнение километров

private:

    static const QString TreeZapDir();
    BDConnector* apriorBD_ = nullptr;
    const DataFiles* current_file_ = nullptr;
    std::vector<KM> kilometers_;
};

#endif // DATA_APR_H
