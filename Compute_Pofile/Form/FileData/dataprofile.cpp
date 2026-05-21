#include "dataprofile.h"
#include "../../../Setting/setting.h"


std::vector<Profile> DataProfile::profile_; //данные отметок профиля
std::unordered_map<uint8_t, Operatorpoint_type> DataProfile::spr_operatorpoint_; // справочник по отметка(км  произвольня точка и тд)
std::map<uint64_t, OperatorPoint> DataProfile::operatorpoint_; // Данные отметки зафиксированные во время проезда
std::map<uint64_t, OperatorPoint> DataProfile::apply_operatorpoint_;// Данные отметки только во время обрабогтки проезда
std::unordered_map<uint32_t, SPR_Object> DataProfile::spr_object_;// Стандартные типовые объекты которые мы наносим на профиль
std::unordered_map<int8_t, SPR_Side> DataProfile::spr_side_;// Справочник сторонности объектов
std::unordered_map<uint64_t, ObjectWay> DataProfile::objectway_;// Объекты пути
CurrentAnchorPoint DataProfile::currentanchorpoin_;//Точка привязки пикетажа
std::unordered_map<uint64_t, ReferencePoint> DataProfile::referencepoint_;//опорная отметка профиля
std::set<const ReferencePoint*, DataProfile::CompareBySyscoor> DataProfile::sort_referencepoint_;//для расчета опрного профиля
std::unordered_map<uint64_t, SlopesPoint> DataProfile::id_index_slopespoints_;//разметка профиля для поиска по индексу меток профиля
std::set<const SlopesPoint*, DataProfile::CompareSlopesPointBySyscoor> DataProfile::sort_slopespoints_;//для разметки профиля
std::unordered_map<int8_t, SPR_BorderWay> DataProfile::spr_border_way_;//Справочник границ
std::map<int8_t, BorderWay>  DataProfile::border_way_;//Границы путей
std::map<uint64_t, Curve> DataProfile::curves_;//Кривые

DataProfile::DataProfile(const DataFiles* current_file, QObject* parent) :    
    QObject(parent),
    current_file_(current_file)
{
    if (current_file_) {
        QString filepach =  QString("%1%2.ovs").arg(current_file_->directory).arg(current_file_->name);
        file_congress_ = std::make_unique<BDConnector>(1, "localhost", filepach, BDConnector::LANG_OPT::ALL, this);
        InstallDataLoader();
        InstallDataSaver();
    }
}

DataProfile::~DataProfile()
{
    ClearData();
}

void DataProfile::ClearData()
{
    qInfo() << "Очистка данных по проезду";
    profile_.clear();
    spr_operatorpoint_.clear();
    operatorpoint_.clear();
    apply_operatorpoint_.clear();
    spr_object_.clear();
    spr_side_.clear();
    objectway_.clear();
    currentanchorpoin_.clear();
    referencepoint_.clear();
    sort_referencepoint_.clear();
    id_index_slopespoints_.clear();
    sort_slopespoints_.clear();
    spr_border_way_.clear();
    border_way_.clear();
    curves_.clear();
}

void DataProfile::InstallDataLoader()
{
    ClearData();
    loader_ = std::make_unique<LoaderDataFile> (file_congress_.get(), this);
    loader_->LoadData();
    Compute_Profile();
}

void DataProfile::InstallDataSaver()
{
    saver_ = std::make_unique<SaverDataFile> (file_congress_.get(), this);
}

/////////////////////////////

std::unordered_map<uint8_t, Operatorpoint_type>& DataProfile::getUploadSprOperatorpoint()
{
    return spr_operatorpoint_;
}

std::unordered_map<int8_t, SPR_Side> &DataProfile::getUploadSprSide()
{
    return spr_side_;
}

std::unordered_map<uint32_t, SPR_Object>& DataProfile::getUploadSprObject()
{
    return spr_object_;
}

std::vector<Profile>& DataProfile::getUploadProfile()
{
    return profile_;
}

std::map<uint64_t, OperatorPoint>& DataProfile::getUploadOperatorPoint()
{
    return operatorpoint_;
}

std::map<uint64_t, OperatorPoint>& DataProfile::getUploadApplyOperatorpoint()
{
    return apply_operatorpoint_;
}

std::unordered_map<uint64_t, ObjectWay>& DataProfile::getUploadObjectWay()
{
    return objectway_;
}

CurrentAnchorPoint& DataProfile::getUploadCurrentAnchorPoint()
{
    return currentanchorpoin_;
}

std::unordered_map<uint64_t, ReferencePoint>& DataProfile::getUploadReferencePoint()
{
    return referencepoint_;
}

std::set<const ReferencePoint*, DataProfile::CompareBySyscoor>& DataProfile::getUploadsort_referencepoint()
{
    return sort_referencepoint_;
}

std::set<const SlopesPoint*, DataProfile::CompareSlopesPointBySyscoor>& DataProfile::getUploadsort_slopespoints()
{
    return sort_slopespoints_;
}

std::unordered_map<uint64_t, SlopesPoint>& DataProfile::getUpload_slopespoints()
{
    return id_index_slopespoints_;
}

std::unordered_map<int8_t, SPR_BorderWay>& DataProfile::getUploadSPRBorderWay()
{
    return spr_border_way_;
}

std::map<int8_t, BorderWay>& DataProfile::getUploadBorderWay()
{
    return border_way_;
}

std::map<uint64_t, Curve> &DataProfile::getUploadCurves()
{
    return curves_;
}

QString DataProfile::name_label()
{
    if (!current_file_)
        return def_lab;
    QString name = current_file_->typeway == 0 ? "Направление : %1 путь %3" : "Станция : %1 путь %3";
    return name.arg(current_file_->upnom).arg(current_file_->putnom);
}
//////////////////////////////

