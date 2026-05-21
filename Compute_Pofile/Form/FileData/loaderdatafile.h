#ifndef LOADERDATAFILE_H
#define LOADERDATAFILE_H

#include <QObject>
#include <QCoreApplication>
#include <unordered_map>

#include "bdconnector.h"
#include "StructDataFile.h"
#include "xmlsprobject.h"

/* Загрузчик данных из фаила проезда */
class DataProfile;

class LoaderDataFile : public QObject
{
        Q_OBJECT

public:

    explicit LoaderDataFile(BDConnector* file_congress, QObject* parent);
    ~LoaderDataFile();

    #define COMPARE_DATA_WITH_NAME(function) compareData(#function, [this](QSqlQuery& query){ function(query); })

    void LoadData();
    uint64_t Last_Index(const QString &table);

private slots:

    QSqlQuery GetDataFile(const QString &filepatchquery);//Ошибка выплнения

    void compareData(const QString& name_file_query, std::function<void(QSqlQuery&)> operation);

    void OBJ_PROFILE_POINTS(QSqlQuery &query);// Точка профиля
    void OBJ_OPRAT(QSqlQuery& query);// Отметки оператора, отметки во время проезда
    void SPR_POINTS(QSqlQuery& query);// Справочник отметок оператора
    void OBJ_PRMET_OPRN(QSqlQuery& query);// Пользовательские точки( произвольные точки нанесенные во время разметки объектов профиля)
    void OBJ_OBJECT_WAY(QSqlQuery& query);// Объекты( привязаные к меткам оператора или  произвольной точки нанесенной на профиль)
    void OBJ_POINTS_PIKETAJ(QSqlQuery& query);// Точка привязки пекетажа
    void OBJ_OPRN_POINTS(QSqlQuery& query);// Опорная точка профиля
    void SPR_SIDE(QSqlQuery& query); // Справочник сторонности
    void OBJ_INFLECTION_POINTS(QSqlQuery& query); // Точки разметки профиля
    void SPR_TYPEBORDER(QSqlQuery& query);// Справочник отметок оператора
    void OBJ_BORDER_WAY(QSqlQuery& query);// Границы пути

private:

    static const QString TreeZapDir();
    BDConnector* file_congress_ = nullptr;

};

#endif // LOADERDATAFILE_H
