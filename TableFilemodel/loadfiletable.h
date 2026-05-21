#ifndef LOADFILETABLE_H
#define LOADFILETABLE_H

#include <QObject>
#include <QApplication>
#include <QDir>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <bdconnector.h>
#include "tablemod.h"

class LoadFileTable : public QObject
{
    Q_OBJECT
public:

    explicit LoadFileTable(QObject* parent = nullptr);

    void setDB(BDConnector* database);

    void AddFile(const QString& Filename);
    void DeleteFileCongress(const QModelIndex& index, const DataFiles* item);
    void LoadAllItems();

signals:

    void adds_items(DataFiles& add_item);
    void delete_item(const QModelIndex& index);
    void adds_all(std::vector<DataFiles>& temp);

private slots:

    bool RemoveFile(const QString& targetPath);
    bool DeleteItem(const DataFiles* item);
    void copyAndReplace(const QString& sourcePath, const QString& targetPath);
    void CopyFileFromTemp(const QString& filename, const DataFiles& item);
    bool isUnique(const QString& filename);
    bool InsertingFile(const DataFiles& add_item);

private:

    static const QString TreeZapDir();
    const QString TempDirFiles();
    BDConnector* database_ = nullptr;
};

#endif // LOADFILETABLE_H
