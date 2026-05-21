#include "loadtree.h"

const QString LoadTree::TreeZapDir()
{
    return QCoreApplication::applicationDirPath() + "/SQLTREEV/";
};

const QString LoadTree::FlQuery()
{
    return TreeZapDir() + "TREEWAY_%1.SQL";
};


LoadTree::LoadTree(QObject *parent) : QObject(parent)
{}

LoadTree::LoadTree(BDConnector* database, QObject *parent) : QObject(parent), database_(database)
{}

void LoadTree::setDB(BDConnector* database) {
    if (!database) {
        database_ = nullptr;
        return;
    }
    database_ = database;
}

const QMap<int, QVector <QString>> LoadTree::typeway
{
    {0 , {"1", "1", "1"}},// 0 - Главный
    {1 , {"2", "3", "4"}},// 1 - Прочий
};

void LoadTree::Load(const QModelIndex index, const Data_way &parent, TreeSQLModel::TYPEITEM type)
{
    if (database_) {
        std::vector <Data_way> temp;
        if (database_->IsOpenBD()) {
            QString fc(FlQuery().arg(static_cast<int>(type)));
            QSqlQuery query(database_->SQLprepare(fc));
            Binding(parent, type, query);
            query.exec();
            Data_way child = parent;
            while (query.next())
            {
                LoadData(query, type, child);
                temp.push_back(child);
            }
        }
        emit adds_items(index, temp);
    }    
}

void LoadTree::Binding(const Data_way &parent, TreeSQLModel::TYPEITEM type, QSqlQuery &preparer)
{
    switch (type)
    {
    case TreeSQLModel::TYPEITEM::SITEID:
    {
        preparer.bindValue(":sit", parent.siteid);
        break;
    }
    case TreeSQLModel::TYPEITEM::TYPE:
    {
        preparer.bindValue(":sit", parent.siteid);
        preparer.bindValue(":typ", typeway[parent.typeway][0]);
        preparer.bindValue(":typ_1", typeway[parent.typeway][1]);
        preparer.bindValue(":typ_2", typeway[parent.typeway][2]);
        break;
    }
    case TreeSQLModel::TYPEITEM::UPNOM:
    {
        preparer.bindValue(":sit", parent.siteid);
        preparer.bindValue(":upn", parent.upnom);
        break;
    }
    default:
        break;
    }
}

void LoadTree::LoadData(const QSqlQuery &query, TreeSQLModel::TYPEITEM type, Data_way& child) {
    switch (type)
    {
    case TreeSQLModel::TYPEITEM::ROOT:
    {
        child.siteid = query.value("ID").toInt();
        child.name_siteid = query.value("NAME").toString();
        break;
    }
     case TreeSQLModel::TYPEITEM::SITEID:
    {
        child.typeway = query.value("TYPE").toInt();
        break;
    }
    case TreeSQLModel::TYPEITEM::TYPE:
    {
        child.upnom = query.value("UP_NOM").toInt();
        child.name_upnom = query.value("NAME").toString();
        break;
    }
    case TreeSQLModel::TYPEITEM::UPNOM:
    {
        child.putnom = query.value("NOM").toString();
        child.assetnum = query.value("ASSETNUM").toString();
        break;
    }
    default:
        break;
    }
}
