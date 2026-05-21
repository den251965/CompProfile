#include "compprofile.h"
#include "ui_compprofile.h"

CompProfile::CompProfile(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CompProfile)
{
    Setting::FileSettingExist();
    ui->setupUi(this);
    LoadApriorBD();
    LoadTree();
    LoadTempFileBD();
    LoadTable();
}

CompProfile::~CompProfile()
{
    delete ui;
}

void CompProfile::on_action_triggered()
{
    if (!settingEditor_) {
        settingEditor_ = std::make_unique<BDradnas>();
        connect(settingEditor_.get(), &BDradnas::UPDATE_SETTING, this, &CompProfile::LoadApriorBD);
        connect(settingEditor_.get(), &BDradnas::UPDATE_SETTING, this, &CompProfile::LoadTree);
    }
    settingEditor_->setWindowModality(Qt::ApplicationModal);
    settingEditor_->show();
    settingEditor_->raise();
    settingEditor_->activateWindow();
}

void CompProfile::LoadApriorBD() {
    int dvr = Setting::ReadSetting(Setting::BDDriver).toInt();
    QString host = Setting::ReadSetting(Setting::SERVBD);
    QString path =  Setting::ReadSetting(Setting::BD);
    apriorBD_ = std::make_unique<BDConnector>(dvr, host, path, BDConnector::LANG_OPT::ALL, this);
}

void CompProfile::LoadTree()
{
    if (!treeSQL_) {
        treeSQL_ = std::make_unique<TreeSQLModel>(this);
    } else {
        treeSQL_->ResetModel();
    }
    treeSQL_->setDB(apriorBD_.get());
    if (!treesort_) {
        treesort_ = std::make_unique<TreeSortModelItms>(this);
        treesort_->setSourceModel(treeSQL_.get());
    }
    ui->treeView->setModel(treesort_.get());
    if (tablesort_)
        tablesort_->setFilter(nullptr);
}

void CompProfile::LoadTempFileBD()
{
    QString db = QCoreApplication::applicationDirPath() + "/tempfile.db";
    QFile file(db);
    if (!file.exists() && file.open(QIODevice::WriteOnly)) {
          file.close();
          congressBD_ = std::make_unique<BDConnector>(1, "localhost", QCoreApplication::applicationDirPath() + "/tempfile.db", BDConnector::LANG_OPT::ALL, this);
          QSqlQuery query =  congressBD_->SQLprepare(QCoreApplication::applicationDirPath() + "/SQLTABLE/FILES.SQL");
          if (!query.exec()) {
              qDebug() << "Создание таблицы FILES провалено:" << query.lastError().text();
          }
    }
    congressBD_ = std::make_unique<BDConnector>(1, "localhost", QCoreApplication::applicationDirPath() + "/tempfile.db", BDConnector::LANG_OPT::ALL, this);
}


void CompProfile::LoadTable()
{
    if (!tableSQL_) {
        tableSQL_ = std::make_unique<TableMod>(this);
    } else {

    }
    tableSQL_->setDB(congressBD_.get());
    if (!tablesort_) {
        tablesort_ = std::make_unique<TableSortModel>(this);
        tablesort_->setSourceModel(tableSQL_.get());
    }
    ui->tableView->setModel(tablesort_.get());
    ui->tableView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    if (treeSQL_) {
        connect(ui->treeView, &QTreeView::clicked, this, [this](const QModelIndex &index) {
              tablesort_->setFilter(ui->treeView->model()->data(index, Qt::UserRole).value<const Data_way*>());
        });
    }
}

void CompProfile::on_tableView_customContextMenuRequested(const QPoint &pos)
{
    if (tableSQL_) {
        QModelIndex index = ui->tableView->indexAt(pos);
        ContextMenu *menutable = new ContextMenu(tableSQL_.get(), index, this);
        connect(menutable, &ContextMenu::Compute_Obgect, this, &CompProfile::Profile_Obj_Processing);
        connect(menutable, &ContextMenu::Compute_Profile, this, &CompProfile::Profile_Prof_Processing);
        connect(menutable, &ContextMenu::Compute_Curves, this, &CompProfile::Profile_Curves_Processing);
        connect(menutable, &ContextMenu::Report_Obgect, this, &CompProfile::Generator_Report);
        connect(menutable, &ContextMenu::Report_Profile, this, &CompProfile::Generator_Profile);
        menutable->setAttribute(Qt::WA_DeleteOnClose);
        menutable->showAtPos(ui->tableView->viewport()->mapToGlobal(pos));
    }
}

