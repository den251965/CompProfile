#ifndef TREESORTMODELITMS_H
#define TREESORTMODELITMS_H

#include <QObject>
#include <QSortFilterProxyModel>
#include <QDebug>

#include "TreeSQLMod.h"

///* Наше сортировка дерева путей  (загружаем TreeSQLMod)*////
/// \brief The TreeSortModelItms class
///

class TreeSortModelItms : public QSortFilterProxyModel
{
    Q_OBJECT

public:
    explicit TreeSortModelItms(QObject *parent = nullptr);

    void Clering();    
    void setStatus(bool s); //Сортировка
    void setFilter(const Data_way& current_filter);

protected:

    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;//своб-но сортировка
    bool Dor(const Data_way*t) const ;//проверка соответствия дороги
    bool Type(const Data_way* t) const ;//проверка соответствия типа
    bool Naim(const Data_way* t) const ;//проверка соответствия направления
    bool Put(const Data_way* t) const ;//проверка соответствия пути

private:

    Data_way current_filter_;//Текущий фильтр, может быть по нескольким направлениям
    bool status = false;//Сортируем не сортируем

//    TreeSQLModel* treeSQL = nullptr;
};


#endif // TREESORTMODELITMS_H
