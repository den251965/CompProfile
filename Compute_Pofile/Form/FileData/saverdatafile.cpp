#include "saverdatafile.h"
#include "dataprofile.h"

const QString SaverDataFile::TreeZapDir()
{
    return QCoreApplication::applicationDirPath() + "/DATAOPERATION/SAVE/";
};

SaverDataFile::SaverDataFile(BDConnector* file_congress, QObject* parent) :
    QObject(parent),
    file_congress_(file_congress)
{}

SaverDataFile::~SaverDataFile()
{}

void SaverDataFile::SAVE_EXIT()
{
    file_congress_->CLEARTABLE("COMPUTE_REFERENCE_POINT");
    file_congress_->CLEARTABLE("COMPUTE_OPER_POINTS_WAYCOORD");
    file_congress_->CLEARTABLE("COMPUTE_APPLY_POINTS_WAYCOORD");
    COMPARE_DATA_WITH_NAME(COMPUTE_REFERENCE_POINT);
    COMPARE_DATA_WITH_NAME(COMPUTE_OPER_POINTS_WAYCOORD);
    COMPARE_DATA_WITH_NAME(COMPUTE_APPLY_POINTS_WAYCOORD);
}

void SaverDataFile::compareData(const QString& name_file_query, std::function<void(QSqlQuery&)> operation)
{
    qInfo() << QTime::currentTime() << "Сохранение данных в " + name_file_query + "....";
    file_congress_->Transact();
    QSqlQuery query(file_congress_->SQLprepare(TreeZapDir() + name_file_query + ".SQL"));
    operation(query);
    file_congress_->Commit();
}

void SaverDataFile::COMPUTE_REFERENCE_POINT(QSqlQuery &query)
{
    QVariantList ids, point_op;
    const auto& ref_prf = DataProfile::getUploadProfile();
    for (auto item : ref_prf) {
        ids << item.id;
        point_op << item.point_op;
    }
    if (!ids.isEmpty()) {
            query.addBindValue(ids);
            query.addBindValue(point_op);
    }
    file_congress_->EXECBATCH(__func__, query);
}

void SaverDataFile::comp_operpoint(const std::map<uint64_t, OperatorPoint>& op, QSqlQuery &query)
{
    const CurrentAnchorPoint* item_1 = DataProfile::GetCurrentAnchorPoint();
    if (item_1) {
        for (auto item : op) {
            query.bindValue(":p1", item.second.id);
            query.bindValue(":p2", item.second.km);
            query.bindValue(":p3", item.second.m);
            file_congress_->EXEC(__func__, query);
        }
    }
}

void SaverDataFile::COMPUTE_OPER_POINTS_WAYCOORD(QSqlQuery &query)
{
    comp_operpoint(DataProfile::Getoperatorpoint(), query);
}

void SaverDataFile::COMPUTE_APPLY_POINTS_WAYCOORD(QSqlQuery &query)
{
    comp_operpoint(DataProfile::GetApplyoperatorpoint(), query);
}

void  SaverDataFile::comp_prmetpoint(uint64_t id, QSqlQuery &query)
{
    const OperatorPoint* item = DataProfile::GetApplyePoint(id);
    if (item ) {
        query.bindValue(":p1", item->id);
        query.bindValue(":p2", item->profile->id);
        query.bindValue(":p3", item->type->id);
        file_congress_->EXEC(__func__, query);
    }
}

void SaverDataFile::Created_apply_point(uint64_t id)
{
    compareData("CREATE_OBJ_PRMET_OPRN", [this, id](QSqlQuery& query){ comp_prmetpoint(id, query); });
}

void SaverDataFile::Update_apply_point(uint64_t id)
{
    compareData("UPDATE_OBJ_PRMET_OPRN", [this, id](QSqlQuery& query){ comp_prmetpoint(id, query); });
}

void SaverDataFile::Delete_apply_point(uint64_t id)
{
    file_congress_->DELETEOFINDEX("OBJ_PRMET_OPRN", id);
}

void SaverDataFile::comp_objway(uint64_t id, QSqlQuery &query)
{
    const ObjectWay* item = DataProfile::GetObgectWay(id);
    if (item ) {
        query.bindValue(":p1", item->id);
        query.bindValue(":p2", (item->operatorpoint && item->operatorpoint->type->id == 0) ? QString::number(item->operatorpoint->id) : "-1");
        query.bindValue(":p3", item->parent ? QString::number(item->parent->id) : "-1");
        query.bindValue(":p4", item->begin ? QString::number(item->begin->id) : "-1");
        query.bindValue(":p5", item->spr_object ? QString::number(item->spr_object->id) : "-1");
        query.bindValue(":p6", item->lengt > DataProfile::GetDopLength() ? QString::number(item->lengt) : "0");
        query.bindValue(":p7", item->label);
        query.bindValue(":p8", item->spr_side ? item->spr_side->id : 0);
        query.bindValue(":p9", item->end ? QString::number(item->end->id) : "-1");
        query.bindValue(":p10", (item->operatorpoint && item->operatorpoint->type->id > 0) ? QString::number(item->operatorpoint->id) : "-1");
        file_congress_->EXEC(__func__, query);
    }
}

void SaverDataFile::Created_objectway(uint64_t id)
{
    compareData("CREATE_OBJ_OBJECT_WAY", [this, id](QSqlQuery& query){ comp_objway(id, query);  });
}

void SaverDataFile::Update_objectway(uint64_t id)
{
    compareData("UPDATE_OBJ_OBJECT_WAY", [this, id](QSqlQuery& query){ comp_objway(id, query);  });
}

