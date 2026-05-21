#ifndef BDRADNAS_H
#define BDRADNAS_H

#include <QWidget>
#include <QApplication>
#include <QMessageBox>
#include <QFileDialog>
#include <QDebug>
#include "bdconnector.h"
#include "Setting/setting.h"

//Виджет редактирования настроек

namespace Ui {
class BDradnas;
}

class BDradnas : public QWidget
{
    Q_OBJECT

public:

    explicit BDradnas(QWidget *parent = nullptr);
    ~BDradnas();    

signals:

    void UPDATE_SETTING();//сигнал при обновлении настроек

private slots:

    void Load_Setting();//Загрузка настроек для их редактриования
    void Save_Setting();//Сохранение настроек
    void on_draiver_currentIndexChanged(int index);//Выбор драйвера БД
    void on_vibbd_clicked();//Задание априорной БД
    void on_vibdirfiletransit_clicked();//Задание директории фаилов поездок
    void on_ClosedButton_clicked();//Нажатие кнопки отмены
    void on_SaveButton_clicked();//Нажатие кнопки сохранения настроек

private:

    Ui::BDradnas *ui;

};

#endif // BDRADNAS_H
