#include "contextmenu.h"
#include <QFileDialog>
#include "Setting/setting.h"

ContextMenu::ContextMenu(TableMod *model, const QModelIndex& index, QWidget* parent) : QMenu(parent), model_(model)
{
    if (!model_ && model_->Get_Loader()) {
        qDebug() << "Not Loader";
        return;
    }
    QAction* add_action = new QAction("Добавить фаил проезда", this);
    connect(add_action, &QAction::triggered, this, &ContextMenu::onAddFile);
    addAction(add_action);
    if (index.isValid()) {
        InputAction(index);
    }
}

void ContextMenu::InputAction(const QModelIndex& index) {   
    QAction* del_action = new QAction("Удалить фаил проезда", this);
    connect(del_action, &QAction::triggered, this, [&] () {
        const DataFiles* item = model_->Get_Data(index);
        model_->Get_Loader()->DeleteFileCongress(index, item);
    });
    addAction(del_action);
    addSeparator();
    QAction* comp_obg_action = new QAction("Разметка объектов профиля", this);
    connect(comp_obg_action, &QAction::triggered, this, [&] () {
        emit Compute_Obgect(index);
    });
    addAction(comp_obg_action);
    QAction* comp_curves_action = new QAction("Разметка кривых", this);
    connect(comp_curves_action, &QAction::triggered, this, [&] () {
        emit Compute_Curves(index);
    });
    addAction(comp_curves_action);
    QAction* comp_prof_action = new QAction("Разметка профиля", this);
    connect(comp_prof_action, &QAction::triggered, this, [&] () {
        emit Compute_Profile(index);
    });
    addAction(comp_prof_action);
    addSeparator();
    QAction* rep_obj_action = new QAction("Ведомость элементов профиля", this);
    connect(rep_obj_action, &QAction::triggered, this, [&] () {
        emit Report_Obgect(index);
    });
    addAction(rep_obj_action);
    QAction* rep_prof_action = new QAction("Профиль пути", this);
    connect(rep_prof_action, &QAction::triggered, this, [&] () {
        emit Report_Profile(index);
    });
    addAction(rep_prof_action);
}

void ContextMenu::showAtPos(const QPoint& pos)
{
    exec(pos);
}

void ContextMenu::onAddFile()
{
    QString NDir = Setting::ReadSetting(Setting::DIRFILETRANSITE);//Начальная директория для QFileDialog
    QString fileName = QFileDialog::getOpenFileName(this, tr("Добавляемый файл"), NDir, "*.ovs");
    if (fileName != "") {
        model_->Get_Loader()->AddFile(fileName);
    }
}
