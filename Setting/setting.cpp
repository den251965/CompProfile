#include "setting.h"

////параметры
//основные через них основа общается с фаилом настроек
const QHash<Setting::Param, StringSett> Setting::paramToKeyString
{
           //Параметр                название в конф.фаиле           Дефолт.значения
                                        ////Априорная БД
    {           BD           , {             "APBD/BD"            ,    "D:/Prog/ApBAZE.db"    }  },// БД
    {         SERVBD         , {           "APBD/SERVBD"          ,       "localhost"         }  },// Сервер БД априорной
    {         BDDriver       , {           "APBD/BDDRIVER"        ,           "1"             }  },//драйвер Бд априорной
                                        ////Измерительные фаилы
    {       DIRFILETRANSITE  , {       "APBD/DIRFILETRANSITE"     ,    "D:/Prog/CompProf/DataProfile"  }  },//Фаилы поездок
    {      PROFILEDEVIATION  , {       "APBD/PROFILEDEVIATION"    ,              "200"        }  },//Предельные отклонения профиля
};

//Адрес фаила настроек
static QString fileSet()
{
    return QCoreApplication::applicationDirPath() + "/sett_conf.cfg";
}

//Формат фаила настроек
static QSettings::Format format()
{
    return QSettings::IniFormat;
}


///Проверка существования фаила и внутренних настроек на пустоту
void Setting::FileSettingExist()
{
    qDebug("Подключение к фаилу настроек");
    //Проверяем есть ли настроечный фаил если нет , то создаем его
    if (!QFile::exists(fileSet())) {
        qInfo("Фаил настроек отсутствует создаем фаил с дефолтными настройками");
        QFile file(fileSet());
        file.open(QIODevice::WriteOnly);
        file.close();
    }
    //Фаил настроек или создан или есть , проверяем настройки внутри фаила настроек их наличия и пишем дефолт если он есть
    QSettings setting(fileSet(),format());
    //Итератор
    QHashIterator<Setting::Param, StringSett> i(paramToKeyString);
    //проверяем наличие настроек
    while (i.hasNext())
    {
        i.next();
        QString st = paramToKeyString[i.key()].name;
        if (setting.value(st, "").toString() == "") {
            //qInfo()  << "Настройка:"<<st<< " пустая, устанавливаем дефолтное значение " << i.value().defolt ;
            setting.setValue(st, i.value().defolt);
        }
    }
    setting.sync();
}


////Читаем - записываем параметры
//Чтение настроек

QString Setting::ReadSetting(const Param &param)
{
    QSettings setting(fileSet(),format());
    QString sdf = setting.value(paramToKeyString[param].name, "").toString();
//    qInfo()<<"Извлекаем  настройку "<<paramToKeyString[param].name <<" - "<<sdf;
    return sdf;
}

//Запись настроек
void Setting::WriteSetting(const Param &param, QString ValStr)
{
//    qInfo()<<"Записываем настройку "<<paramToKeyString[param].name <<" - "<<ValStr;
    QSettings setting(fileSet(), format());
    setting.setValue(paramToKeyString[param].name,ValStr);
    setting.sync();
}
