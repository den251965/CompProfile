#ifndef LOADTREE_H
#define LOADTREE_H

#include <QObject>
#include <QApplication>
#include <QDir>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <bdconnector.h>

#include "TreeSQLMod.h"

////* Загрузка данных в дерево (TreeSQLMod в модель
/// Осуществляется с БД делаем туда запрос формируем данные и отправляем в нашу модель по индексу родителя *///

class LoadTree : public QObject
{
    Q_OBJECT

public:

    explicit LoadTree(QObject *parent = nullptr);
    explicit LoadTree(BDConnector* database, QObject *parent = nullptr);

    void setDB(BDConnector* database);

    void Load(const QModelIndex index, const Data_way& parent, TreeSQLModel::TYPEITEM type);//Подгрузка данных для итемов

private slots:

    void Binding(const Data_way& parent, TreeSQLModel::TYPEITEM type, QSqlQuery& preparer);
    void LoadData(const QSqlQuery& query, TreeSQLModel::TYPEITEM type, Data_way& child);

signals:

    void adds_items(const QModelIndex parent, std::vector <Data_way>& temp);

private:

    static const QString TreeZapDir();//Где лежат запросы для дерева
    static const  QString FlQuery();//Путь к нашим запросам по дереву
    static const QMap<int, QVector <QString>> typeway;//Типы путей

    BDConnector* database_ = nullptr;

};

#endif // LOADTREE_H
