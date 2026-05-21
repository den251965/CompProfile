#ifndef SETTING_H
#define SETTING_H

#include <QObject>
#include <QApplication>
#include <QSettings>//для фаила настроек
#include <QDebug>
#include <QDir>
#include <QFileDialog> //qfile

////Наши настройки программы

struct StringSett
{
   QString name;
   QString defolt;
};


//Работа с фаилом настроек
class Setting : public QObject
{
    Q_OBJECT

public:

    //Для более корректной работы через парамтры общаемся с фаилом настроек
    //из основной программы, а ключи присвоены в данном фаиле настроек
    enum Param {
        //Главные
        BD,//Расположение БД
        SERVBD,//сервер Бд априорной
        BDDriver,//драйвер Бд априорной
        DIRFILETRANSITE,//Директория фаилов поездок
        PROFILEDEVIATION,//Предельные отклонения профиля
    };

    ///Проверка существования фаила и внутренних настроек на пустоту
    static void FileSettingExist();
    ////Читаем записываем параметры
    static QString ReadSetting(const Param &param);
    static void WriteSetting(const Param &param, QString ValStr);

private:

    ////хэш ключей
    static const QHash<Param, StringSett> paramToKeyString;//настройки привязанные к ключам+ дефолтные значения

};

#endif // SETTING_H
