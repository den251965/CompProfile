#include "tablesortmodel.h"

TableSortModel::TableSortModel(QObject *parent)
    : QSortFilterProxyModel(parent)
{}

TableSortModel::TableSortModel(Data_way *filter, QObject *parent)
    : QSortFilterProxyModel(parent), filter_(filter)
{
    setFilterRegExp("");
}

//Ввод фильтра
void TableSortModel::setFilter(const Data_way *filter)
{
    filter_ = filter;
    setFilterRegExp("");
}

bool TableSortModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    if (filter_) {
        QModelIndex index = sourceModel()->index(sourceRow, 0, sourceParent);
        const DataFiles* item = sourceModel()->data(index, Qt::UserRole).value<const DataFiles*>();
        if (item) {
            if (filter_->putnom != "" ) {
                return Put(item);
            } else if (filter_->upnom > 0) {
                return  Naim(item);
            } else if (filter_->typeway != 100) {
                return Type(item);
            } else if (filter_->siteid > 0) {
                return Dor(item);
            }
        }
    }
    return true;
}

bool TableSortModel::Dor(const DataFiles* t) const
{
    return t->siteid == filter_->siteid;
}

bool TableSortModel::Type(const DataFiles* t) const
{
    return Dor(t) && t->typeway == filter_->typeway;
}

bool TableSortModel::Naim(const DataFiles* t) const
{
    return Type(t) && t->upnom == filter_->upnom;
}

bool TableSortModel::Put(const DataFiles* t) const
{
    return Naim(t) && t->putnom == filter_->putnom;
}