const std::unordered_map<int8_t, SPR_Side>& DataProfile::getSprSide()
{
    return spr_side_;
}

const std::unordered_map<uint32_t, SPR_Object>& DataProfile::getSprObject()
{
    return spr_object_;
}

const std::vector<Profile>& DataProfile::Getprof()
{
    return profile_;
}

const std::map<uint64_t, OperatorPoint> &DataProfile::Getoperatorpoint()
{
    return operatorpoint_;
}

const std::map<uint64_t, OperatorPoint> &DataProfile::GetApplyoperatorpoint()
{
    return apply_operatorpoint_;
}

const std::unordered_map<uint64_t, ObjectWay>& DataProfile::GetObjectWay()
{
    return objectway_;
}

const CurrentAnchorPoint* DataProfile::GetCurrentAnchorPoint()
{
    if (currentanchorpoin_.objectway)
        return &currentanchorpoin_;
    return nullptr;
}

const std::unordered_map<uint64_t, ReferencePoint> &DataProfile::GetReferencePoint()
{
    return referencepoint_;
}

const std::set<const SlopesPoint*, DataProfile::CompareSlopesPointBySyscoor> &DataProfile::Getsort_SlopesPoints()
{
    return sort_slopespoints_;
}

const std::unordered_map<uint64_t, SlopesPoint>& DataProfile::get_slopespoints()
{
    return id_index_slopespoints_;
}

const std::unordered_map<int8_t, SPR_BorderWay>& DataProfile::getSPRBorderWay()
{
    return spr_border_way_;
}
const std::map<int8_t, BorderWay>& DataProfile::getBorderWay()
{
    return border_way_;
}

const std::map<uint64_t, Curve> &DataProfile::getCurves()
{
    return curves_;
}
//////////////////////////
const Operatorpoint_type* DataProfile::GetOperatorpoint_type(int8_t id)
{
    return Instrument::ConstFindMap(spr_operatorpoint_, id);
}

const SPR_Side* DataProfile::GetSPR_Side(uint8_t spr_side_id)
{
    return Instrument::ConstFindMap(spr_side_, spr_side_id);
}

const SPR_Object* DataProfile::GetSPR_Object(uint32_t spr_obj_id)
{
    return Instrument::ConstFindMap(spr_object_, spr_obj_id);
}

const Profile* DataProfile::GetItemProfile(uint64_t id)
{
    return id < profile_.size() ? &profile_[id] : nullptr;
}

const OperatorPoint* DataProfile::GetOperatorPoint(uint64_t id)
{
    return Instrument::ConstFindMap(operatorpoint_, id);
}

const OperatorPoint* DataProfile::GetApplyePoint(uint64_t id)
{
    return Instrument::ConstFindMap(apply_operatorpoint_, id);
}

const ObjectWay* DataProfile::GetObgectWay(uint64_t object_id)
{
    return Instrument::ConstFindMap(objectway_, object_id);
}

const ReferencePoint* DataProfile::GetReferencePoint(uint64_t id)
{
    return Instrument::ConstFindMap(referencepoint_, id);
}

const SPR_BorderWay* DataProfile::GetSPR_BorderWay(uint8_t spr_side_id)
{
    return Instrument::ConstFindMap(spr_border_way_, spr_side_id);
}

const BorderWay* DataProfile::Get_BorderWay(uint8_t id)
{
    return Instrument::ConstFindMap(border_way_, id);
}

std::tuple<uint64_t, uint64_t> DataProfile::Min_Max_Border()
{
    auto it_1 = border_way_.find(0);
    auto it_2 = border_way_.find(1);
    if (it_1 != border_way_.end() && it_2 != border_way_.end() && it_1->second.parent && it_2->second.parent
            && it_1->second.parent->operatorpoint && it_2->second.parent->operatorpoint
            && it_1->second.parent->operatorpoint->profile && it_2->second.parent->operatorpoint->profile)
    {
        uint64_t id_min = std::min(it_1->second.parent->operatorpoint->profile->id, it_2->second.parent->operatorpoint->profile->id);
        uint64_t id_max = std::max(it_1->second.parent->operatorpoint->profile->id, it_2->second.parent->operatorpoint->profile->id);
        return {id_min, id_max};
    }
    qDebug() << __func__ << "Границы неопределены" << INT_MAX << INT_MAX;
    return {INT_MAX, INT_MAX};
}
////////////////////////
Profile* DataProfile::findFirstFreeProfilePoint(uint64_t startIndex)
{
    for (uint64_t i = startIndex; i < profile_.size(); ++i) {
        if (!profile_[i].operatorpoint) {
            qInfo() << __FUNCTION__ << "Найдена свободная точка профиля с индексом" << i;
            return &profile_[i];
        }
        qInfo() << __FUNCTION__ << "Точка профиля с id =" << i << "уже имеет отметку оператора";
    }
    qInfo() << __FUNCTION__ << "Нет свободных точек профиля";
    return nullptr;
}

const OperatorPoint* DataProfile::setApplyOperatorPoint(size_t index_pofile)
{
    OperatorPoint temp;
    if (index_pofile > profile_.size()) {
       qInfo() << __func__ << "Ошибка ключа";
       return nullptr;
    }
    Profile* prof = findFirstFreeProfilePoint(index_pofile);
    if (!prof)
        return nullptr;
    temp.id = loader_->Last_Index("OBJ_PRMET_OPRN");
    temp.profile = prof;
    temp.type = &spr_operatorpoint_[0]; // произв
    apply_operatorpoint_[temp.id] = std::move(temp);
    profile_[prof->id - 1].operatorpoint = &apply_operatorpoint_[temp.id];
    if (saver_)
        saver_->Created_apply_point(temp.id);
    emit UpdateOperatorPointWayCoor(apply_operatorpoint_[temp.id]);
    return &apply_operatorpoint_[temp.id];
}

