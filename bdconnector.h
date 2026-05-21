#ifndef BDCONNECTOR_H
#define BDCONNECTOR_H

#include <atomic>
#include <QObject>
#include <QApplication>
#include <QDir>
#include <QDateTime>
#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>

///Работа с БД

class BDConnector : public QObject
{
    Q_OBJECT

public:

    enum LANG_OPT {
        PIK_PR,
        ALL
    };

    explicit BDConnector(QObject *parent = nullptr);
    explicit BDConnector(int type, QString BDSRV, QString BD, LANG_OPT type_lng, QObject *parent = nullptr);
    ~BDConnector();

    static const QStringList driver_db;//тип драйвера
    static const QStringList filter_db;//расширение к данному типа бд

    void set_BDConnect(int type, QString BDSRV, QString BD, LANG_OPT type_lng); //Задание БД(тип, сервер, путь (на .пк) ключ пика, имя)
    void ClosedBD();
    void Connection(int type, QString BDSRV, QString BD);//Коннектимся
    bool Transact();
    bool Commit();
    void set_LangOption(LANG_OPT type_lng);/* ввиду небольшого изменения св-в подключения к бд авитрек и пика,
    ввел настройку 1 наша и 0 Пика  для покдл или не подключения св-в ISC_DPB_LC_CTYPE=Latin1 *///
    bool IsOpenBD();//Проверка на подключение к бд
    bool Fileexs(const QString &t);//Проверка наличия и открытия фаила с запросом
    QSqlQuery SQLprepare(const QString &t);//Подготовка запроса из фаила
    QSqlQuery SQLprepareQString(const QString &t);//Подготовка запроса из строки
    uint64_t INDECS(const QString &TableNAME);//Получения последнего индекса в таблице(добавление данных)
    void CLEARTABLE(const QString &TableNAME);//Удаление всех данных из таблицы
    void DELETEOFINDEX(const QString &TableNAME, uint64_t id);//Удаление по индексу
    void EXEC(const QString &func, QSqlQuery& query);
    void EXECBATCH(const QString &func, QSqlQuery& query);
    QSqlQuery EXECFromStr(const QString &func, const QString &t);

private:

    static std::atomic<uint32_t> schetcik_;//счетчик
    std::unique_ptr<QSqlDatabase> dbrad_;//Наша БД

};

#endif // BDCONNECTOR_H
