#ifndef SAVERDATAFILE_H
#define SAVERDATAFILE_H

#include <QObject>
#include <QCoreApplication>
#include <bdconnector.h>
#include "StructDataFile.h"

/* Сохранение данных проезда в фаил проезда*/

class SaverDataFile : public QObject
{
        Q_OBJECT
public:

    #define COMPARE_DATA_WITH_NAME(function) compareData(#function, [this](QSqlQuery& query){ function(query); })

    explicit SaverDataFile(BDConnector* file_congress, QObject* parent);
    ~SaverDataFile();

    void SAVE_EXIT();
    //Произвольные метки оператора
    void Created_apply_point(uint64_t id);
    void Update_apply_point(uint64_t id);
    void Delete_apply_point(uint64_t id);

    //Объекты
    void Created_objectway(uint64_t id);
    void Update_objectway(uint64_t id);
    void Delete_objectway(uint64_t id);

    //Опорная отметка профиля
    void Created_reference_point(uint64_t id);
    void Update_reference_point(uint64_t id);
    void Delete_reference_point(uint64_t id);

    //Пикетаж
    void Created_piketaj();
    void Update_piketaj();
    void Delete_piketaj();
    void Save_begin_end(int km, int m, int km_1, int m_1);

    //Грницы пути
    void Delete_borderway(uint8_t id);
    void Update_borderway(uint8_t id);
    void Created_borderway(uint8_t id);

    //Разметка профиля
    void Created_inflection_point(uint64_t id);
    void Update_inflection_point(uint64_t id);
    void Delete_inflection_point(uint64_t id);
    void DeleteAll_inflection_point();
    void CreatedAll_inflection_point();

private slots:

    void compareData(const QString& name_file_query, std::function<void(QSqlQuery&)> operation);
    //Большие данные сохраняемые после закрытия окна обработки
    //Объекты пути
    void COMPUTE_REFERENCE_POINT(QSqlQuery &query);//Сохранение опорного профиля

    void comp_operpoint(const std::map<uint64_t, OperatorPoint>& op, QSqlQuery &query);
    void COMPUTE_OPER_POINTS_WAYCOORD(QSqlQuery &query);//сохранение путейской координаты меток оператора во время проезда
    void COMPUTE_APPLY_POINTS_WAYCOORD(QSqlQuery &query);//сохранение путейской координаты произвольных меток оператора

    void comp_prmetpoint(uint64_t id, QSqlQuery &query);

    void comp_objway(uint64_t id, QSqlQuery &query);

    void comp_reference(uint64_t id, QSqlQuery &query);

    void comp_piketaje(QSqlQuery &query);
    void comp_begin_end(int km, int m, int km_1, int m_1, QSqlQuery &query);

    void comp_inflection_point(uint64_t id, QSqlQuery &query);
    void comp_all_inflection_point(QSqlQuery &query);

    void comp_borderway(uint8_t id, QSqlQuery &query);

private:

    static const QString TreeZapDir();
    BDConnector* file_congress_ = nullptr;
};

#endif // SAVERDATAFILE_H