const OperatorPoint* DataProfile::updateApplyOperatorPoint(uint64_t id, size_t index_pofile)
{
    OperatorPoint* temp = Instrument::FindMap(apply_operatorpoint_, id);
    if (temp) {
        Profile* prof = findFirstFreeProfilePoint(index_pofile);
        if (prof) {
            temp->profile = prof;
            profile_[prof->id - 1].operatorpoint = temp;
            if (saver_)
                saver_->Update_apply_point(temp->id);
            emit UpdateOperatorPointWayCoor(*temp);
        }
        return temp;
    }
    return nullptr;
}

void DataProfile::DelObject(uint32_t id)
{
    auto it = objectway_.find(id);
    if (it != objectway_.cend()) {
        if (it->second.begin) {
           DelObject(it->second.begin->id);
        }
        if (it->second.end) {
           DelObject(it->second.end->id);
        }
        if (it->second.border) {
            DeleteBorderWayUpProile(it->second.border->id);
            emit Del_Border(it->second.border->id);
        }
        objectway_.erase(it);
        if (saver_)
            saver_->Delete_objectway(id);
    }
}

void DataProfile::ClearObjectWaBorderWay(uint32_t id)
{
    SetObjectWayBorderWay(id, nullptr);
}

void DataProfile::SetObjectWayBorderWay(uint32_t id, const BorderWay* border)
{
    auto it = objectway_.find(id);
    if (it == objectway_.cend()) {
        qInfo() << __func__ << "Ошибка ключа";
        return;
    }
    it->second.border = border;
}

void DataProfile::setPiketaje(uint64_t id, int km, int m)
{
    auto it = objectway_.find(id);
    if (it != objectway_.end()) {
        CurrentAnchorPoint temp;
        temp.objectway = &it->second;
        temp.km = km;
        temp.m = m;
        if (!currentanchorpoin_.objectway && saver_) {
            currentanchorpoin_ = std::move(temp);
            saver_->Created_piketaj();
        } else {
            currentanchorpoin_ = std::move(temp);
            saver_->Update_piketaj();
        }
    }
    emit UpdatePiketaje();
}

void DataProfile::DeletePiketaje()
{
    currentanchorpoin_ =  CurrentAnchorPoint();
    if (saver_)
    saver_->Delete_piketaj();
    emit UpdatePiketaje();
}

void DataProfile::SaveBeginEndFile(int km, int m, int km_1, int m_1)
{
    if (km == INT_MIN && m == INT_MIN && km_1 == INT_MIN && m_1 == INT_MIN) {
        km = 0;
        m = 0;
        km_1 = 0;
        m_1 = 0;
    }
    saver_->Save_begin_end(km, m, km_1, m_1);
    emit BeginENDModel(km, m, km_1, m_1);
}

const ReferencePoint* DataProfile::GetIdObjectWay(uint64_t obj_way)
{
    auto it = referencepoint_.cbegin();
    while (it != referencepoint_.cend()) {
        if (it->second.objectway->id == obj_way) {
            return &it->second;
        }
        ++it;
    }
    return nullptr;
}

const ReferencePoint* DataProfile::GetObjectWay(const ObjectWay *obj_way)
{

    if (obj_way) {
        auto it = referencepoint_.cbegin();
        while (it != referencepoint_.cend()) {
            if (it->second.objectway->id == obj_way->id) {
                return &it->second;
            }
            ++it;
        }
    }
    return nullptr;
}

const ReferencePoint* DataProfile::GetOperatorpointrReferencePoint(const OperatorPoint* opert)
{
    if (opert) {
        auto it = referencepoint_.cbegin();
        while (it != referencepoint_.cend()) {
            if (it->second.objectway->operatorpoint->id == opert->id && it->second.objectway->operatorpoint->type->id == opert->type->id) {
                return &it->second;
            }
            ++it;
        }
    }
    return nullptr;
}

const ReferencePoint* DataProfile::GetClusterReferencePoint(const ObjectWay* obj_way)
{
    if (obj_way && obj_way->operatorpoint) {
        return GetOperatorpointrReferencePoint(obj_way->operatorpoint);
    };
    return nullptr;
}

const ReferencePoint* DataProfile::GetObgectReferencePoint(uint64_t object_id)
{
    auto it = referencepoint_.cbegin();
    while (it != referencepoint_.cend()) {
        if (it->second.objectway->id == object_id)
            return &it->second;
       ++it;
    }
    return nullptr;
}

void DataProfile::DeleteReferencePoint (uint64_t id)
{
    auto it = referencepoint_.find(id);
    if (it != referencepoint_.end()) {
        sort_referencepoint_.erase(&it->second);
        referencepoint_.erase(it);
        Compute_Profile();//пересчет профиля
        if (saver_)
            saver_->Delete_reference_point(id);
    }
}

 void DataProfile::DeleteApplyePoint(uint64_t id)
 {
     auto it = apply_operatorpoint_.find(id);
     if (it != apply_operatorpoint_.end()) {
         if (it->second.profile)
             profile_[it->second.profile->id].operatorpoint = nullptr;
         apply_operatorpoint_.erase(it);
         if (saver_)
             saver_->Delete_apply_point(id);
     }
 }

const ReferencePoint* DataProfile::SetUpdateReferencePoint(uint64_t id, const ObjectWay* obj_way, double point_op)
 {
     auto it = referencepoint_.find(id);
     if (it != referencepoint_.end()) {
         it->second.objectway = obj_way;
         it->second.point_op = point_op;
         Compute_Profile();//пересчет профиля
         if (saver_)
             saver_->Update_reference_point(id);
         return &it->second;
     }
     return nullptr;
 }

