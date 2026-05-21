#include "bdconnector.h"

const QStringList BDConnector::driver_db
{
    {"QIBASE"}, {"QSQLITE"}
};

const QStringList BDConnector::filter_db
{
    {".fdb"}, {".db"}
};

std::atomic<uint32_t> BDConnector::schetcik_{0};

BDConnector::BDConnector(QObject *parent) : QObject(parent)
{}

BDConnector::BDConnector(int type, QString BDSRV, QString BD, BDConnector::LANG_OPT type_lng, QObject *parent) : QObject(parent)
{
    set_BDConnect(type, BDSRV, BD, type_lng);
}

BDConnector::~BDConnector()
{
    ClosedBD();
}

void BDConnector::ClosedBD() {
    QString oldConnectionName;
    if (dbrad_) {
        dbrad_->close();
        oldConnectionName = dbrad_->connectionName();
        dbrad_.reset();
    }
    if (!oldConnectionName.isEmpty()) {
        QSqlDatabase::removeDatabase(oldConnectionName);
    }
}

bool BDConnector::IsOpenBD()
{
    if (!dbrad_->open()) {
        qDebug()<< dbrad_->lastError().text() ;
        return false;
    }
    return true;
}

bool BDConnector::Transact()
{
    if (!dbrad_->transaction()) {
        qDebug() << "Не удалось начать транзакцию";
        return false;
    }
    return true;
}

bool BDConnector::Commit()
{
    if (!dbrad_->commit()) {
        qDebug() << "Ошибка коммита транзакции";
        return false;
    }
    return true;
}

void BDConnector::set_BDConnect(int type, QString BDSRV, QString BD, BDConnector::LANG_OPT type_lng)
{
    qDebug()<<QTime::currentTime().toString()<<"Подключение к БД:"<< BDSRV + ":" + BD;
    if (!Fileexs(BD)) {
        return;
    }
    Connection(type, BDSRV, BD);
    set_LangOption(type_lng);
    //Проверка на подключение к базе
    if (!IsOpenBD()) {
        qDebug()<<QTime::currentTime().toString()<< "Бд не подключена"<< BDSRV + ":" + BD << QString::number(schetcik_);
        return;
    }
    qDebug()<<QTime::currentTime().toString()<< "Подключено!:" << BDSRV + ":" + BD << QString::number(schetcik_);
}

void BDConnector::Connection(int type, QString BDSRV, QString BD) {
    QString oldConnectionName;
    ClosedBD();
    dbrad_ = std::make_unique<QSqlDatabase>(QSqlDatabase::addDatabase(driver_db[type], QString::number(schetcik_++)));
    //подключение к базе данных
    dbrad_->setHostName(BDSRV);
    dbrad_->setDatabaseName(BD);
    if (type == 0)
    {
        dbrad_->setUserName("SYSDBA");
        dbrad_->setPassword("masterkey");
    }
}

void BDConnector::set_LangOption(LANG_OPT type_lng) {
    switch (type_lng) {
    case PIK_PR:
    {
        dbrad_->setConnectOptions("ISC_DPB_LC_CTYPE=Latin1");
        break;
    }
     case ALL:
    {
        dbrad_->setConnectOptions("ISC_DPB_LC_CTYPE=UTF-8");
        break;
    }
    }
}

bool BDConnector::Fileexs(const QString &t)
{
    if (QFile(t).exists())
    {
        return true;
    }
    qDebug() << "фаил " + t + " не найден или находиться в другой директории";
    return false;
}

QSqlQuery BDConnector::SQLprepareQString(const QString &t)
{
    QSqlQuery query(*dbrad_.get());
    query.prepare(t);
    return query;
}

QSqlQuery BDConnector::SQLprepare(const QString &t)
{
    if (Fileexs(t)) {
        QFile FileSQL(t);
        FileSQL.open(QFile::ReadOnly);
        return SQLprepareQString(FileSQL.readAll());
    }
    qDebug() << "Файл не загружен" << t;
    return QSqlQuery();
}

uint64_t BDConnector::INDECS(const QString &TableNAME)
{
    QSqlQuery queryID(*dbrad_.get());
    queryID.exec("SELECT MAX(ID) as MID FROM " + TableNAME);
    queryID.first();
    return queryID.value("MID").toUInt();
}

void BDConnector::CLEARTABLE(const QString &TableNAME)
{
    Transact();
    QSqlQuery queryID(*dbrad_.get());
    queryID.exec("DELETE FROM " + TableNAME);
    queryID.first();
    Commit();
}

void BDConnector::DELETEOFINDEX(const QString &TableNAME, uint64_t id)
{
    Transact();
    QSqlQuery queryID(*dbrad_.get());
    queryID.exec(QString("DELETE FROM %1 WHERE ID = %2").arg(TableNAME).arg(QString::number(id)));
    queryID.first();
    Commit();
}

void BDConnector::EXEC(const QString& func, QSqlQuery& query)
{
    if (!query.exec()) {
        qDebug() << __func__ << " << " << func << "- Ошибка загрузки данных по запросу:" << query.lastError().text();
    }
}

void BDConnector::EXECBATCH(const QString& func, QSqlQuery& query)
{
    if (!query.execBatch()) {
        dbrad_->rollback();
        qDebug() << __func__ << " << " << func << "- Ошибка загрузки данных по запросу:" << query.lastError().text();
    }
}

QSqlQuery BDConnector::EXECFromStr(const QString &func, const QString &t)
{
    QSqlQuery query = SQLprepareQString(t);
    EXEC(func, query);
    return query;
}
