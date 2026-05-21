#include "waycoord.h"

const QString WayCoord::lableTemplate_ = "%1 км %2 м";
const QString WayCoord::Piketaj_ = "%1 + %2";

WayCoord::WayCoord(DATA_APR* data_apr, DataProfile* dataprofile) :
    data_apr_(data_apr),
    dataprofile_(dataprofile),
    pAxis_(QSharedPointer<QCPAxisTickerWay>(new QCPAxisTickerWay))
{}

bool WayCoord::isValid() const {
    return currentanchorpoin_ && currentanchorpoin_->objectway;
}

void WayCoord::Updating()
{
    pAxis_.data()->clear();
    KM_.clear();
    ComputeBinding();
    ComputeAxisWay();
    ComputeAllOperatorpoint();
}


void WayCoord::SetCurrentAnchorPoint(const CurrentAnchorPoint* currentanchorpoin)
{
    pAxis_.data()->clear();
    KM_.clear();
    if (currentanchorpoin && currentanchorpoin->objectway) {
        currentanchorpoin_ = currentanchorpoin;
        Updating();
    } else {
        pAxis_.data()->clear();
        KM_.clear();
        currentanchorpoin_ = nullptr;
        ClearAllOperatorpoint();
    }
    BeginEndFile();
}

int64_t WayCoord::ComputeBeginUpNomSyscoor()
{
    auto it = data_apr_->Findkilometers(currentanchorpoin_->km);
    if (it){
        if (currentanchorpoin_) {
            const ObjectWay* obj = currentanchorpoin_->objectway;
            const OperatorPoint*  metka = obj->operatorpoint;
            const Profile*  prof = metka->profile;
            int64_t km_syscoor = prof->syscoor - (currentanchorpoin_->m - it->beg_M) * 1000;
            return km_syscoor - it->prefix_km;
        }
    }
    return INT_MAX;
}

void WayCoord::ComputeBinding() {
    const std::vector<KM>& data_apr_km = data_apr_->GetKilometers();
    KM_.reserve(data_apr_km.size());
    int64_t current = ComputeBeginUpNomSyscoor();
    for (const auto& KM_apr : data_apr_km) {
        KM_.emplace_back(current + KM_apr.prefix_km);
    }
}

void WayCoord::ComputeAxisWay()
{
    uint8_t piket = 0;//номер пикета
    const std::vector<KM>& data_apr_km = data_apr_->GetKilometers();
    int64_t syscur, end;
    for (size_t i = 0; i < data_apr_km.size(); ++i)
    {
        pAxis_->addKilometr(KM_[i], data_apr_km[i].Km);
        piket = 0;
        syscur = KM_[i] + LENGTH_PIKET;
        end = KM_[i] + (data_apr_km[i].length - 50) * 1000 ;
        while (syscur < end)
        {
           pAxis_->addPiket(syscur, ++piket);
           syscur += LENGTH_PIKET; // 100 метров
        }
    }
}

QSharedPointer<QCPAxisTickerWay>& WayCoord::GetpAxis()
{
    return pAxis_;
}

QString WayCoord::GetLabelWayPoint(int km, int m)
{
    return currentanchorpoin_ && km != INT_MIN && m != INT_MIN ? lableTemplate_.arg(QString::number(km)).arg(QString::number(m)) : QString();
}

QString WayCoord::GetLabelWayPointPiketaj(int km, int m)
{
    return currentanchorpoin_ && km != INT_MIN && m != INT_MIN ? Piketaj_.arg(QString::number(km * 10 + m / 100)).arg(QString::number(m % 100)) : QString();
}

void WayCoord::ClearOperatorpoint(std::map<uint64_t, OperatorPoint>& oper_points)
{
    for (auto& item : oper_points) {
        item.second.km = INT_MIN;
        item.second.m = INT_MIN;
    }
}

void WayCoord::ClearAllOperatorpoint()
{
    ClearOperatorpoint(dataprofile_->getUploadApplyOperatorpoint());
    ClearOperatorpoint(dataprofile_->getUploadOperatorPoint());
}

std::tuple<int, int> WayCoord::KM_M_toSescoor(double syscoor)
{
    size_t index =  Search_index(syscoor);
    int km = INT_MIN, m = INT_MIN;
    if (index != INT_MAX) {
        const std::vector<KM>& data_apr_km = data_apr_->GetKilometers();
        km = data_apr_km[index].Km;
        m = data_apr_km[index].beg_M + (syscoor - KM_[index]) / 1000 ;
    }
    return {km, m};
}

void WayCoord::ComputeNewApplyOperatorpoint(OperatorPoint& apply_operpoin)
{
    int km, m;
    std::tie(km, m) = KM_M_toSescoor(apply_operpoin.profile->syscoor);
    apply_operpoin.km = km;
    apply_operpoin.m = m;
}

void WayCoord::ComputeOperatorpoint(std::map<uint64_t, OperatorPoint> &oper_points)
{
    const std::vector<KM>& data_apr_km = data_apr_->GetKilometers();
    double syscoor = 0.0;
    size_t index;
    for (auto& item : oper_points) {
        syscoor = item.second.profile->syscoor;
        index = Search_index(syscoor);
        if (index == INT_MAX) {
            item.second.km = INT_MIN;
            item.second.m = INT_MIN;
            continue;
        }
        item.second.km = data_apr_km[index].Km;
        item.second.m = data_apr_km[index].beg_M + (syscoor - KM_[index]) / 1000 ;
    }
}

void WayCoord::ComputeAllOperatorpoint()
{
    ComputeOperatorpoint(dataprofile_->getUploadApplyOperatorpoint());
    ComputeOperatorpoint(dataprofile_->getUploadOperatorPoint());
}

size_t WayCoord::Search_index(double syscoor)
{
    if (KM_.empty() || syscoor < static_cast<double>(KM_[0]) || syscoor > static_cast<double>(KM_[KM_.size() - 1])) {
        return INT_MAX;
    }

    size_t beg = 0;
    size_t end = KM_.size() - 1;

    while (beg <= end) {
        size_t mid = beg + (end - beg) / 2;
        double mid_val = static_cast<double>(KM_[mid]);

        if (std::abs(mid_val - syscoor) < 1e-9) {
            return mid;
        }

        if (mid_val < syscoor) {
            if (mid + 1 < KM_.size() &&
                static_cast<double>(KM_[mid + 1]) > syscoor) {
                return mid;
            }
            beg = mid + 1;
        } else {
            if (mid > 0 &&
                static_cast<double>(KM_[mid - 1]) < syscoor) {
                return mid - 1;
            }
            end = mid - 1;
        }
    }
    return INT_MAX;
}

void WayCoord::BeginEndFile()
{
    if (dataprofile_)
    {
        const std::vector<Profile>& prof = dataprofile_->Getprof();
        if (prof.size() > 2) {
            double syscoorMin = prof.at(0).syscoor;
            double syscoorMax = prof.at(prof.size() - 1).syscoor;
            int km, m, km_1, m_1;
            std::tie(km, m) = KM_M_toSescoor(syscoorMin);
            std::tie(km_1, m_1) = KM_M_toSescoor(syscoorMax);
            dataprofile_->SaveBeginEndFile(km, m, km_1, m_1);
//            qDebug() << km << m << km_1 << m_1;
        }
    }
}