const ReferencePoint* DataProfile::SetCreatedReferencePoint(const ObjectWay* obj_way, double point_op)
{
    ReferencePoint temp;
    if (!obj_way) {
       qInfo() << __func__ << "Ошибка ключа объекта";
       return nullptr;
   }
   temp.id = loader_->Last_Index("OBJ_OPRN_POINTS");
   temp.objectway = obj_way;
   temp.point_op = point_op;
   referencepoint_[temp.id] = std::move(temp);
   sort_referencepoint_.insert(&referencepoint_[temp.id]);
   Compute_Profile();//пересчет профиля
   if (saver_)
       saver_->Created_reference_point(temp.id);
   return &referencepoint_[temp.id];
}

bool DataProfile::GetFilingin(int8_t id_spr)
{
    int8_t id_border = id_spr * 2;
    return !Instrument::ConstFindMap(border_way_,id_border) || !Instrument::ConstFindMap(border_way_,id_border + 1);
}

int8_t DataProfile::GetKey(int8_t id_spr)
{
    int8_t id_border = id_spr * 2;
    int8_t id_border_2 = id_border + 1;
    auto it_1 = Instrument::ConstFindMap(border_way_,id_border);
    if (!it_1)
        return id_border;
    else if (!Instrument::ConstFindMap(border_way_,id_border_2))
        return id_border_2;
    qWarning() << "Все ключи заняты -" << 6;
    return 6;
}

uint32_t DataProfile::DeleteBorderWayUpProile(int8_t id)
{
    auto it = border_way_.find(id);
    if (it == border_way_.end()) {
        qInfo() << __func__ << "Ошибка ключа объекта";
        return INT_MAX;
    }
    uint32_t prof = it->second.parent ? it->second.parent->id : INT_MAX;
    saver_->Delete_borderway(id);
    border_way_.erase(it);
    return prof;
}

void DataProfile::DeleteBorderWay(int8_t id)
{
    uint32_t prof = DeleteBorderWayUpProile(id);
    if (prof != INT_MAX)
        ClearObjectWaBorderWay(prof);
}

const BorderWay *DataProfile::CreatedBorderWay(uint8_t id_spr, uint64_t id_obj)
{
    if (!GetFilingin(id_spr)) {
        qInfo() << __func__ << "Границы по справочнику = " << id_spr << "заняты" ;
        return nullptr;
    }
    const SPR_BorderWay* spr = GetSPR_BorderWay(id_spr);
    if (!spr) {
        qInfo() << __func__ << "Справочник границ отсутствует" ;
        return nullptr;
    }
    ObjectWay* obj = GetUpdateObject(id_obj);
    if (!obj) {
        qInfo() << __func__ << "Объект привязки отсутствует" ;
        return nullptr;
    }
    int8_t id = GetKey(id_spr);
    if (id < 6) {
        BorderWay& temp = border_way_[id];
        temp.id = id;
        temp.parent = obj;
        temp.type = spr;
        saver_->Created_borderway(id);
        obj->border = &border_way_[id];
        return &temp;
    }
    return nullptr;
}

const SlopesPoint* DataProfile::SetCreatedSlopesPoint(size_t index_pofile)
{
    if (index_pofile > profile_.size()) {
       qInfo() << __func__ << "Ошибка ключа";
       return nullptr;
    }

    Profile& itemprof = profile_[index_pofile];
    if (!itemprof.inflectionpoint) {
        SlopesPoint temp;
        uint64_t id = loader_->Last_Index("OBJ_INFLECTION_POINTS");
        temp.id = id;
        temp.profile = &itemprof;
        id_index_slopespoints_[id] = std::move(temp);
        const SlopesPoint* new_item = &id_index_slopespoints_[id];
        sort_slopespoints_.insert(new_item);
        itemprof.inflectionpoint  = new_item;
        saver_->Created_inflection_point(id);
        emit all_deltarezults();
        return new_item;
    } else {
        qInfo() << __func__ << "в данной отметки профиля уже есть отметка разметки с id = " << itemprof.inflectionpoint->id;
    }
    return nullptr;
}

const SlopesPoint* DataProfile::GetSlopesPoint(uint64_t id)
{
    return GetUpdatedSlopesPoint(id);
}

SlopesPoint* DataProfile::GetUpdatedSlopesPoint(uint64_t id) {
    auto it = id_index_slopespoints_.find(id);
    if (it != id_index_slopespoints_.cend()) {
        return &it->second;
    }
    qWarning() << __func__ << id << " - метка разметки профиля не найдена";
    return nullptr;
}

bool DataProfile::GetDeleteSlopesPoint(uint64_t id)
{
    saver_->Delete_inflection_point(id);
    auto it = id_index_slopespoints_.find(id);
    if (it != id_index_slopespoints_.cend()) {
        profile_[it->second.profile->id - 1].inflectionpoint = nullptr;
        size_t erasedFromSet = sort_slopespoints_.erase(&it->second);
        id_index_slopespoints_.erase(it);
        emit all_deltarezults();
        return (erasedFromSet > 0);
    }
    return false;
}

void DataProfile::ComputeMoverSlopesPointProfile(Profile& old, Profile& itemprof, SlopesPoint* item)
{
    sort_slopespoints_.erase(item);
    old.inflectionpoint = nullptr;
    itemprof.inflectionpoint = item;
    item->profile = &itemprof;    
    sort_slopespoints_.insert(item);
}

