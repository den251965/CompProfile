#include "loaderdatafile.h"
#include "dataprofile.h"

const QString LoaderDataFile::TreeZapDir()
{
    return QCoreApplication::applicationDirPath() + "/DATAOPERATION/LOAD/";
};

LoaderDataFile::LoaderDataFile(BDConnector *file_congress, QObject *parent) :
    QObject(parent),
    file_congress_(file_congress)
{}

LoaderDataFile::~LoaderDataFile()
{}

void LoaderDataFile::LoadData()
{
    DataProfile::getUploadSprObject() = XMLSprObject::LoadSprObject();
    COMPARE_DATA_WITH_NAME(SPR_POINTS);
    COMPARE_DATA_WITH_NAME(SPR_SIDE);
    COMPARE_DATA_WITH_NAME(OBJ_PROFILE_POINTS);
    COMPARE_DATA_WITH_NAME(OBJ_OPRAT);
    COMPARE_DATA_WITH_NAME(OBJ_PRMET_OPRN);
    COMPARE_DATA_WITH_NAME(OBJ_OBJECT_WAY);
    COMPARE_DATA_WITH_NAME(OBJ_POINTS_PIKETAJ);
    COMPARE_DATA_WITH_NAME(OBJ_OPRN_POINTS);
    COMPARE_DATA_WITH_NAME(OBJ_INFLECTION_POINTS);
    COMPARE_DATA_WITH_NAME(SPR_TYPEBORDER);
    COMPARE_DATA_WITH_NAME(OBJ_BORDER_WAY);
}

QSqlQuery LoaderDataFile::GetDataFile(const QString& filepatchquery) {

    if (!file_congress_) {
        return QSqlQuery();
    }
    QSqlQuery query = file_congress_->SQLprepare(filepatchquery);
    if (!query.exec()) {
        qDebug() << filepatchquery << "Ошибка загрузки данных по фаилу:" << query.lastError().text();
        return QSqlQuery();
    }
    return query;
}

void LoaderDataFile::compareData(const QString& name_file_query, std::function<void(QSqlQuery&)> operation)
{
    qInfo() << QTime::currentTime() << "Загрузка данных из " + name_file_query + "....";
    file_congress_->Transact();
    QSqlQuery query(GetDataFile(TreeZapDir() + name_file_query + ".SQL"));
    operation(query);
    file_congress_->Commit();
}

void LoaderDataFile::SPR_POINTS(QSqlQuery& query)
{
    auto& temp_spr_operatorpoint = DataProfile::getUploadSprOperatorpoint();
    struct Operatorpoint_type temp;
    while (query.next())
    {
        temp.id = query.value("ID").toInt();
        temp.NAME = query.value("NAME").toString();
        temp.NAME_SOK = query.value("NAME_SOK").toString();
        temp_spr_operatorpoint[temp.id] = temp;
    }
    qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" << temp_spr_operatorpoint.size() << "- сторонность";
}

void LoaderDataFile::SPR_SIDE(QSqlQuery& query)
{
    auto& temp_spr_side = DataProfile::getUploadSprSide();
    struct SPR_Side temp;
    while (query.next())
    {        
        temp.id = query.value("ID").toInt();
        temp.NAME = query.value("NAME").toString();
        temp.NAME_SOK = query.value("S_NAME").toString();
        temp_spr_side[temp.id] = temp;
    }
    qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__<< ":" << temp_spr_side.size() << "- типов отметок";
}

void LoaderDataFile::OBJ_PROFILE_POINTS(QSqlQuery& query)
{
    auto& temp_profile = DataProfile::getUploadProfile();

    temp_profile.reserve(file_congress_->INDECS("OBJ_PROFILE_POINTS"));
    while (query.next())
    {
        struct Profile temp(query.value("ID").toInt(), query.value("SYSCOORD").toDouble(),
                            query.value("PROF_ABS").toDouble(), query.value("UKL").toDouble(),
                            query.value("PLAN").toDouble(), query.value("PLAN_SR").toDouble(),
                            query.value("UROV").toDouble(), query.value("UROV_SR").toDouble());
        temp_profile.emplace_back(std::move(temp));
    }
    qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" << temp_profile.size() << "- отметок профиля";
}

