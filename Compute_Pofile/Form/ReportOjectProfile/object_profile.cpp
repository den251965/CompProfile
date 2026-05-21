#include "object_profile.h"

template<typename T>
void ReportObjectProfile::clearprimitive(T *&pixmapItem)
{
    if (pixmapItem) {
        customplot_->removeItem(pixmapItem);
        pixmapItem = nullptr;
    }
};

ReportObjectProfile::PicsObjectWay::PicsObjectWay(QCustomPlot* customplot, uint32_t key, const SPR_Object *spr_obj) : spr_obj(spr_obj)
{
    // Картинка
    pic = new QCPItemPixmap(customplot);
    pic->setProperty("type", type_object);
    pic->setProperty("id", key);
    pic->setScaled(false, Qt::IgnoreAspectRatio);
    pic->topLeft->setType(QCPItemPosition::ptPlotCoords);
    pic->setSelectedPen(QPen(Qt::NoPen));
    SetPic();

    //лэйбл объекта
    label = new QCPItemText(customplot);
    label->setProperty("type", type_object);
    label->setProperty("id", key);
    label->setParent(pic);
    label->setRotation(angle);
    label->setPositionAlignment(Qt::AlignBottom | Qt::AlignLeft);
    label->setSelectable(false);

    //лейбл километража
    waycoord = new QCPItemText(customplot);
    waycoord->setProperty("type", type_object);
    waycoord->setProperty("id", key);
    waycoord->setParent(pic);
    waycoord->setRotation(angle);
    waycoord->setPositionAlignment(Qt::AlignTop | Qt::AlignLeft);
    waycoord->setSelectable(false);

    //линия к картинке
    line = new QCPItemLine(customplot);
    line->setProperty("type", type_object);
    line->setProperty("id", key);
    line->setParent(pic);
    line->end->setParentAnchor(pic->topLeft);
    line->setSelectable(false);
}

ReportObjectProfile::PicsObjectWay::~PicsObjectWay()
{
    Clear();
}

void ReportObjectProfile::PicsObjectWay::Clear()
{
    auto safeRemove = [](auto& item) {
        if (item && item->parentPlot()) {
            item->parentPlot()->removeItem(item);
        }
        item = nullptr;
    };

    safeRemove(line);
    safeRemove(label);
    safeRemove(waycoord);
    safeRemove(dob_pic);
    safeRemove(pic);
}

void ReportObjectProfile::PicsObjectWay::SetPic(bool sel) {
    pic->setPixmap(Instrument::setSVGRender( !sel ? spr_obj->Razm : spr_obj->Razm_select));
}

ReportObjectProfile::ReportObjectProfile(DataProfile *dataprofile, QCustomPlot* customplot, KeyMoveScaled* scaled, WayCoord* x_axis, QObject* parent) :
    QObject(parent),
    customplot_(customplot),
    dataprofile_(dataprofile),
    scaled_(scaled),
    x_axis_(x_axis)
{
    qDebug() << "Стартуем" << __func__;
    setup_customplot();
    setup_axiswaycoord();

    LoadDataProfilGraf();
    AllObjectWay();
    AllCompCluster();

    name_lable_report();

    customplot_->replot();
     qDebug() << "Загружено" << __func__;
}

ReportObjectProfile::~ReportObjectProfile()
{
    qDebug() << "Закрытие ReportObjectProfile";
}

void ReportObjectProfile::cleanup()
{
    pic_objectway_.clear();
    customplot_->clearPlottables();
    customplot_->replot();
}

void ReportObjectProfile::setup_customplot()
{
    customplot_->setFocusPolicy(Qt::StrongFocus); // разрешить фокус
    customplot_->setFocus(); // установить фокус
    customplot_->setInteractions(QCP::iSelectItems);//добавляем интерактив к объектам
    //Профиль
    Gr_profil_ = customplot_->addGraph();//Создаем новый график 0
    Gr_profil_->setPen(QPen(Qt::blue));
}

void ReportObjectProfile::setup_axiswaycoord()
{
    customplot_->xAxis->setTicker(x_axis_->GetpAxis());
    customplot_->xAxis->grid()->setPen(QPen (Qt::black, 2, Qt::DotLine));
    customplot_->xAxis->setSubTicks(true);
    customplot_->xAxis->grid()->setSubGridVisible(true);// отображение линий подсетки
    const QPen t1(Qt::black, 2, Qt::DotLine);//километры
    const QPen t2(Qt::black, 1, Qt::DotLine);//пикеты
    customplot_->xAxis->grid()->setPen(t1); // Перо км
    customplot_->xAxis->grid()->setSubGridPen(t2);//Перо м
    QVector<double> positions;
    QVector<QString> labels;
    QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);

    std::tuple<uint64_t, uint64_t> border = dataprofile_->Min_Max_Border();
    uint64_t id_min = std::get<0>(border);
    uint64_t id_max = std::get<1>(border);
    if (id_min == INT_MAX || id_max == INT_MAX) {
        return;
    }

    auto item_graf = dataprofile_->Getprof()[id_min - 1];
    QPointF pos = Instrument::setPointGraF(item_graf.syscoor, item_graf.point_op);

    positions << pos.y();
    labels << "                                                  ";
    textTicker->addTicks(positions, labels);
    customplot_->yAxis->setTicker(textTicker);
    customplot_->yAxis->grid()->setPen(QPen(Qt::NoPen));
}