const SlopesPoint* DataProfile::SetMoverSlopesPoint(uint64_t id, size_t index_pofile)
{

    const Profile* itemprof = GetItemProfile(index_pofile);
    if (itemprof) {
        SlopesPoint* item = GetUpdatedSlopesPoint(id);
        if (item) {
            if (!itemprof->inflectionpoint) {
                Profile& new_itemprof = profile_[index_pofile];
                ComputeMoverSlopesPointProfile(profile_[item->profile->id - 1], new_itemprof, item);
                saver_->Update_inflection_point(id);
                emit all_deltarezults();
                return item;
            } else {
                qInfo() << __func__ << "в данной отметки профиля уже есть отметка разметки с id = " << itemprof->inflectionpoint->id;
            }
        } else {
            qInfo() << __func__ << "Ошибка ключа метки разметки";
        }
    } else {
        qInfo() << __func__ << "Ошибка ключа профиля";
    }
    return nullptr;
}

void DataProfile::DeleteAllSlopesPoint()
{
    saver_->DeleteAll_inflection_point();
    for (auto& item : sort_slopespoints_) {
        profile_[item->profile->id - 1].inflectionpoint = nullptr;
    }
    id_index_slopespoints_.clear();
    sort_slopespoints_.clear();
    emit all_deltarezults();
}

size_t DataProfile::GetLenItemProf(double length, size_t index_pofile)
{
    if (length < pr_) {
        qWarning() << __func__ << length << " - длинна меньше "<< pr_ <<"м";
        return index_pofile;
    }
    double len_syscoor = profile_[index_pofile].syscoor + length * 1000;
    size_t i = index_pofile + (length - pr_ + 1) *1000 / sg_ ;
    i = i < profile_.size() ? i : profile_.size() - 1;
    for ( ; i < profile_.size(); ++i) {
        if (profile_[i].syscoor >= len_syscoor) {
            break;
        }
    }
    return i;
}

const ObjectWay* DataProfile::setObjectWay(
        uint32_t spr_obj_id, uint8_t spr_side_id, QString label, uint64_t op_point, uint64_t pr_metka, double length, bool parent, size_t index_pofile, uint32_t id)
{
    ObjectWay temp;
    const SPR_Side* spr_side = GetSPR_Side(spr_side_id);
    if (spr_side) {
        temp.spr_side = spr_side;
    }
    const SPR_Object* spr_obj = GetSPR_Object(spr_obj_id);
    if (id == INT_MAX) {
        temp.lengt = length;
        id = loader_->Last_Index("OBJ_OBJECT_WAY");
        if (spr_obj && spr_obj->lengt) {
            id += 2;
        }
    }
    temp.id = id;
    if (spr_obj) {
        temp.spr_object = spr_obj;
    }
    temp.label = label;
    if (!parent) {
        if (op_point != INT_MAX) {
            temp.operatorpoint = GetOperatorPoint(op_point);
        } else if (pr_metka != INT_MAX) {
            temp.operatorpoint = GetApplyePoint(pr_metka);
        } else if (spr_obj && spr_obj->lengt) {
            qDebug() << "создание произвольной метки оператора";
            //эта ситуация возможна на конце объекта
            size_t prof = GetLenItemProf(length, index_pofile);
            if (prof != index_pofile) {
                temp.operatorpoint = setApplyOperatorPoint(prof);
            }
        }
    }
    objectway_[temp.id] = std::move(temp);
    if (!spr_obj->lengt && saver_)
        saver_->Created_objectway(temp.id);
    return &objectway_[temp.id];
}

ObjectWay* DataProfile::GetUpdateObject(uint32_t id)
{
    return Instrument::FindMap(objectway_, id);
}

const ObjectWay* DataProfile::SetParent(uint32_t parent, uint32_t begin, uint32_t end)
{
    ObjectWay* par = GetUpdateObject(parent);
    ObjectWay* beg = GetUpdateObject(begin);
    ObjectWay* en = GetUpdateObject(end);
    if (par && beg && en) {
        par->begin = beg;
        par->end = en;
        beg->parent = par;
        en->parent = par;
        if (saver_) {
            saver_->Created_objectway(beg->id);
            saver_->Created_objectway(en->id);
            saver_->Created_objectway(par->id);
         }
    } else {
        qDebug() << "- ошибка увязки объектов";
        return nullptr;
    }
    return par;
}

void DataProfile::Cliring_reference_Profile()
{
    for (auto& prof : profile_) {
        prof.point_op = prof.point_abs;
        prof.UpdateProfile();
    }
}

void DataProfile::lifting_Profile(double delta_y)
{
    for (auto& prof : profile_) {
        prof.point_op = prof.point_abs + delta_y;
        prof.UpdateProfile();
    }
}

double DataProfile::Delta_syscoor(const ReferencePoint* rp, const ReferencePoint* rp_1)
{
    if (!rp || !rp_1) {
        qInfo() << __func__ << "не все данные для расчета угла";
        return 0.0;
    }
    double y_d1 = rp_1->objectway->operatorpoint->profile->point_abs - rp->objectway->operatorpoint->profile->point_abs;
    double y_d2 = rp_1->point_op - rp->point_op;
    double x_d = rp_1->objectway->operatorpoint->profile->syscoor - rp->objectway->operatorpoint->profile->syscoor;
    return (y_d1 - y_d2) / x_d;
}