void LoaderDataFile::OBJ_OPRAT(QSqlQuery& query)
{
    auto& temp_operatorpoint = DataProfile::getUploadOperatorPoint();
    auto& profile = DataProfile::getUploadProfile();

    while (query.next())
    {
        struct OperatorPoint temp;
        temp.id = query.value("ID").toInt();
        uint64_t id_prof = query.value("ID_OBJ_PROFILE_POINTS").toUInt() - 1;
        temp.profile = DataProfile::GetItemProfile(id_prof);
        if (!temp.profile) {
            qInfo() << QTime::currentTime() <<"Ошибка :" << __func__ << ":" <<" - невалидный ID_OBJ_PROFILE_POINTS";
        }        
        temp.type = DataProfile::GetOperatorpoint_type(query.value("ID_SPR_POINTS").toInt());
        if (!temp.type)
             qInfo() << QTime::currentTime() <<"Ошибка :" << __func__ << ":" <<" - невалидный ID_SPR_POINTS";
        temp_operatorpoint[temp.id] = std::move(temp);
        if (id_prof >= 0 && id_prof < profile.size()) {
            profile[id_prof].operatorpoint = &temp_operatorpoint[temp.id];
        } else {
             qInfo() << QTime::currentTime() <<"Ошибка :" << __func__ << ":" <<" - невалидный ID_OBJ_PROFILE_POINTS";
        }
    }
    qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" << temp_operatorpoint.size() << "- отметок оператора";
}

void LoaderDataFile::OBJ_PRMET_OPRN(QSqlQuery& query)
{
    auto& temp_apply_operatorpoint = DataProfile::getUploadApplyOperatorpoint();
    auto& profile = DataProfile::getUploadProfile();
    auto& spr = DataProfile::getUploadSprOperatorpoint();

    while (query.next())
    {
        struct OperatorPoint temp;
        temp.id = query.value("ID").toInt();
        uint64_t id_prof = query.value("ID_OBJ_PROFILE_POINTS").toUInt() - 1;
        if (id_prof >= 0 && id_prof < profile.size()) {
            temp.profile = &profile[id_prof];
        } else {
            qInfo() << QTime::currentTime() <<"Ошибка :" << __func__ << ":" <<" - невалидный ID_OBJ_PROFILE_POINTS";
        }
        auto it = spr.find(query.value("ID_SPR_POINTS").toInt());
        temp.type = it != spr.end() ? &it->second : nullptr;
        if (!temp.type)
             qInfo() << QTime::currentTime() <<"Ошибка :" << __func__ << ":" <<" - невалидный ID_SPR_POINTS";
        temp_apply_operatorpoint[temp.id] = std::move(temp);
    }
    qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" << temp_apply_operatorpoint.size() << "- отметок оператора";
}

void LoaderDataFile::OBJ_OBJECT_WAY(QSqlQuery& query)
{
    auto& temp_objectway = DataProfile::getUploadObjectWay();
    auto& operatorpoint = DataProfile::getUploadOperatorPoint();
    auto& applyoperatorpoint = DataProfile::getUploadApplyOperatorpoint();

    struct ObjectWay temp;
    while (query.next())
    {
        struct ObjectWay temp;
        temp.id = query.value("ID").toUInt();
        temp.lengt = query.value("LENGT").toInt();
        temp.spr_object = &DataProfile::getUploadSprObject()[query.value("ID_SPR_TYPEOBJ").toUInt()];

        if (query.value("ID_OBJ_PRMET_OPRN").toInt() > 0) {
            auto it = applyoperatorpoint.find(query.value("ID_OBJ_PRMET_OPRN").toInt());
            temp.operatorpoint = it != applyoperatorpoint.end() ? &it->second : nullptr;
            if (!temp.operatorpoint)
                qInfo() << QTime::currentTime() <<"Ошибка :" << __func__ << " id_ obj" << temp.id << ":" <<" - невалидный ID_OBJ_PRMET_OPRN";
        } else if (query.value("ID_OBJ_OPRAT").toInt() > 0) {
            auto it = operatorpoint.find(query.value("ID_OBJ_OPRAT").toInt());
            temp.operatorpoint = it != operatorpoint.end() ? &it->second : nullptr;
            if (!temp.operatorpoint)
                qInfo() << QTime::currentTime() <<"Ошибка : " << __func__ << " id_ obj" << temp.id <<" :" <<" - невалидный ID_OBJ_OPRAT";
        }

        temp.parent = (query.value("ID_OBJ_OBJECT_WAY_PARENT").toInt() > 0) ? &temp_objectway[query.value("ID_OBJ_OBJECT_WAY_PARENT").toInt()] : nullptr;
        temp.begin = (query.value("ID_OBJ_OBJECT_WAY_BEGIN").toInt() > 0) ? &temp_objectway[query.value("ID_OBJ_OBJECT_WAY_BEGIN").toInt()] : nullptr;
        temp.end = (query.value("ID_OBJ_OBJECT_WAY_END").toInt() > 0) ? &temp_objectway[query.value("ID_OBJ_OBJECT_WAY_END").toInt()] : nullptr;        
        temp.spr_side = &DataProfile::getUploadSprSide()[query.value("ID_SPR_SIDE").toInt()];
        temp.label = query.value("NAME").toString();
        temp_objectway[temp.id] = std::move(temp);
    }
    qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" << temp_objectway.size() << "- объектов пути";
}