void ReportObjectProfile::LoadDataProfilGraf()
{
    QSharedPointer<QCPGraphDataContainer> pData = QSharedPointer<QCPGraphDataContainer>(new QCPGraphDataContainer);
    Gr_profil_->setData(pData);
    QPointF pos;

    std::tuple<uint64_t, uint64_t> border = dataprofile_->Min_Max_Border();
    uint64_t id_min = std::get<0>(border);
    uint64_t id_max = std::get<1>(border);
    if (id_min == INT_MAX || id_max == INT_MAX) {
        return;
    }

    for (auto &item_graf : dataprofile_->Getprof())
    {
        if (id_min <= item_graf.id && id_max >= item_graf.id) {
            pos = Instrument::setPointGraF(item_graf.syscoor, item_graf.point_op);
            QCPGraphData iter(pos.x(), pos.y());
            pData->add(std::move(iter));
        }
    }
    dataprofile_->input_prof(*pData, id_min - 1);
}

void ReportObjectProfile::StartWindow()
{
    if (scaled_) {
        if (Gr_profil_) {
            QCPGraphDataContainer* container = Gr_profil_->data().get();
            if (container && !container->isEmpty()) {
                auto firstPoint = container->begin();
                auto endPoint = container->begin() + container->size() - 1;
                if (firstPoint) {
                    scaled_->setRangetGraf_X(firstPoint->key - 150000.0, endPoint->key + 1000.0);
                    scaled_->setRangetGraf_Y(firstPoint->value - 5.0, endPoint->value + 5.0);
                }
            }
        }
    }
}

void ReportObjectProfile::AllObjectWay()
{
    std::tuple<uint64_t, uint64_t> border = dataprofile_->Min_Max_Border();
    uint64_t id_min = std::get<0>(border);
    uint64_t id_max = std::get<1>(border);
    if (id_min == INT_MAX || id_max == INT_MAX) {
        return;
    }

    for (const auto& item_graf : dataprofile_->GetObjectWay())
    {
        if (item_graf.second.operatorpoint && id_min <= item_graf.second.operatorpoint->profile->id
                && id_max >= item_graf.second.operatorpoint->profile->id) {
            SetObjectWay(item_graf.first, item_graf.second);
        }
    }
}

void  ReportObjectProfile::SetObjectWay(uint32_t key, const ObjectWay& item)
{
    if (item.begin || item.end || !item.spr_object || item.spr_object->Razm.isEmpty()) {
        return;
    }

    const SPR_Object* type = item.spr_object;
    SetupBaseElement(key, item.spr_object);

    // Настройка позиционирования в зависимости от типа
    if (!type->Razm_pol) {
        SetupAboveProfileElements(key, type);
    } else {
        SetupBelowProfileElements(key);
    }
    SetupDataPixLoad(key, item);
    SetupPixCoord(key, item);
    SetCluster(item, type);
}

void ReportObjectProfile::SetupBaseElement(uint32_t key, const SPR_Object* type)
{
    pic_objectway_.emplace(
        std::piecewise_construct,
        std::forward_as_tuple(key),
        std::forward_as_tuple(customplot_, key, type)
    );
}

void ReportObjectProfile::SetupAboveProfileElements(uint32_t key, const SPR_Object* type)
{
    PicsObjectWay& item = pic_objectway_[key];

    if (type->dop_Razm.isEmpty()) {
        item.label->position->setParentAnchor(item.pic->topLeft);
        item.waycoord->position->setParentAnchor(item.pic->topLeft);
    } else {
        CreateAdditionalPixmap(key, type);
        item.label->position->setParentAnchor(item.pic->top);
        item.waycoord->position->setParentAnchor(item.pic->top);
    }
}

void ReportObjectProfile::SetupBelowProfileElements(uint32_t key)
{
    PicsObjectWay& item = pic_objectway_[key];
    item.pic->setPolojOtnProfil(-1);

    item.label->position->setParentAnchor(item.pic->bottom);
    item.waycoord->position->setParentAnchor(item.pic->bottom);
}