void DataProfile::Compute_Profile() {
    if (referencepoint_.empty()) {
        Cliring_reference_Profile();
        return;
    }

    const auto it = sort_referencepoint_.cbegin();
    const ReferencePoint* rp = *it;
    const double delta_y = rp ? rp->point_op - rp->objectway->operatorpoint->profile->point_abs : 0.0 ;//базовое поднятие

    if (referencepoint_.size() == 1) {
        lifting_Profile(delta_y);
        return;
    }

    auto next = sort_referencepoint_.cbegin();
    ++next;
    const ReferencePoint* rp_1 = *next;

    double delta_angle = Delta_syscoor(rp, rp_1);
    double delta_y_syscoor;

    for (auto& prof : profile_) {

        if (next != sort_referencepoint_.cend() && rp->objectway->operatorpoint->profile->syscoor < prof.syscoor) {
            ++next;
            if (next != sort_referencepoint_.cend()) {
                rp = rp_1;
                rp_1 = *next;
                delta_angle = Delta_syscoor(rp, rp_1);
            }
        }
        delta_y_syscoor = abs(rp->objectway->operatorpoint->profile->syscoor - prof.syscoor) < 1e-9 ? 0 : (prof.syscoor - rp->objectway->operatorpoint->profile->syscoor) * delta_angle;
        prof.point_op = prof.point_abs + delta_y - delta_y_syscoor;
        prof.UpdateProfile();
    }
}

void DataProfile::input_prof(QCPGraphDataContainer &t, uint64_t start)
{
    QCPGraphDataContainer::iterator plotIterator = t.begin();
    auto i = profile_.begin() + start;
    while(plotIterator != t.end())
    {       
        i->plotIterator = plotIterator;
       ++i;
       ++plotIterator;
    }
}

uint32_t DataProfile::GetDopLength()
{
    return pr_;
}

void DataProfile::SaveExitData()
{
    if (saver_) {
        saver_->SAVE_EXIT();
    }
}

bool DataProfile::isvalidmover(int64_t current, int64_t delta)
{
    int64_t new_id = delta + current;
    return new_id > 0 && static_cast<size_t>(new_id) < profile_.size();
}

std::pair<QSet<uint64_t>, bool> DataProfile::GetobjectUpdatedSit(QSet<uint64_t> aboved, int64_t delta)
{
    QSet<uint64_t> temp;
    bool valid = true;
    for (uint64_t obj : aboved) {
        const ObjectWay* item = GetObgectWay(obj);
        if (item && item->parent) {
            if (item->parent->begin->id != obj) {
                temp.insert(item->parent->begin->id);
                valid = !isvalidmover(item->parent->begin->operatorpoint->profile->id - 1,  delta) ?  false : valid;
            } else if (item->parent->end->id != obj) {
                temp.insert(item->parent->end->id);
                valid = !isvalidmover(item->parent->end->operatorpoint->profile->id - 1,  delta) ?  false : valid;
            }
        }
    }
    return {temp, valid};
}

const ObjectWay* DataProfile::GetObgectWayMover(uint64_t object_id, int64_t delta)
{
     ObjectWay* item = Instrument::FindMap(objectway_, object_id);
     if (item) {
         uint64_t prof = item->operatorpoint->profile->id - 1;
         prof += delta;
         item->operatorpoint = profile_[prof].operatorpoint ? profile_[prof].operatorpoint : setApplyOperatorPoint(prof);
         if (saver_)
             saver_->Update_objectway(object_id);
         return item;
     }
     return nullptr;
}

//////////////////////////////////////////////////////////////////////////
/// \brief DataProfile::Compute_Profile_marks
/// \details Условия для оценки спрямленного уклона 1. между точками не менее 100м (static constexpr double min_len = 100000.0)
/// \details                 2. допуск по высоте +- из настроек
/// \details  Оценочная структура, это старт уклона
///
/// /////////////////////////////////////////////////
double DataProfile::Normativ() {
    if (current_file_) {
        switch(current_file_->typeway) {
        case 0:
        {
            return 0.001; //1.0–1.5 - СП 238.1326000.2015, СНиП 32-01-95. Порог точности для тяговых расчетов и допуски на плавность профиля.
        }
        case 1:
        {
            return 0.002; //2.0–2.5 - ПТЭ РФ (Приказ № 286), п. 3.5 . Максимальные допустимые уклоны для размещения станций (2.5‰) и условие безопасности стоянки (2.0‰).
        }

        case 9: // для горок но реально их нет!!!!!!!!!!!!! в БД
        {
            return 0.003; //3.0–4.0 - ВСН 207-89. Требования к расчету скорости скатывания и нормы спрямления для элементов стрелочной зоны и замедляющих позиций.
            //             и Диссертация Корниенко К.И. :
        }
        }
    }
    return 0.001;
}

double DataProfile::Max_Heght_Deviation(size_t id_start, size_t id_end)
{
    double heg_dev = 0.0;
    double curr_len = std::abs(profile_[id_start].syscoor - profile_[id_end].syscoor);
    double curr_ukl =(profile_[id_end].point_op - profile_[id_start].point_op) / curr_len;

    for (uint64_t prof = id_start; prof < id_end; ++prof) {
        double prof_len = std::abs(profile_[prof].syscoor - profile_[id_start].syscoor);
        double prof_op = profile_[id_start].point_op + curr_ukl * prof_len;
        double prev_curr = std::abs(prof_op - profile_[prof].point_op);

        heg_dev = std::max(prev_curr, heg_dev);
    }

    return heg_dev;
}


