#ifndef COMPPROFILE_H
#define COMPPROFILE_H

#include <QMainWindow>
#include "Setting/setting.h"
#include "bdconnector.h"
#include "SettView/bdradnas.h"
#include "TreeWayModel/TreeSQLMod.h"
#include "TreeWayModel/treesortmodelitms.h"
#include "TableFilemodel/tablemod.h"
#include "TableFilemodel/tablesortmodel.h"
#include "TableFilemodel/Menu/contextmenu.h"
#include "Compute_Pofile/Form/form.h"
#include "GenReport/generatorreport.h"


QT_BEGIN_NAMESPACE
namespace Ui { class CompProfile; }
QT_END_NAMESPACE

class CompProfile : public QMainWindow
{
    Q_OBJECT

public:
    CompProfile(QWidget *parent = nullptr);
    ~CompProfile();

private slots:

    void on_action_triggered();//Редактирование настроек

    void LoadApriorBD();//Грузим Апроиорную БД
    void LoadTree();//Загрузка дерева путей
    void LoadTempFileBD();//Грузим Бд с проездами
    void LoadTable();//Загрузка таблицы поездок

    void on_tableView_customContextMenuRequested(const QPoint &pos);//Контекстное меню, для таблицы поездок

    void Profile_Obj_Processing(const QModelIndex &index);//Форма разметки объектов профиля
    void UpdateBeginEnd(uint64_t id, int km, int m, int km_1, int m_1);//Обновлении границ фаила
    void UpdateBeginEndModel(const QModelIndex& index, int km, int m, int km_1, int m_1) ;//Обновлении границ фаила, в модели
    void UpdateModel(const QModelIndex &index, DataFiles& new_data);//Обновление данных модели
    void Profile_Prof_Processing(const QModelIndex& index);//Форма разметки профиля
    void Profile_Curves_Processing(const QModelIndex& index);//Форма разметки кривых
    void Generator_Report(const QModelIndex& index);//Формирование отчета
    void Generator_Profile(const QModelIndex& index);//Формирование профиля

private:

    Ui::CompProfile *ui;
    std::unique_ptr<BDradnas> settingEditor_;//Окно редактирования настроек
    std::unique_ptr<BDConnector> apriorBD_;//База априорных данных
    /* наше дерево */
    std::unique_ptr<TreeSQLModel> treeSQL_;
    std::unique_ptr<TreeSortModelItms> treesort_;
    /* фаилы поездок */
    std::unique_ptr<BDConnector> congressBD_;//База данных фаилов поездок
    std::unique_ptr<TableMod> tableSQL_;
    std::unique_ptr<TableSortModel> tablesort_;

};
#endif // COMPPROFILE_H