void ReportObjectProfile::CreateAdditionalPixmap(uint32_t key, const SPR_Object* type)
{
    PicsObjectWay& item = pic_objectway_[key];
    QCPItemPixmap *additionalOppt = new QCPItemPixmap(customplot_);
    item.dob_pic = additionalOppt;

    additionalOppt->setProperty("type", type_object);
    additionalOppt->setProperty("id", key);

    additionalOppt->setPixmap(Instrument::setSVGRender(type->dop_Razm));

    additionalOppt->setScaled(false, Qt::IgnoreAspectRatio);
    additionalOppt->setSelectedPen(QPen(Qt::NoPen));
    additionalOppt->topLeft->setParentAnchor(item.pic->top);
}

void ReportObjectProfile::SetupDataPixLoad(uint32_t key, const ObjectWay& item)
{
    PicsObjectWay& item_pic = pic_objectway_[key];
    item_pic.label->setText(item.label);
    item_pic.waycoord->setText(x_axis_->GetLabelWayPointPiketaj(item.operatorpoint->km, item.operatorpoint->m));
}

void ReportObjectProfile::SetupPixCoord(uint32_t key, const ObjectWay& item)
{
    PicsObjectWay& item_pic = pic_objectway_[key];
    if (item.operatorpoint->profile && item.operatorpoint->profile->plotIterator) {
        item_pic.line->start->setCoords(item.operatorpoint->profile->plotIterator->key, item.operatorpoint->profile->plotIterator->value);
    } else {
        qDebug() << "Отсутствует точка на графике или она за пределами графика";
    }
}

void ReportObjectProfile::SetCluster(const ObjectWay& item, const SPR_Object* type)
{
    double key = item.operatorpoint->profile->syscoor;
    if (!type->Razm_pol) {
        above_clusters_[key].object.insert(item.id);
        above_clusters_[key].metka = item.operatorpoint;
    } else {
        below_clusters_[key].object.insert(item.id);
        below_clusters_[key].metka = item.operatorpoint;
    }
}

void ReportObjectProfile::AllCompCluster()
{
    SetCompClusterS(above_clusters_, ySpacing_);
    SetCompClusterS(below_clusters_, - ySpacing_);
}

void ReportObjectProfile::SetCompClusterS(QMap<double, ObjectCluster>& clusters, double y)
{
    if (clusters.size() == 0)
        return;
    double prev = clusters.cbegin()->metka->profile->syscoor; //стартовый ключ
    for (auto& item : clusters) {
        CalculateBorderCluster(item);
        if (prev != item.metka->profile->syscoor) {
            item.baseShift = CompbaseShift(clusters[prev], item);
        } else {
            item.baseShift = 0;
        }
        prev = item.metka->profile->syscoor;
        setPosObjecWayCluster(item, y);
    }
}

void ReportObjectProfile::CalculateBorderCluster(ObjectCluster& cluster)
{
    double syscoor = cluster.metka->profile->syscoor;
    double delta = clusterSpacing_ * cluster.object.size() / 2;
    cluster.startX = syscoor - delta ;
    cluster.endX = syscoor + delta;
}

double ReportObjectProfile::CompbaseShift(ObjectCluster& prev, ObjectCluster& next)
{
    double syscoor_prevend = prev.endX + prev.baseShift;
    return syscoor_prevend > next.startX ? syscoor_prevend - next.startX : 0;
}

void ReportObjectProfile::setPosObjecWayCluster(ObjectCluster& cluster, double y)
{
    double x = cluster.startX + cluster.baseShift;
    for (auto& item : cluster.object)
    {
        auto it = pic_objectway_.find(item);
        if  (it != pic_objectway_.end()) {
//            qDebug() << item << x << cluster.metka->profile->point_op + y << cluster.baseShift;
            pic_objectway_[item].pic->topLeft->setCoords(Instrument::setPointGraF(x, cluster.metka->profile->point_op + y));
        } else {
            qDebug() << "Пропущен " << item;
            continue;
        }
        x += clusterSpacing_;
    }
}

void ReportObjectProfile::name_lable_report()
{
    QPointer<QCPItemText> label = new QCPItemText(customplot_);
    label->setText(dataprofile_->name_label());
    label->setPositionAlignment(Qt::AlignHCenter | Qt::AlignTop);
    label->setSelectable(false);
    label->position->setCoords((customplot_->xAxis->range().lower + customplot_->xAxis->range().upper) / 2, customplot_->yAxis->range().upper);
    connect(customplot_->xAxis,
            static_cast<void (QCPAxis::*)(const QCPRange &, const QCPRange &)>(&QCPAxis::rangeChanged),
            this, [label, this](const QCPRange &, const QCPRange &) {
        label->position->setCoords((customplot_->xAxis->range().lower + customplot_->xAxis->range().upper) / 2, customplot_->yAxis->range().upper);
    });
    connect(customplot_->yAxis,
            static_cast<void (QCPAxis::*)(const QCPRange &, const QCPRange &)>(&QCPAxis::rangeChanged),
            this, [label, this](const QCPRange &, const QCPRange &) {
        label->position->setCoords((customplot_->xAxis->range().lower + customplot_->xAxis->range().upper) / 2, customplot_->yAxis->range().upper);
    });
}