void DataProfile::Compute_Profile_marks()
{
    qDebug() << QTime::currentTime() << __func__ << "Старт расчета разметки";

    DeleteAllSlopesPoint();

    double eps = Normativ();

   //3 алгоритм
    //1. окно на 100м и уклон по обе стороны от точки оцениваем  ,если перегиб большой то ставим точку
    size_t begin = 0; // Старт сегмента
    size_t midle = 0;
    std::deque<const Profile*> fract;

    fract.push_back(&profile_[0]);

    double ukl_old, len_old;
    double ukl_after, len_after;

    for (size_t i = 0; i < profile_.size(); ++i) {
        if (std::abs(profile_[i].syscoor - profile_[begin].syscoor) < min_len_) {
            continue;
        }
        midle = (begin + i) / 2;

        len_old = abs(profile_[midle].syscoor - profile_[begin].syscoor);
        ukl_old = (profile_[midle].point_op - profile_[begin].point_op) / len_old;

        len_after = abs(profile_[i].syscoor - profile_[midle].syscoor);
        ukl_after = (profile_[i].point_op - profile_[midle].point_op) / len_after;

        if (abs (ukl_old - ukl_after) > eps) {

            fract.push_back(&profile_[midle]);
            begin = midle;

        } else {
            ++begin;
        }
    }

    const Profile* couter = fract.back();
    const Profile* real_prof_couter = &profile_[profile_.size() - 1];
    if (std::abs(couter->syscoor - real_prof_couter->syscoor) < min_len_) {
        fract.pop_back();
    }
    fract.push_back(real_prof_couter);
    qDebug() << QTime::currentTime() << "Точек переломов обнаружено - " <<fract.size();

    //2. Оптимизация с учетом  предельных отклонений
    double h_dop = Setting::ReadSetting(Setting::PROFILEDEVIATION).toDouble(); // допуск по высоте из настроек

    if (fract.size() > 3) {
        std::deque<const Profile*> optimized;
        optimized.push_back(fract[0]);

        size_t seg_start = 0;  //

        for (size_t seg_end = 1; seg_end < fract.size(); ++seg_end) {
            double curr_len = std::abs(fract[seg_end]->syscoor - fract[seg_start]->syscoor);
            if (curr_len > 200000 || optimized.size() < 2) {
                seg_start = seg_end;
                optimized.push_back(fract[seg_end]);
                continue;
            } else {
                 size_t prev = optimized.size() - 2;
                 double prev_heg_dev = Max_Heght_Deviation(prev, seg_end);
                 double prev_heg_next = DBL_MAX;
                 size_t next = seg_end + 1;
                 if (next < fract.size()) {
                    prev_heg_next = Max_Heght_Deviation(seg_start, next);
                 }
                 if (prev_heg_dev < prev_heg_next && prev_heg_dev <h_dop) { //если с предыдущим расхождения небольшие, то заносим его туда
                     optimized.pop_back();
                     optimized.push_back(fract[seg_end]);
                 } else if (prev_heg_next <h_dop) { //если сливаем со следующим след
                     fract[seg_end] = fract[seg_start];
                 }
                 seg_start = seg_end;
            }
        }

//        optimized.push_back(fract.back());

       //Если оптимизация дала результат, заменяем fract
       if (optimized.size() < fract.size()) {
           fract = optimized;
           qDebug() << QTime::currentTime() << "ЭТАП 2: После оптимизации точек переломов - " << fract.size();
       }
    }

    //3. Заносим в окончательные данные c проверка предельных отклонений по высоте

    uint64_t id_new = 0;
    auto item_b = fract.cbegin();
    Created_compslopespoint((*item_b)->id, ++id_new);

    for (auto item_e =++ fract.cbegin(); item_e != fract.cend(); ++item_e) {

        double curr_len = std::abs((*item_e)->syscoor - (*item_b)->syscoor);
        double curr_ukl =((*item_e)->point_op - (*item_b)->point_op) / curr_len;
        uint64_t id_cen = 0;
        double prev = 0.0;

        for (uint64_t prof = (*item_b)->id; prof < (*item_e)->id; ++prof) {

            double prof_len_b = std::abs(profile_[prof].syscoor - (*item_b)->syscoor);
            double prof_len_e = std::abs(profile_[prof].syscoor - (*item_e)->syscoor);

            if (prof_len_b > 100000.0 && prof_len_e > 100000.0) { //если проверяемая точка внутри на 100 м от начала и конца то имеет смысл ее провеерить на превышение

                double prof_op = (*item_b)->point_op + curr_ukl * prof_len_b;
                double prev_curr = std::abs(prof_op - profile_[prof].point_op);

                if (prev_curr >= h_dop && prev < prev_curr) {
                    prev = prev_curr;
                    id_cen = prof;
                }
            }
        }
        if (id_cen != 0) {
            Created_compslopespoint(id_cen, ++id_new);
        }
        Created_compslopespoint((*item_e)->id, ++id_new);
        item_b = item_e;
    }

    //Сохраенние в БД новой разметки
    saver_->CreatedAll_inflection_point();
    emit all_deltarezults();
    qDebug() << QTime::currentTime() << __func__ << "Конец расчета разметки" << sort_slopespoints_.size();
}

void DataProfile::Created_compslopespoint(uint64_t id, uint64_t id_new)
{
//    qDebug() << id_new << id;
    SlopesPoint item;
    item.id = id_new;
    Profile& itemprof = profile_[id - 1];
    if (!itemprof.inflectionpoint) {
        item.profile = &itemprof;
        id_index_slopespoints_[id_new] = std::move(item);
        const SlopesPoint* new_item = &id_index_slopespoints_[id_new];
        sort_slopespoints_.insert(new_item);
        itemprof.inflectionpoint = new_item;
    } else {
        qWarning() << __func__ << "в данной отметки профиля уже есть отметка разметки с id = " << itemprof.inflectionpoint->id;
    }
}

////////////////////////// Кривые
void DataProfile::Clear_Curves_marks()
{
    curves_.clear();
}

void DataProfile::Clear_IdCurve_mark(uint64_t id)
{
    size_t erased = curves_.erase(id);
    if (erased == 0) {
        qInfo() <<"Элемент c id:" << id << "не найден";
    }
}


//считаем что уго лнаклона меньше 0.1 - это или прямая или круговая