void CompProfile::Profile_Obj_Processing(const QModelIndex& index)
{
    const DataFiles* current_file = ui->tableView->model()->data(index, Qt::UserRole).value<const DataFiles*>();
//     qDebug() << current_file->upnom;
    Form* profile_obj_ = new Form (Form::OBJECT, apriorBD_.get(), current_file);
    profile_obj_->setAttribute(Qt::WA_DeleteOnClose);
    profile_obj_->setWindowModality(Qt::ApplicationModal);
    profile_obj_->showMaximized();
    profile_obj_->raise();
    profile_obj_->activateWindow();
    profile_obj_->Settings();
    connect(profile_obj_ , &Form::BeginENDModel, this,
        [this, current_file, index](int km, int m, int km_1, int m_1) {
            UpdateBeginEnd(current_file->id, km, m, km_1, m_1);
            UpdateBeginEndModel(index, km, m, km_1, m_1);
        }
    );

}

void CompProfile::UpdateBeginEnd(uint64_t id, int km, int m, int km_1, int m_1)
{
//    qDebug() << 25 << id<< km << m << km_1<< m_1;
    congressBD_->Transact();
    QSqlQuery query =  congressBD_->SQLprepare(QCoreApplication::applicationDirPath() + "/SQLTABLE/BEGINEND.SQL");
    query.bindValue(":p1", id);
    query.bindValue(":p2", km);
    query.bindValue(":p3", m);
    query.bindValue(":p4", km_1);
    query.bindValue(":p5", m_1);
    congressBD_->EXEC(__func__, query);
    congressBD_->Commit();
}

void CompProfile::UpdateBeginEndModel(const QModelIndex& index, int km, int m, int km_1, int m_1)
{
    const DataFiles* current_file = ui->tableView->model()->data(index, Qt::UserRole).value<const DataFiles*>();
    DataFiles new_data_current_file = *current_file;
    new_data_current_file.Km_begin = km;
    new_data_current_file.m_begin = m;
    new_data_current_file.Km_end = km_1;
    new_data_current_file.m_end = m_1;
    UpdateModel(index, new_data_current_file);
}

 void CompProfile::UpdateModel(const QModelIndex& index, DataFiles& new_data)
 {
     size_t row = index.row();
     if (tableSQL_) {
         tableSQL_ ->updateRowFields(row, new_data);
     }
 }

void CompProfile::Profile_Prof_Processing(const QModelIndex& index)
{
    const DataFiles* current_file = ui->tableView->model()->data(index, Qt::UserRole).value<const DataFiles*>();
//     qDebug() << current_file->upnom;
    Form* profile_obj_ = new Form (Form::PROFIL, apriorBD_.get(), current_file);
    profile_obj_->setAttribute(Qt::WA_DeleteOnClose);
    profile_obj_->setWindowModality(Qt::ApplicationModal);
    profile_obj_->showMaximized();
    profile_obj_->raise();
    profile_obj_->activateWindow();
    profile_obj_->Settings();
}

void CompProfile::Profile_Curves_Processing(const QModelIndex& index)
{
    const DataFiles* current_file = ui->tableView->model()->data(index, Qt::UserRole).value<const DataFiles*>();
    Form* profile_obj_ = new Form (Form::CURVES, apriorBD_.get(), current_file);
    profile_obj_->setAttribute(Qt::WA_DeleteOnClose);
    profile_obj_->setWindowModality(Qt::ApplicationModal);
    profile_obj_->showMaximized();
    profile_obj_->raise();
    profile_obj_->activateWindow();
    profile_obj_->Settings();
}

void CompProfile::Generator_Report(const QModelIndex& index)
{
    const DataFiles* current_file = ui->tableView->model()->data(index, Qt::UserRole).value<const DataFiles*>();
    qDebug() << current_file->typeway;
    std::unique_ptr<GeneratorReport> report = std::make_unique<GeneratorReport>(current_file, this);
}

void CompProfile::Generator_Profile(const QModelIndex& index)
{
    const DataFiles* current_file = ui->tableView->model()->data(index, Qt::UserRole).value<const DataFiles*>();
//    qDebug() << current_file->upnom;
    Form* profile_obj_ = new Form (Form::REZULT, apriorBD_.get(), current_file);
    profile_obj_->setAttribute(Qt::WA_DeleteOnClose);
    profile_obj_->setWindowModality(Qt::ApplicationModal);
    profile_obj_->showMaximized();
    profile_obj_->raise();
    profile_obj_->activateWindow();
    profile_obj_->Settings();

}