void SaverDataFile::Delete_objectway(uint64_t id)
{
    file_congress_->DELETEOFINDEX("OBJ_OBJECT_WAY", id);
}

void SaverDataFile::comp_reference(uint64_t id, QSqlQuery &query)
{
    const ReferencePoint* item = DataProfile::GetReferencePoint(id);
    if (item ) {
        query.bindValue(":p1", item->id);
        query.bindValue(":p2", item->objectway ? item->objectway->id : -1);
        query.bindValue(":p3", item->point_op);
        file_congress_->EXEC(__func__, query);
    }
}

void SaverDataFile::Created_reference_point(uint64_t id)
{
    compareData("CREATE_OBJ_OPRN_POINTS", [this, id](QSqlQuery& query){ comp_reference(id, query); });
}

void SaverDataFile::Update_reference_point(uint64_t id)
{
    compareData("UPDATE_OBJ_OPRN_POINTS", [this, id](QSqlQuery& query){ comp_reference(id, query); });
}

void SaverDataFile::Delete_reference_point(uint64_t id)
{
    file_congress_->DELETEOFINDEX("OBJ_OPRN_POINTS", id);
}

void SaverDataFile::comp_piketaje(QSqlQuery &query)
{
    const CurrentAnchorPoint* item = DataProfile::GetCurrentAnchorPoint();
    if (item ) {
        query.bindValue(":p1", item->id);
        query.bindValue(":p2", item->objectway ? item->objectway->id : -1);
        query.bindValue(":p3", item->km);
        query.bindValue(":p4", item->m);
        file_congress_->EXEC(__func__, query);
    }
}

void SaverDataFile::Created_piketaj()
{
    compareData("CREATE_OBJ_POINTS_PIKETAJ", [this](QSqlQuery& query){ comp_piketaje(query); });
}

void SaverDataFile::Update_piketaj()
{
    compareData("UPDATE_OBJ_POINTS_PIKETAJ", [this](QSqlQuery& query){ comp_piketaje(query); });
}

void SaverDataFile::Delete_piketaj()
{
    file_congress_->CLEARTABLE("OBJ_POINTS_PIKETAJ");
}

void SaverDataFile::comp_inflection_point(uint64_t id, QSqlQuery &query)
{
    const SlopesPoint* item = DataProfile::GetSlopesPoint(id);
    if (item) {
        query.bindValue(":p1", item->id);
        query.bindValue(":p2",item->profile->id);
        file_congress_->EXEC(__func__, query);
    }
}

void SaverDataFile::comp_all_inflection_point(QSqlQuery &query)
{
    QVariantList ids, prof;
    const auto& ref_prf = DataProfile::getUploadsort_slopespoints();
    for (auto& item : ref_prf) {
        ids << item->id;
        prof << item->profile->id;
    }
    if (!ids.isEmpty()) {
        query.addBindValue(ids);
        query.addBindValue(prof);
        file_congress_->EXECBATCH(__func__, query);
    }
}

void SaverDataFile::Created_inflection_point(uint64_t id)
{
    compareData("CREATE_OBJ_INFLECTION_POINTS", [this, id](QSqlQuery& query){ comp_inflection_point(id, query); });
}

void SaverDataFile::Update_inflection_point(uint64_t id)
{
    compareData("UPDATE_OBJ_INFLECTION_POINTS", [this, id](QSqlQuery& query){ comp_inflection_point(id, query); });
}

void SaverDataFile::Delete_inflection_point(uint64_t id)
{
    file_congress_->DELETEOFINDEX("OBJ_INFLECTION_POINTS", id);
}

void SaverDataFile::DeleteAll_inflection_point()
{
    file_congress_->CLEARTABLE("OBJ_INFLECTION_POINTS");
}

void SaverDataFile::CreatedAll_inflection_point()
{
    compareData("CREATE_ALL_OBJ_INFLECTION_POINTS", [this](QSqlQuery& query){ comp_all_inflection_point(query); });
}

void SaverDataFile::comp_begin_end(int km, int m, int km_1, int m_1, QSqlQuery &query)
{
    query.bindValue(":p2", km);
    query.bindValue(":p3", m);
    query.bindValue(":p4", km_1);
    query.bindValue(":p5", m_1);
    file_congress_->EXEC(__func__, query);
}

void SaverDataFile::Save_begin_end(int km, int m, int km_1, int m_1)
{
    compareData("UPDATE_APR_PASS_GRAN", [km, m, km_1, m_1, this](QSqlQuery& query){ comp_begin_end(km, m, km_1, m_1, query); });
}

void SaverDataFile::Delete_borderway(uint8_t id)
{
    file_congress_->DELETEOFINDEX("OBJ_BORDER_WAY", id);
}

void SaverDataFile::comp_borderway(uint8_t id, QSqlQuery &query)
{
    const BorderWay* item = DataProfile::Get_BorderWay(id);
    if (item ) {
        query.bindValue(":p1", item->id);
        query.bindValue(":p2", item->parent->id);
        query.bindValue(":p3", item->type->id);
        file_congress_->EXEC(__func__, query);
    }
}

void SaverDataFile::Update_borderway(uint8_t id)
{
    compareData("UPDATE_OBJ_BORDER_WAY", [this, id](QSqlQuery& query){ comp_borderway(id, query); });
}

void SaverDataFile::Created_borderway(uint8_t id)
{
    compareData("CREATE_OBJ_BORDER_WAY", [this, id](QSqlQuery& query){ comp_borderway(id, query); });
}