void DataProfile::Compute_Curves_marks()
{
    qDebug() << QTime::currentTime() << __func__ << "Старт расчета разметки кривых";

    Clear_Curves_marks();

    enum point_type {
        LINE =  0, //Прямая
        NPK, //Начало переходной кривой
        NKK, //Начало круговой кривой
    };

    point_type current_type = LINE;

    bool curved_region = false; //участок прямой false кривая true
    bool curved_complet = false; //полная кривая, ан начальном этапе если кривая начинается с 0 кривизны , то true

    size_t begin = 0; // Старт сегмента
    size_t midle = 0;

    double cur_cur;
    size_t n;

    double len_old, len_after;
    double cur_old, cur_after;
    for (size_t i = 0; i < profile_.size(); ++i) {

        //1. так сказать режим набора точек (пока не наберем на длинне 40м
        if (std::abs(profile_[i].syscoor - profile_[begin].syscoor) < min_len_) {
            continue;
        }

        midle = (begin + i) / 2; //середина

        len_old = abs(profile_[midle].syscoor - profile_[begin].syscoor);
        cur_old = (profile_[midle].plan_sr - profile_[begin].plan_sr) / len_old;

        len_after = abs(profile_[i].syscoor - profile_[midle].syscoor);
        cur_after = (profile_[i].plan_sr - profile_[midle].plan_sr) / len_after;

        if (!curved_region) {
            if (abs(profile_[midle].plan_sr) < 5) {//на прямой и в 0 ,значит можем начать полную кривую
                curved_complet = true;
            }
            if (curved_complet) {
                if (abs(cur_old) > 14e-5) { //сразу пошла переходная кривая
                    curved_region = true;
                    Created_Curve(&profile_[begin]);
                    current_type = NPK;
                    n = 1;
                    qDebug() << 9999 << cur_old << cur_after;
                } else if (abs(cur_after) > 11e-5) { //пошла с центра кривая
                    curved_region = true;
                    Created_Curve(&profile_[midle]);
                    begin = midle;
                    current_type = NPK;
                    qDebug() << 8888 << cur_old << cur_after;
                }
            }
        } else if (curved_complet) {
            if (abs(profile_[midle].plan_sr) < 5) {
                curved_region = false;
                InsertNew_CurvePoint(curves_.rbegin()->first, &profile_[midle], 0.0);
                begin = midle;
                current_type = LINE;
                qDebug() <<77878 << cur_old << cur_after;
            } else {
                if (current_type == NPK && (abs(cur_old) > 10e-5 && abs(cur_after) < 5e-5)) {
                    begin = midle;
                    InsertNew_CurvePoint(curves_.rbegin()->first, &profile_[midle], profile_[midle].plan_sr);
                    qDebug() <<5555 << cur_old << cur_after;
                    current_type = NKK;
                } else if (current_type == NKK) {
                    if (abs(cur_old) < 5e-5 && abs(cur_after) > 10e-5) {
                        begin = midle;                       
                        InsertNew_CurvePoint(curves_.rbegin()->first, &profile_[midle], profile_[midle].plan_sr);
                        qDebug() <<3333 << cur_old << cur_after;
                        current_type = NPK;
                    }
                }
            }
        }
        ++begin;
    }
    //если на кривой, пробуем ее
    if (curved_region && curved_complet) {
        InsertNew_CurvePoint(curves_.rbegin()->first, &profile_[profile_.size() - 1], 0.0);
    }

    //нормализация круговых кривых
    Normalizated_Curves();

    emit UrovenAll();
    qDebug() << QTime::currentTime() << __func__ << "Конец расчета разметки кривых" << curves_.size();
}

void DataProfile::Created_Curve(const Profile* profile)
{
    uint64_t id_new = curves_.size() > 0 ?  curves_.rbegin()->first + 1 : 1;
    curves_[id_new].id = id_new;
    InsertNew_CurvePoint(id_new, profile, 0.0);
}

void DataProfile::InsertNew_CurvePoint(uint64_t id, const Profile *profile, double val)
{
    uint64_t id_point = curves_[id].planpoints.size();
    curves_[id].planpoints.insert({.id =id_point, .profile = profile, .val = val});
    curves_[id].urovenpoints.insert({.id = id_point, .profile = profile, .val = val});
}

double DataProfile::Curve_radius(const Profile* beg, const Profile* aft, bool ty)
{
    if (!beg || !aft)
        return 0.0;
    double sum = std::accumulate(
        profile_.begin() + beg->id - 1,
        profile_.begin() + aft->id,
        0.0,
        [ty](double acc, const Profile& p) { return ty ? acc + p.plan_sr : acc + p.urov_sr; }
    );
    double diff = static_cast<double>(aft->id) - static_cast<double>(beg->id);
    if (diff < 1e-8)
       return 0.0;
    return sum / std::abs(diff);
}

void DataProfile::Normal_Set(std::set<CurvePoint>& temp, bool ty)
{
    double val;
    std::vector<CurvePoint> vt(temp.begin(),temp.end());
    temp.clear();
    for (size_t i = 0; i < vt.size(); ++i) {
        if (i % 2 != 0 && i + 1 < vt.size()) {
            val = Curve_radius(vt[i].profile, vt[i + 1].profile, ty);
            vt[i].val = val;
            temp.insert(vt[i]);
            ++i;
            vt[i].val = val;
        }
        temp.insert(vt[i]);
    }
}

void DataProfile::Normal_Curve(Curve& cur)
{
    Normal_Set(cur.planpoints, true);
    Normal_Set(cur.urovenpoints, false);
}

void DataProfile::Normalizated_Curves()
{
    for (auto& t : curves_) {
        Normal_Curve(t.second);
    }
}

void DataProfile::Normalizated_CurveID(uint64_t id)
{
    auto it = curves_.find(id);
    if (it != curves_.end()) {
        Normal_Curve(it->second);
    } else {
        qInfo() << __func__ << "Кривая не найдена";
    }
}
