#include "data_apr.h"

const QString DATA_APR::TreeZapDir()
{
    return QCoreApplication::applicationDirPath() + "/SQLAPRIOR/%1.SQL";
};

DATA_APR::DATA_APR(BDConnector* apriorBD, const DataFiles* current_file) :
    apriorBD_(apriorBD),
    current_file_(current_file)
{
    qDebug()<<current_file_->siteid << current_file_->putnom << current_file_->upnom;
    Input_KM();
}

void DATA_APR::PrepringQuery(QSqlQuery& preparer) {
    preparer.bindValue(":sit", current_file_->siteid);
    preparer.bindValue(":naim", current_file_->upnom);
    preparer.bindValue(":put", current_file_->putnom);
    if (!preparer.exec()) {
        qDebug() << "Ошибка выполнения получения априорных данных" << preparer.lastError().text();
        return;
    }
}

const std::vector<KM>& DATA_APR::GetKilometers() const
{
    return kilometers_;
}

bool DATA_APR::IsCoordInRange(int km, int m)
{
    auto it  = Findkilometers(km);
    if (!it) {
        qDebug() << "Километр отсутствует";
        return false;
    }
    if ((it->beg_M <= m) && (it->end_M >= m)) {
        return true;
    } else {
         qDebug() << "Выход метра за пределы километра";
         return false;
    }
}

const KM* DATA_APR::Findkilometers(int Km) {
    auto it = std::find_if(kilometers_.begin(), kilometers_.end(), [&](const KM& km) {
        return km.Km == Km;
    });
    return (it!= kilometers_.end() && it->Km == Km) ? &(*it) : nullptr;
}

void DATA_APR::Input_KM() {
    kilometers_.clear();
    if (!apriorBD_ || !current_file_) {
       return;
    }
    apriorBD_->Transact();
    QSqlQuery query = apriorBD_->SQLprepare(TreeZapDir().arg("KM"));
    PrepringQuery(query);
    KM item;
    int64_t prefix_km = 0;
    while (query.next()) {
        item.Km = query.value("KM").toInt();
        item.beg_M = query.value("BEGIN_M").toInt();
        item.end_M = query.value("END_M").toInt();
        item.length = query.value("LENGT").toInt();
        item.prefix_km = prefix_km;
        kilometers_.push_back(item);
        prefix_km += item.length * 1000;
    }
    qDebug() << "Загружены данные по априрорным КМ :" << kilometers_.size();
    apriorBD_->Commit();
}