void LoaderDataFile::OBJ_POINTS_PIKETAJ(QSqlQuery& query)
{
    auto& temp_currentanchorpoin = DataProfile::getUploadCurrentAnchorPoint();;

    while (query.next())
    {
        if (query.value("ID_OBJ_OBJECT_WAY").toUInt() > 0) {
            temp_currentanchorpoin.id = query.value("ID").toUInt();
            temp_currentanchorpoin.objectway =DataProfile::GetObgectWay(query.value("ID_OBJ_OBJECT_WAY").toUInt());
            if (!temp_currentanchorpoin.objectway) {
                qInfo() << QTime::currentTime() <<"Ошибка :" << __func__ << ":" <<" - отсутствует ID_OBJ_OBJECT_WAY";
            }
            temp_currentanchorpoin.km = query.value("KM").toInt();
            temp_currentanchorpoin.m = query.value("M").toInt();
            qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" << temp_currentanchorpoin.km << temp_currentanchorpoin.m << "- привязка пикетажа";
        } else {
            qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" <<"- отсутствует";
        }
    }
}

void LoaderDataFile::OBJ_OPRN_POINTS(QSqlQuery& query)
{
    auto& temp_referencepoint = DataProfile::getUploadReferencePoint();
    auto& temp_set = DataProfile::getUploadsort_referencepoint();

    struct ReferencePoint temp;
    while (query.next())
    {
        temp.id = query.value("ID").toUInt();
        temp.objectway =DataProfile::GetObgectWay(query.value("ID_OBJ_OBJECT_WAY").toUInt());
        if (!temp.objectway) {
            qInfo() << QTime::currentTime() <<"Ошибка :" << __func__ << ":" <<"- отсутствует ID_OBJ_OBJECT_WAY";
        }
        temp.point_op = query.value("PROF_OPR").toDouble();
        temp_referencepoint[temp.id] = temp;
        temp_set.insert(&temp_referencepoint[temp.id]);
    }
    qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" << temp_referencepoint.size() << "- опорных отметок профиля пути";
}

void LoaderDataFile::OBJ_INFLECTION_POINTS(QSqlQuery& query)
{
    auto& profile = DataProfile::getUploadProfile();
    auto& temp_set = DataProfile::getUploadsort_slopespoints();
    auto& temp_map = DataProfile::getUpload_slopespoints();

    struct SlopesPoint temp;
    const SlopesPoint* item_temp = &temp;
    uint64_t id_prof = 0;
    while (query.next())
    {
        temp.id = query.value("ID").toInt();
        id_prof = query.value("ID_OBJ_PROFILE_POINTS").toUInt() -  1;
        temp.profile = DataProfile::GetItemProfile(id_prof);
        if (!temp.profile) {
             qWarning() << QTime::currentTime() << "Ошибка :" << __func__ << ":" << id_prof << " - невалидный ID_OBJ_PROFILE_POINTS";
        }
        temp_map[temp.id] = temp;
        item_temp = &temp_map[temp.id];
        temp_set.insert(item_temp);
        profile[id_prof].inflectionpoint = item_temp;
    }
    qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" << temp_set.size() << "- точек разметки профиля пути";
}

void LoaderDataFile::SPR_TYPEBORDER(QSqlQuery& query)
{
    auto& spr_typeborder = DataProfile::getUploadSPRBorderWay();

    struct SPR_BorderWay temp;
    while (query.next())
    {
        temp.id = query.value("ID").toInt();
        temp.NAME = query.value("NAME").toString();
        spr_typeborder[temp.id] = temp;
    }
    qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" << spr_typeborder.size() << "- типы границ";
}

void LoaderDataFile::OBJ_BORDER_WAY(QSqlQuery& query)
{
    auto& border = DataProfile::getUploadBorderWay();

    struct BorderWay temp;
    while (query.next())
    {
        temp.id = query.value("ID").toInt();
        ObjectWay* obj = DataProfile::GetUpdateObject(query.value("ID_OBJ_OBJECT_WAY").toUInt());
        if (!obj) {
            qInfo() << QTime::currentTime() <<"Ошибка :" << __func__ << ":" <<" - отсутствует ID_OBJ_OBJECT_WAY";
        }
        temp.parent = obj;
        temp.type = DataProfile::GetSPR_BorderWay(query.value("ID_SPR_TYPEBORDER").toUInt());
        if (!temp.type) {
            qInfo() << QTime::currentTime() <<"Ошибка :" << __func__ << ":" <<" - отсутствует ID_SPR_TYPEBORDERY";
        }
        border[temp.id] = temp;
        obj->border = &border[temp.id];
    }
    qInfo() << QTime::currentTime() << "Загружено данных из "<< __func__ << ":" << border.size() << "- границ";
}

uint64_t LoaderDataFile::Last_Index(const QString& table)
{
    return file_congress_->INDECS(table) + 1;
}
