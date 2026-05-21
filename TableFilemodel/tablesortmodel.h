#ifndef TABLESORTMODEL_H
#define TABLESORTMODEL_H

#include <QObject>
#include <QSortFilterProxyModel>
#include "QDebug"

#include "tablemod.h"
#include "../TreeWayModel/TreeSQLMod.h"

class TableSortModel : public QSortFilterProxyModel
{
    Q_OBJECT

public:

    explicit TableSortModel(QObject *parent = nullptr);
    explicit TableSortModel(Data_way* filter, QObject *parent = nullptr);

    void setFilter(const Data_way* filter = nullptr);//Ввод фильтра

protected:

    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const override;
    bool Dor(const DataFiles *t) const;//Проверка по дороге
    bool Type(const DataFiles *t) const;//Проверка по типу пути
    bool Naim(const DataFiles *t) const;//Проверка по направлению
    bool Put(const DataFiles *t) const;//Проверка по пути

private:

    const Data_way* filter_ = nullptr;

};

#endif // TABLESORTMODEL_H
