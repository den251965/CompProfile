#include "bdradnas.h"
#include "ui_bdradnas.h"


BDradnas::BDradnas(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::BDradnas)
{
    ui->setupUi(this);    
    Load_Setting();//Загружаем настройки
}

BDradnas::~BDradnas()
{
    delete ui;
}

//Грузим настройки
void BDradnas::Load_Setting()
{
    ui->draiver->addItems(BDConnector::driver_db);/* Список драйверов БД */
    ///База Априорная
    ui->draiver->setCurrentIndex(Setting::ReadSetting(Setting::BDDriver).toInt());//драйвер бд
    ui->serverbd->setText(Setting::ReadSetting(Setting::SERVBD));//Сервер
    ui->bddir->setText(Setting::ReadSetting(Setting::BD));//Сама база
    ///База поездок
    ui->dirfiletransit->setText(Setting::ReadSetting(Setting::DIRFILETRANSITE));
    //Настройки оценки
    QString data = Setting::ReadSetting(Setting::PROFILEDEVIATION);
    ui->prof->addItems({"100", "150", "200"});
    ui->prof->setEditable(true);
    ui->prof->setInsertPolicy(QComboBox::InsertAtBottom);
    QValidator *validator = new QIntValidator(0, 9999, this);
    ui->prof->setValidator(validator);
    QAbstractItemModel* model = ui->prof->model();
    QString text;
    int row = 0;
    for (; row < model->rowCount(); ++row) {
        QModelIndex index = model->index(row, 0);
        text = model->data(index).toString();
        if (text == data) {
           ui->prof->setCurrentIndex(row);
           break;
        }
    }
    if (row >= model->rowCount()) {
        ui->prof->setCurrentText(data);
    }
}


void BDradnas::Save_Setting()
{
    if (ui->serverbd->text().isEmpty() ||  ui->bddir->text().isEmpty()) {
       qDebug()<<"Поля настроек путей к базе пустые, оставляем старые настройки";
    } else {
       Setting::WriteSetting(Setting::BD, ui->bddir->text());
       Setting::WriteSetting(Setting::SERVBD, ui->serverbd->text());
       Setting::WriteSetting(Setting::BDDriver, QString::number(ui->draiver->currentIndex()));
    }
    //База поездок
    if (ui->dirfiletransit->text().isEmpty()) {
        qDebug()<<"Поля настроек путей к базе пустые, оставляем старые настройки";
    } else {
        Setting::WriteSetting(Setting::DIRFILETRANSITE, ui->dirfiletransit->text());
    }
    //Настройки расчета программы
    Setting::WriteSetting(Setting::PROFILEDEVIATION, ui->prof->currentText());
    emit UPDATE_SETTING();
}

//Выбор драйвера бд
void BDradnas::on_draiver_currentIndexChanged(int index)
{
    ui->label->setText("Подключенная БД *." + BDConnector::filter_db[index]);
    if (index != Setting::ReadSetting(Setting::BDDriver).toInt())
      ui->bddir->clear();    
}

//Меняем базу априорных данных по умолчанию
void BDradnas::on_vibbd_clicked()
{
    QString NDir = Setting::ReadSetting(Setting::BD);//Начальная директория для QFileDialog
    QString fileNameBDrad = QFileDialog::getOpenFileName(this, tr("используемая БД"), NDir, "*" + BDConnector::filter_db[ui->draiver->currentIndex()]);
    if (!fileNameBDrad.isEmpty())
       //отображаем в текст поле выбраную нами базу
        ui->bddir->setText(fileNameBDrad);
}

//Меняем директори
void BDradnas::on_vibdirfiletransit_clicked()
{
    QString NDir = Setting::ReadSetting(Setting::DIRFILETRANSITE);
    QString fileNameBDrad = QFileDialog::getExistingDirectory(this, tr("используемая БД"), NDir, QFileDialog::ShowDirsOnly);
    if (!fileNameBDrad.isEmpty())
       //отображаем в текст поле выбраную нами базу
        ui->dirfiletransit->setText(fileNameBDrad);
}

void BDradnas::on_ClosedButton_clicked()
{
    QWidget::close();
}

void BDradnas::on_SaveButton_clicked()
{
    Save_Setting();
    QWidget::close();// закрываем окно
}
