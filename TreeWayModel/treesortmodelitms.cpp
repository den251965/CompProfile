#include "treesortmodelitms.h"
#include <QDebug>


TreeSortModelItms::TreeSortModelItms(QObject *parent) : QSortFilterProxyModel(parent)
{
    setDynamicSortFilter(true);
}

void TreeSortModelItms::Clering()
{
    status = false;
}

void TreeSortModelItms::setStatus(bool s)
{    
    status = s;
    setFilterRegExp("");
}

void TreeSortModelItms::setFilter(const Data_way& current_filter)
{
  current_filter_ = std::move(current_filter);
  status = true;
  setFilterRegExp("");
}

bool TreeSortModelItms::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    if (status)
    {
        QModelIndex index = sourceModel()->index(sourceRow, 0, sourceParent);
        const Data_way* data = sourceModel()->data(index, Qt::UserRole).value<const Data_way*>();
        TreeSQLModel* treeModel = qobject_cast<TreeSQLModel*>(sourceModel());
        TreeSQLModel::TYPEITEM type = treeModel->Get_Depth(index);
        switch (type)
        {
            case TreeSQLModel::TYPEITEM::ROOT:
                return true;
            case TreeSQLModel::TYPEITEM::SITEID:
                return Dor(data);
            case TreeSQLModel::TYPEITEM::TYPE:
                return Type(data);
            case TreeSQLModel::TYPEITEM::UPNOM:
                 return Naim(data);
            case TreeSQLModel::TYPEITEM::WAY:
                 return Put(data);
            default:
                 return false;
        }
    }
    return true;
}

bool TreeSortModelItms::Dor(const Data_way* t) const
{
    return t->siteid == current_filter_.siteid;
}

bool TreeSortModelItms::Type(const Data_way* t) const
{
    return t->typeway == current_filter_.typeway;
}

bool TreeSortModelItms::Naim(const Data_way* t) const
{
    return t->upnom == current_filter_.upnom;
}

bool TreeSortModelItms::Put(const Data_way* t) const
{
    return t->putnom == current_filter_.putnom;
}


