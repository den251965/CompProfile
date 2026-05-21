#include "loadfiletable.h"

const QString LoadFileTable::TreeZapDir()
{
    return QCoreApplication::applicationDirPath() + "/SQLTABLE/";
};

const QString LoadFileTable::TempDirFiles()
{
    return QCoreApplication::applicationDirPath() + "/Data/";
};

QString getFileNameWithoutExtension(const QString& filename) {
    QFileInfo fileInfo(filename);
    return fileInfo.baseName();
}

LoadFileTable::LoadFileTable(QObject* parent) : QObject(parent)
{}

void LoadFileTable::setDB(BDConnector* database) {
    if (!database) {
        database_ = nullptr;
        return;
    }
    database_ = database;
}

void LoadFileTable::AddFile(const QString& Filename)
{
    if (database_) {
        std::unique_ptr<BDConnector> congress_file = std::make_unique<BDConnector>(1, "localhost", Filename, BDConnector::LANG_OPT::ALL, this);
        QSqlQuery query = congress_file->SQLprepare(TreeZapDir() + "WAY.SQL");
        if (!query.exec()) {
            qDebug() << "Ошибка загрузки данных всех поездок:" << query.lastError().text();
            return;
        }
        DataFiles add_item;
        add_item.id = database_->INDECS("FILES") + 1;
        while (query.next()) {
            add_item.siteid = query.value("SITEID").toInt();
            add_item.upnom = query.value("UP_NOM").toInt();
            add_item.putnom = query.value("PUT_NOM").toString();
            add_item.typeway = query.value("TYPEWAY").toInt();
            add_item.directory = TempDirFiles();
            add_item.name = getFileNameWithoutExtension(Filename);// - .ovs
            add_item.datetime = query.value("END_DATE").toDateTime();
            add_item.Km_begin = query.value("BEGIN_KM").toInt();
            add_item.m_begin = query.value("BEGIN_M").toInt();
            add_item.Km_end = query.value("END_KM").toInt();
            add_item.m_end = query.value("END_M").toInt();
        }
        if (isUnique(add_item.name) && InsertingFile(add_item)) {
            CopyFileFromTemp(Filename, add_item);
            emit adds_items(add_item);
            qDebug() << Filename << " - добавлен в проезд";
        }
    }
}

bool LoadFileTable::isUnique(const QString& filename) {
    QSqlQuery query = database_->SQLprepare(TreeZapDir() + "UNIQUE.SQL");
    query.bindValue(":name", filename);
    if (!query.exec()) {
        qDebug() << "Ошибка проверки уникальности:" << query.lastError().text();
        return false;
    }
    if (query.next() && query.value(0).toInt() > 0) {
        qDebug() << "Запись с именем" << filename << "уже существует";
        return false;
    }
    return true;
}

bool LoadFileTable::InsertingFile(const DataFiles& add_item)
{
    database_->Transact();
    QSqlQuery query = database_->SQLprepare(TreeZapDir() + "INSERT.SQL");
    query.bindValue(":id", add_item.id);
    query.bindValue(":p1", add_item.siteid);
    query.bindValue(":p2", add_item.upnom);
    query.bindValue(":p3", add_item.putnom);
    query.bindValue(":p4", add_item.typeway);
    query.bindValue(":p5", add_item.name);
    query.bindValue(":p6", add_item.directory);
    query.bindValue(":p7", add_item.Km_begin);
    query.bindValue(":p8", add_item.m_begin);
    query.bindValue(":p9", add_item.Km_end);
    query.bindValue(":p10", add_item.m_end);
    query.bindValue(":p11", add_item.datetime);
    query.bindValue(":p12", 1);
    if (!query.exec()) {
        qDebug() << "Ошибка вставки:" << query.lastError().text();
        return false;
    }
    return database_->Commit();
}

void LoadFileTable::CopyFileFromTemp(const QString &filename, const DataFiles& item)
{
    QString new_path = QString("%1/%2.ovs").arg(item.directory).arg(item.name);
    QDir targetDir = item.directory;
    if (!targetDir.exists()) {
        if (!targetDir.mkpath(".")) {
            qDebug() << "Ошибка создания директории:" << targetDir.path();
            return;
        }
    }
    copyAndReplace(filename, new_path);
}

bool LoadFileTable::RemoveFile(const QString& targetPath) {
    if (QFile::exists(targetPath)) {
        if (!QFile::remove(targetPath)) {
            qDebug() << "Не удалось удалить существующий файл:" << targetPath;
            return false;
        }
    }
    return true;
}

void LoadFileTable::copyAndReplace(const QString& sourcePath, const QString& targetPath)
{
    if (RemoveFile(targetPath)) {
        QFile::copy(sourcePath, targetPath);
    }
}

void LoadFileTable::DeleteFileCongress(const QModelIndex& index, const DataFiles* item)
{
    QString targetPath = QString("%1%2.ovs").arg(item->directory).arg(item->name);
    if (DeleteItem(item) && RemoveFile(targetPath)) {
        emit delete_item(index);
        qDebug() << targetPath << " - удален проезд";
    }
}

bool LoadFileTable::DeleteItem(const DataFiles* item) {
    database_->Transact();
    QSqlQuery query = database_->SQLprepare(TreeZapDir() + "DELETE.SQL");
    query.bindValue(":id", item->id);
    if (!query.exec()) {
        qDebug() << "Ошибка удаления:" << query.lastError().text();
        return false;
    }
    return database_->Commit();
}

void LoadFileTable::LoadAllItems()
{
    database_->Transact();
    QSqlQuery query = database_->SQLprepare(TreeZapDir() + "ALL.SQL");
    if (!query.exec()) {
        qDebug() << "Ошибка загрузки данных поездок:" << query.lastError().text();
        return;
    }
    std::vector<DataFiles> temp;
    DataFiles add_item;
    while (query.next()) {
        add_item.id = query.value("ID").toInt();
        add_item.siteid = query.value("SITEID").toInt();
        add_item.upnom = query.value("UP_NOM").toInt();
        add_item.putnom = query.value("PUT_NOM").toString();
        add_item.typeway = query.value("TYPEWAY").toInt();
        add_item.directory = query.value("DIRPATH").toString();
        add_item.name = query.value("CONGRESSNAME").toString();
        add_item.datetime = query.value("DATETIMEEND").toDateTime();
        add_item.Km_begin = query.value("KM_BEGIN").toInt();
        add_item.m_begin = query.value("M_BEGIN").toInt();
        add_item.Km_end = query.value("KM_END").toInt();
        add_item.m_end = query.value("M_END").toInt();
        temp.emplace_back(add_item);
    }
    database_->Commit();
    adds_all(temp);
}
