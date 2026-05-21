#include "object_processing.h"

template<typename T>
void ObjectProcessing::clearprimitive(T *&pixmapItem)
{
    if (pixmapItem) {
        customplot_->removeItem(pixmapItem);
        pixmapItem = nullptr;
    }
};

ObjectProcessing::PicsObjectWay::PicsObjectWay(QCustomPlot* customplot, uint32_t key, const SPR_Object *spr_obj) : spr_obj(spr_obj)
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

ObjectProcessing::PicsObjectWay::~PicsObjectWay()
{
    Clear();
}

void ObjectProcessing::PicsObjectWay::Clear()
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

void ObjectProcessing::PicsObjectWay::SetPic(bool sel) {
    pic->setPixmap(Instrument::setSVGRender( !sel ? spr_obj->Razm : spr_obj->Razm_select));
}

void ObjectProcessing::PicsObjectWay::SetSelect(bool sel)
{
    line->setSelected(sel);
    label->setSelected(sel);
    waycoord->setSelected(sel);
    if (dob_pic)
        dob_pic->setPixmap(Instrument::setSVGRender( !sel ? spr_obj->dop_Razm : spr_obj->dop_Razm_select));
    SetPic(sel);
}

bool ObjectProcessing::showConfirmationDialog(const ReferencePoint* referencepoint, QWidget* parent)
{
    QMessageBox msgBox(parent);
    msgBox.setWindowTitle("Подтверждение");
    msgBox.setText(QString("Уже имеется опорная отметка, привязанная к объекту с id = %1 и значением %2, она будет удалена, продолжить?").arg(referencepoint->objectway->id).arg(referencepoint->point_op));
    msgBox.setIcon(QMessageBox::Question);

    // Добавляем кнопки
    QPushButton* yesButton = msgBox.addButton("Да", QMessageBox::YesRole);
    msgBox.addButton("Нет", QMessageBox::NoRole);

    // Показываем окно
    msgBox.exec();

    // Проверяем, какая кнопка была нажата
    return msgBox.clickedButton() == yesButton;
}

ObjectProcessing::ObjectProcessing(DataProfile *dataprofile, QCustomPlot* customplot, KeyMoveScaled* scaled, WayCoord* x_axis, QObject* parent) :
    QObject(parent),
    customplot_(customplot),
    dataprofile_(dataprofile),
    scaled_(scaled),
    x_axis_(x_axis)
{
    qDebug() << "Стартуем ObjectProcessing";
    setup_customplot();
    setup_axiswaycoord();
    load_signal_movrment();

    LoadDataProfilGraf();
    AllOperatorPoints();
    AllOPProfPoints();
    AllObjectWay();
    AllCompCluster();

    AllLineBorder();

    setup_tracer();

    customplot_->replot();
}

ObjectProcessing::~ObjectProcessing()
{
    qDebug() << "Закрытие ObjectProcessing";
    dataprofile_->SaveExitData();
}

void ObjectProcessing::cleanup()
{
    if (tracer_operatorpoint_) {
        tracer_operatorpoint_->setGraph(nullptr);
    }
    if (tracer_profile_) {
        tracer_profile_->setGraph(nullptr);
    }

    pic_objectway_.clear();

    customplot_->clearPlottables();
    customplot_->replot();
}

void ObjectProcessing::setup_customplot()
{
    customplot_->setFocusPolicy(Qt::StrongFocus); // разрешить фокус
    customplot_->setFocus(); // установить фокус
    customplot_->setInteractions(QCP::iSelectItems);//добавляем интерактив к объектам
    //Профиль
    Gr_profil_ = customplot_->addGraph();//Создаем новый график 0
    Gr_profil_->setPen(QPen(Qt::blue));
    Gr_profil_->setName("Разметка объектов на пути");
    customplot_->legend->setVisible(true);
    //отметки оператора
    Gr_metoper_ = customplot_->addGraph();
    Gr_metoper_->setLineStyle(QCPGraph::lsNone);
    Gr_metoper_->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle, 5));
    Gr_metoper_->setPen(QPen(Qt::black));
    Gr_metoper_->removeFromLegend();
    //опорные точки профиля график 1
    Gr_opprofil_ = customplot_->addGraph();
    Gr_opprofil_->setLineStyle(QCPGraph::lsNone);
    Gr_opprofil_->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssDisc, 10));
    Gr_opprofil_->setPen(QPen(QColor(200, 100, 200)));
    Gr_opprofil_->removeFromLegend();
}

void ObjectProcessing::setup_axiswaycoord()
{
    customplot_->xAxis->setTicker(x_axis_->GetpAxis());
    customplot_->xAxis->grid()->setPen(QPen (Qt::black, 2, Qt::DotLine));
    customplot_->xAxis->setSubTicks(true);
    customplot_->xAxis->grid()->setSubGridVisible(true);// отображение линий подсетки
    const QPen t1(Qt::black, 2, Qt::DotLine);//километры
    const QPen t2(Qt::black, 1, Qt::DotLine);//пикеты
    customplot_->xAxis->grid()->setPen(t1); // Перо км
    customplot_->xAxis->grid()->setSubGridPen(t2);//Перо м
}

void ObjectProcessing::load_signal_movrment()
{
    connect(customplot_, &QCustomPlot::mousePress, this, &ObjectProcessing::mousePress);//
    connect(customplot_, &QCustomPlot::mouseMove, this, &ObjectProcessing::MoveMetk);//  Движение мыши
    connect(customplot_, &QCustomPlot::mouseRelease, this, &ObjectProcessing::ReleseMetk);//  Отпускание кнопки мыши
}

void ObjectProcessing::setup_tracer()
{
    if (tracer_operatorpoint_)
        delete tracer_operatorpoint_;
    tracer_operatorpoint_ = new QCPItemTracer(customplot_);
    tracer_operatorpoint_->setGraph(Gr_metoper_);
    //test
//    tracer_operatorpoint_->setStyle(QCPItemTracer::tsCircle);
//    tracer_operatorpoint_->setPen(QPen(Qt::red, 2));
    tracer_operatorpoint_->setStyle(QCPItemTracer::tsNone);
    tracer_operatorpoint_->setPen(QPen(Qt::NoPen));
    tracer_operatorpoint_->setSelectable(false);

    if (tracer_profile_)
        delete tracer_profile_;
    tracer_profile_ = new QCPItemTracer(customplot_);
    tracer_profile_->setGraph(Gr_profil_);
    //test
//    tracer_profile_->setStyle(QCPItemTracer::tsCircle);
//    tracer_profile_->setPen(QPen(Qt::green, 2));
    //real
    tracer_profile_->setStyle(QCPItemTracer::tsNone);
    tracer_profile_->setPen(QPen(Qt::NoPen));
    tracer_profile_->setSelectable(false);
}

void ObjectProcessing::LoadDataProfilGraf()
{
    QSharedPointer<QCPGraphDataContainer> pData = QSharedPointer<QCPGraphDataContainer>(new QCPGraphDataContainer);
    Gr_profil_->setData(pData);
    QPointF pos;
    for (auto &item_graf : dataprofile_->Getprof())
    {
        pos = Instrument::setPointGraF(item_graf.syscoor, item_graf.point_op);
        QCPGraphData iter(pos.x(), pos.y());
        pData->add(std::move(iter));
        indexer_profile_[item_graf.syscoor] = item_graf.id - 1;
    }
    dataprofile_->input_prof(*pData);
    StartWindow();
}

void ObjectProcessing::StartWindow()
{
    if (scaled_) {
        if (Gr_profil_) {
            QCPGraphDataContainer* container = Gr_profil_->data().get();
            if (container && !container->isEmpty()) {
                auto firstPoint = container->begin();
                if (firstPoint) {
                    scaled_->setRangetGraf_X(firstPoint->key - 10000, firstPoint->key + 1000000);
                    scaled_->setRangetGraf_Y(firstPoint->value - 50, firstPoint->value + 50);
                }
            }
        }
    }
}

QCPItemText* ObjectProcessing::SetOperatorPointItem(const OperatorPoint& item)
{
    Gr_metoper_->data()->add(*item.profile->plotIterator);
    QCPItemText *oppt = new QCPItemText(customplot_);
    oppt->setSelectable(true);
    oppt->setPositionAlignment(Qt::AlignRight | Qt::AlignHCenter);
    oppt->setText(item.type->NAME_SOK);
    oppt->position->setType(QCPItemPosition::ptPlotCoords);
    oppt->position->setCoords(item.profile->plotIterator->key, item.profile->plotIterator->value);
    if (item.type->id == 0) {
        oppt->setProperty("type", type_apply_metka);
    } else {
        oppt->setProperty("type", type_operator_metka);
    }
    oppt->setProperty("id", item.id);
    return oppt;
}

void ObjectProcessing::AllOperatorPoints()
{
    LoadDataoperattorPoint(dataprofile_->Getoperatorpoint(), lable_operatorpoint_);
    LoadDataoperattorPoint(dataprofile_->GetApplyoperatorpoint(), lable_apply_operatorpoint_);
}


void ObjectProcessing::LoadDataoperattorPoint(const std::map<uint64_t, OperatorPoint>& operator_points, std::unordered_map<uint64_t, QCPItemText*>& lables)
{
    for (const auto& item_graf : operator_points)
    {
       lables [item_graf.first] = SetOperatorPointItem(item_graf.second);
    }
}

void ObjectProcessing::AllOPProfPoints()
{
    Gr_opprofil_->data().clear();
    for (const auto& item_graf : dataprofile_->GetReferencePoint())
    {
        lable_referencepoint_[item_graf.first] = SetReferencePoint(&item_graf.second);
    }
}

void ObjectProcessing::AllLineBorder()
{
    for (const auto& item : dataprofile_->getBorderWay())
    {
        SetBorder(&item.second);
    }
    connect(dataprofile_, &DataProfile::Del_Border, this, &ObjectProcessing::DeletterBorder);//Сигнал на удаление границы ,при удалении объекта к которому произошла привязка
}

void ObjectProcessing::SetBorder(const BorderWay* item)
{
    if (item) {
        auto& border = line_border_[item->id] = std::make_unique<PicBorderWay>(item, customplot_);
        PicBorderWay* rawBorder = border.get();
        connect(customplot_->yAxis,
                static_cast<void (QCPAxis::*)(const QCPRange &, const QCPRange &)>(&QCPAxis::rangeChanged),
                this,
                [rawBorder, this, id = item->id](const QCPRange &, const QCPRange &) {
                    auto it = line_border_.find(id);
                    if (it != line_border_.end() && it->second.get() == rawBorder) {
                        rawBorder->SetCoords();
                    }
                });
    }
}

QCPItemText* ObjectProcessing::SetReferencePoint(const ReferencePoint* point)
{
    if (!point || !point->objectway || !point->objectway->operatorpoint || !point->objectway->operatorpoint->profile) {
        qWarning() << __func__ << "Нет отметки оператора или она не валидна";
        return nullptr;
    }
    QPointF pos = Instrument::setPointGraF(point->objectway->operatorpoint->profile->syscoor, point->point_op);
    Gr_opprofil_->addData(pos.x(), pos.y());
    QCPItemText *oppt = new QCPItemText(customplot_);
    oppt->setProperty("type", type_referencepoint);
    oppt->setProperty("id", point->id);
    oppt->setRotation(angle);
    oppt->setPositionAlignment(Qt::AlignRight | Qt::AlignVCenter);
    oppt->setText(QString::number(point->point_op / 10) + " см  ");
    oppt->position->setType(QCPItemPosition::ptPlotCoords);
    oppt->position->setCoords(pos);
    return oppt;
}

void ObjectProcessing::AllObjectWay()
{
    for (const auto& item_graf : dataprofile_->GetObjectWay())
    {
        SetObjectWay(item_graf.first, item_graf.second);
    }
}

void  ObjectProcessing::SetObjectWay(uint32_t key, const ObjectWay& item)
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

void ObjectProcessing::SetupBaseElement(uint32_t key, const SPR_Object* type)
{
    pic_objectway_.emplace(
        std::piecewise_construct,
        std::forward_as_tuple(key),
        std::forward_as_tuple(customplot_, key, type)
    );
}

void ObjectProcessing::SetupAboveProfileElements(uint32_t key, const SPR_Object* type)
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

void ObjectProcessing::SetupBelowProfileElements(uint32_t key)
{
    PicsObjectWay& item = pic_objectway_[key];
    item.pic->setPolojOtnProfil(-1);

    item.label->position->setParentAnchor(item.pic->bottom);
    item.waycoord->position->setParentAnchor(item.pic->bottom);
}

void ObjectProcessing::CreateAdditionalPixmap(uint32_t key, const SPR_Object* type)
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

void ObjectProcessing::SetupDataPixLoad(uint32_t key, const ObjectWay& item)
{
    PicsObjectWay& item_pic = pic_objectway_[key];
    item_pic.label->setText(item.label);
    item_pic.waycoord->setText(x_axis_->GetLabelWayPoint(item.operatorpoint->km, item.operatorpoint->m));
}

void ObjectProcessing::SetupPixCoord(uint32_t key, const ObjectWay& item)
{
    PicsObjectWay& item_pic = pic_objectway_[key];
    const QCPItemText* priv = item.operatorpoint->type->id == 0 ? lable_apply_operatorpoint_[item.operatorpoint->id] : lable_operatorpoint_[item.operatorpoint->id];
    item_pic.line->start->setParentAnchor(priv->top);
}

void ObjectProcessing::SetCluster(const ObjectWay& item, const SPR_Object* type)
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

void ObjectProcessing::AllCompCluster()
{
    SetCompClusterS(above_clusters_, ySpacing_);
    SetCompClusterS(below_clusters_, - ySpacing_);
}

void ObjectProcessing::SetCompClusterS(QMap<double, ObjectCluster>& clusters, double y)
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

void ObjectProcessing::CalculateBorderCluster(ObjectCluster& cluster)
{
    double syscoor = cluster.metka->profile->syscoor;
    double delta = clusterSpacing_ * cluster.object.size() / 2;
    cluster.startX = syscoor - delta ;
    cluster.endX = syscoor + delta;
}

double ObjectProcessing::CompbaseShift(ObjectCluster& prev, ObjectCluster& next)
{
    double syscoor_prevend = prev.endX + prev.baseShift;
    return syscoor_prevend > next.startX ? syscoor_prevend - next.startX : 0;
}

void ObjectProcessing::setPosObjecWayCluster(ObjectCluster& cluster, double y)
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

void ObjectProcessing::SetupKeyTracer(QMouseEvent *event)
{
    QPoint pixelPos = event->pos();
    double x = customplot_->xAxis->pixelToCoord(pixelPos.x());
    tracer_operatorpoint_->setGraphKey(x);
    tracer_operatorpoint_->setVisible(true);
    tracer_profile_->setGraphKey(x);
}

QCPAbstractItem *ObjectProcessing::SearchCurrentSelect(const QPoint& checkPoint)
{
    if (auto temp = customplot_->itemAt(checkPoint)) {
        if (temp->property("type").isValid()) {
            return temp;
        }
    }
    return nullptr;
}

void ObjectProcessing::mousePress(QMouseEvent *event)
{
    qDebug() << event;
    SetupKeyTracer(event);
    currentmovepoint_ = nullptr;
    clearCurrentSelected();

    QCPAbstractItem* item = SearchCurrentSelect(event->pos());

    if (item) {
//        qDebug() << 4545 << item;
        if (item->property("type").isValid()) {
            colorSelected(item);
            customplot_->replot();
            if (event->button() == Qt::RightButton) {
                LoadContexMenu(item,  event);
            } else if (event->button() == Qt::LeftButton) {
                StartTrackingMovement(item);
            }
        }
    } else if (event->button() == Qt::LeftButton) {
        LeftPress(event);
    }
}

void ObjectProcessing::LoadContexMenu(QCPAbstractItem* item, QMouseEvent *event)
{
    Object_contextmenu* contmenu = new Object_contextmenu(item, x_axis_->isValid(), dataprofile_, customplot_);
    //удаление пикетажа
    connect(contmenu, &Object_contextmenu::Del_piketaje, this, [&] () {
        dataprofile_->DeletePiketaje();
        customplot_->replot();
    });
    connect(contmenu, &Object_contextmenu::Del_object, this, &ObjectProcessing::delete_object);//Удаление объекта
    connect(contmenu, &Object_contextmenu::Created_referencepoint, this, &ObjectProcessing::updating_referencepoint);//ВВод опорной отметки профиля
    connect(contmenu, &Object_contextmenu::Created_piketaje, this, &ObjectProcessing::updating_piketaje);//Обновление точки привязки пикетажа
    connect(contmenu, &Object_contextmenu::Del_apply_point, this, &ObjectProcessing::delete_apply_point);//Удаление произвольной отметки оператора
    connect(contmenu, &Object_contextmenu::Create_objectway, this, &ObjectProcessing::create_objectway);//Создание объекта на пути
    connect(contmenu, &Object_contextmenu::Del_reference_point, this, &ObjectProcessing::delete_reference_point);//Удаление опорной отметки профиля
    connect(contmenu, &Object_contextmenu::Upd_reference_point, this, &ObjectProcessing::updating_reference);//Обновление опорной отметки профиля
    connect(contmenu, &Object_contextmenu::Del_border_point, this, &ObjectProcessing::delete_border);//Удаление границы
    connect(contmenu, &Object_contextmenu::Created_border_point, this, &ObjectProcessing::created_border);//создание границы

    contmenu->setAttribute(Qt::WA_DeleteOnClose);
    contmenu->showAtPos(event->globalPos());
}

void ObjectProcessing::LeftPress(QMouseEvent* event)
{
    Q_UNUSED(event);
     customplot_->replot();
//     qDebug() << 89568 <<tracer_operatorpoint_->position->key()<<tracer_profile_->position->key();
     double delta = std::abs(tracer_operatorpoint_->position->key() - tracer_profile_->position->key());
     if (delta > delta_x_operpoint_) {
         created_apply_operpoint(tracer_profile_);
     }
     customplot_->replot();
}

void ObjectProcessing::ObjectSelected(uint64_t key, bool sel)
{
    auto it = pic_objectway_.find(key);
    if (it == pic_objectway_.end()) {
        return;
    }
    it->second.SetSelect(sel);
}

void ObjectProcessing::ObjectSearch(uint64_t key, bool sel)
{
    auto& obj_way = dataprofile_->getUploadObjectWay();
    auto it = obj_way.find(key);
    if (it != obj_way.end()) {
        if (it->second.parent) {
            ObjectSelected(it->second.parent->begin->id, sel);
            ObjectSelected(it->second.parent->end->id, sel);
        } else {
            ObjectSelected(key, sel);
        }
    }
}

void ObjectProcessing::clearCurrentSelected()
{
    if (selectedwayobj_ != INT_MAX) {
        ObjectSearch(selectedwayobj_);
    }
    selectedwayobj_ = INT_MAX;
}

void ObjectProcessing::colorSelected(QCPAbstractItem* item)
{
    TypeItem current = item->property("type").value<TypeItem>();
    uint64_t id = item->property("id").value<uint64_t>();    
    switch (current) {
    case type_object:
    {
        ObjectSearch(id, true);
        selectedwayobj_ = id;
        break;
    }
    case type_apply_metka:
    {
        lable_apply_operatorpoint_[id]->setSelected(true);
        break;
    }
    case type_operator_metka:
    {
        lable_operatorpoint_[id]->setSelected(true);
        break;
    }
    case type_referencepoint:
    {
        lable_referencepoint_[id]->setSelected(true);
        break;
    }
    case type_line:
    {
        qDebug() << 444 ;
        line_border_[id]->SetSelect(true);
        break;
    }
    default:
        break;
    }
}

void ObjectProcessing::created_apply_operpoint(QCPItemTracer* tracer_profile)
{
    const OperatorPoint* item = dataprofile_->setApplyOperatorPoint(indexer_profile_.at(tracer_profile->position->key()));
    if (item) {
        lable_apply_operatorpoint_[item->id] = SetOperatorPointItem(*item);
    }
}

void ObjectProcessing::delete_object_of_id(int64_t id)
{
    const ObjectWay* obj_way = dataprofile_->GetObgectWay(id);
    QSet<uint64_t> obj;
    if (obj_way) {
        if (obj_way->parent) {
            delete_piketag(obj_way->parent->begin->id);
            delete_reference_point_of_obj(obj_way->parent->begin->id);
            delete_piketag(obj_way->parent->end->id);
            delete_reference_point_of_obj(obj_way->parent->end->id);
            //удаляем из кластера
            cluster_delete_object(obj_way->parent->begin->operatorpoint->profile->syscoor, obj_way->parent->begin->id, obj_way->parent->begin->spr_object);
            cluster_delete_object(obj_way->parent->end->operatorpoint->profile->syscoor, obj_way->parent->end->id, obj_way->parent->end->spr_object);
            //удаляем сами объекты
            pic_objectway_[obj_way->parent->begin->id].Clear();
            pic_objectway_[obj_way->parent->end->id].Clear();
            pic_objectway_.erase(obj_way->parent->end->id);
            pic_objectway_.erase(obj_way->parent->begin->id);
            obj.insert(obj_way->parent->id);
            //удаляем в данных
            dataprofile_->DelObject(obj_way->parent->id);
        } else {
            delete_piketag(id);
            delete_reference_point_of_obj(id);
            cluster_delete_object(obj_way->operatorpoint->profile->syscoor, obj_way->id, obj_way->spr_object);
            pic_objectway_[obj_way->id].Clear();
            pic_objectway_.erase(obj_way->id);
            obj.insert(obj_way->id);
            dataprofile_->DelObject(id);
        }
    }
    emit Deleted_objectway(obj);
    customplot_->replot();
}

void ObjectProcessing::delete_object(QCPAbstractItem* item)
{
   uint64_t id = item->property("id").value<uint64_t>();
   delete_object_of_id(id);
}

void ObjectProcessing::delete_object_isempyty_claster(QMap<double, ObjectCluster>& clusters, double syscoor, uint64_t key, double y)
{
    auto it = clusters.find(syscoor);
    if (it != clusters.end()) {
        it.value().object.remove(key);
        if (it.value().isEmpty()) {
            clusters.erase(it);
            qInfo() << "Удаление пустого кластера" << syscoor;
        } else {
            qInfo() << "Кластер не пуст перерасчет" << it.value().object.size() <<  syscoor;
            CalculateBorderCluster(*it);
            setPosObjecWayCluster(*it, y);
        }
    } else {
        qDebug() << __func__ << "Cluster не найден";
    }
}

void ObjectProcessing::cluster_delete_object(double syscoor, uint64_t key, const SPR_Object* type)
{
    if (!type->Razm_pol) {
        delete_object_isempyty_claster(above_clusters_, syscoor, key, ySpacing_);
    } else {
        delete_object_isempyty_claster(below_clusters_, syscoor, key, -ySpacing_);
    }
}

void ObjectProcessing::delete_piketag(uint64_t id)
{
    const auto piketaje = dataprofile_->GetCurrentAnchorPoint();
    if (piketaje && piketaje->objectway && id ==piketaje->objectway->id) {
        dataprofile_->DeletePiketaje();
    }
}

void ObjectProcessing::delete_lablereference_point(uint64_t id)
{
    auto op_point_lable = lable_referencepoint_.find(id);
    if (op_point_lable != lable_referencepoint_.end()) {
        Gr_opprofil_->data()->remove(op_point_lable->second->position->key());//на графике
        customplot_->removeItem(op_point_lable->second);//лейбл и из мапы
        lable_referencepoint_.erase(op_point_lable);
        dataprofile_->DeleteReferencePoint(id);
        all_update();
    }
}

void ObjectProcessing::delete_reference_point_of_obj(uint64_t id)
{
    const ReferencePoint* it = dataprofile_->GetObgectReferencePoint(id);
    if (it) {
        delete_lablereference_point(it->id);
    }
}

void ObjectProcessing::delete_reference_point(uint64_t id)
{
    delete_lablereference_point(id);
    customplot_->replot();
}

void ObjectProcessing::delete_cluster(QMap<double, ObjectCluster>& clusters, double syscoor)
{
    auto it = clusters.find(syscoor);
    QSet<uint64_t> obj;
    if (it != clusters.end()) {
        for (uint64_t id : it.value().object) {
            delete_piketag(id);
            delete_reference_point(id);
            const ObjectWay* obj_way = dataprofile_->GetObgectWay(id);
            if (obj_way->parent) {
                //удаляем сами объекты
                pic_objectway_[obj_way->parent->begin->id].Clear();
                pic_objectway_[obj_way->parent->end->id].Clear();
                pic_objectway_.erase(obj_way->parent->end->id);
                pic_objectway_.erase(obj_way->parent->begin->id);
                //удаляем в данных
                obj.insert(obj_way->parent->id);
                dataprofile_->DelObject(obj_way->parent->id);                
            } else {
                pic_objectway_[obj_way->id].Clear();
                pic_objectway_.erase(obj_way->id);
                obj.insert(obj_way->id);
                dataprofile_->DelObject(id);                
            }
        }
        clusters.erase(it);
        emit Deleted_objectway(obj);
    }
}

void ObjectProcessing::delete_apply_point(QCPAbstractItem* item)
{
    uint64_t id = item->property("id").value<uint64_t>();
    const OperatorPoint* apply_point = dataprofile_->GetApplyePoint(id);
    if (apply_point) {
        delete_cluster(above_clusters_, apply_point->profile->syscoor);
        delete_cluster(below_clusters_, apply_point->profile->syscoor);
        const QCPGraphData& point = *apply_point->profile->plotIterator;
        Gr_metoper_->data()->remove(point.key);
        customplot_->removeItem(item);//лейбл и из мапы
        lable_apply_operatorpoint_.erase(id);
        dataprofile_->DeleteApplyePoint(id);
        customplot_->replot();
    }
}

void ObjectProcessing::updating_piketaje(uint64_t id, int km, int m)
{
    emit Created_piketaje(id, km, m);
    customplot_->replot();
}

void ObjectProcessing::upd_referencepoint(const ReferencePoint* referencepoint, const ObjectWay* obj_way, double reference)
{
    if (showConfirmationDialog(referencepoint, customplot_)) {
        referencepoint = dataprofile_->SetUpdateReferencePoint(referencepoint->id, obj_way, reference);
        delete_lablereference_point(referencepoint->id);
        lable_referencepoint_[referencepoint->id] = SetReferencePoint(referencepoint);
        all_update();
        customplot_->replot();
    } else
        return;
}

void ObjectProcessing::updating_referencepoint(QCPAbstractItem* item, double reference)
{
    uint64_t id = item->property("id").value<uint64_t>();
    const ObjectWay* obj_way =  dataprofile_->GetObgectWay(id);
    if (obj_way) {
        const ReferencePoint* referencepoint = dataprofile_->GetClusterReferencePoint(obj_way);
        if (referencepoint) {
            upd_referencepoint(referencepoint, obj_way, reference);
        } else {
            referencepoint = dataprofile_->SetCreatedReferencePoint(obj_way, reference);
            lable_referencepoint_[referencepoint->id] = SetReferencePoint(referencepoint);
            all_update();
            customplot_->replot();
        }
    }
}

void ObjectProcessing::updating_reference(QCPAbstractItem* item, double reference)
{
    uint64_t id = item->property("id").value<uint64_t>();
    const ReferencePoint* referencepoint = dataprofile_->GetReferencePoint(id);
    if (referencepoint) {
        referencepoint = dataprofile_->SetUpdateReferencePoint(referencepoint->id, referencepoint->objectway, reference);
        QPointF pos = Instrument::setPointGraF(referencepoint->objectway->operatorpoint->profile->syscoor, referencepoint->point_op);
        lable_referencepoint_[referencepoint->id]->position->setCoords(pos);
        lable_referencepoint_[referencepoint->id]->setText(QString::number(referencepoint->point_op / 10) + " см  ");
        Gr_opprofil_->data()->remove(referencepoint->objectway->operatorpoint->profile->syscoor);
        Gr_opprofil_->addData(pos.x(), pos.y());
        all_update();
        customplot_->replot();
    }
}

void ObjectProcessing::create_objectway(QCPAbstractItem* item, QString lable, uint8_t side_id, uint32_t spr_obj_way_id, uint64_t length, QString lable_begin, QString lable_end)
{
    TypeItem type = item->property("type").value<TypeItem>();
    uint64_t id = item->property("id").value<uint64_t>();

    uint64_t op_point = INT_MAX, pr_metka = INT_MAX;
    switch (type) {
    case type_apply_metka:
    {
        pr_metka = id;
        break;
    }
    case type_operator_metka:
    {
        op_point = id;
        break;
    }
    default:
        break;
    }

    const SPR_Object* spr_obj = dataprofile_->GetSPR_Object(spr_obj_way_id);
    if (spr_obj) {
        QSet<uint64_t> obj;
        //Формируем данные по объекту
        if (!spr_obj->lengt) {
           const ObjectWay* obg = dataprofile_->setObjectWay(spr_obj->id, side_id, lable, op_point, pr_metka);
           SetObjectWay(obg->id, *obg);
           obj.insert(obg->id);
        } else {
           const ObjectWay* obg = dataprofile_->setObjectWay(spr_obj->id, side_id, lable, INT_MAX, INT_MAX, length, true);
           obj.insert(obg->id);
           const ObjectWay* beg = dataprofile_->setObjectWay(spr_obj->id, side_id, lable_begin, op_point, pr_metka, 0, false, INT_MAX, obg->id - 2);
           const ObjectWay* end = dataprofile_->setObjectWay(spr_obj->id, side_id, lable_end, INT_MAX, INT_MAX, length, false, beg->operatorpoint->profile->id, obg->id - 1);
           if (end->operatorpoint) {
               lable_apply_operatorpoint_[end->operatorpoint->id] = SetOperatorPointItem(*end->operatorpoint);
           }
           const ObjectWay* pnt = dataprofile_->SetParent(obg->id, beg->id, end->id);
           SetObjectWay(pnt->begin->id, *pnt->begin);
           SetObjectWay(pnt->end->id, *pnt->end);
        }
        //Пересчет кластера
        if (!spr_obj->Razm_pol) {
            SetCompClusterS(above_clusters_, ySpacing_);
        } else {
            SetCompClusterS(below_clusters_, - ySpacing_);
        }

        customplot_->replot();
        emit Created_objectway(obj);
    } else {
        qWarning() << "Не коорректный тип объекта";
    }
}

void ObjectProcessing::update_objectway_lable(PicsObjectWay &obj, uint64_t key)
{
    const ObjectWay* obj_way = dataprofile_->GetObgectWay(key);
    if (obj_way)
        obj.waycoord->setText(x_axis_->GetLabelWayPoint(obj_way->operatorpoint->km, obj_way->operatorpoint->m));
}

void ObjectProcessing::update_all_objectway_lable()
{
    for (auto& item : pic_objectway_) {
        update_objectway_lable(item.second, item.first);
    }
}

void ObjectProcessing::update_operator_point_item(double old_key, const OperatorPoint& newpoint, QCPItemText* gr_point)
{
    gr_point->position->setCoords(newpoint.profile->plotIterator->key, newpoint.profile->plotIterator->value);
    Gr_metoper_->data()->remove(old_key);
    Gr_metoper_->data()->add(*newpoint.profile->plotIterator);
}

void ObjectProcessing::update_operator_point(const std::map<uint64_t, OperatorPoint> &op, std::unordered_map<uint64_t, QCPItemText*>& operatorpoint)
{
    for (auto item : operatorpoint) {
        const OperatorPoint& cur = op.at(item.first);
        update_operator_point_item(cur.profile->plotIterator->key, cur, item.second);
    }
}

void ObjectProcessing::all_update()
{
    update_operator_point(dataprofile_->GetApplyoperatorpoint(), lable_apply_operatorpoint_);
    update_operator_point(dataprofile_->Getoperatorpoint(), lable_operatorpoint_);
    AllCompCluster();
}

void ObjectProcessing::StartTrackingMovement(QCPAbstractItem* pixmapItem)
{
    if (pixmapItem) {
        uint64_t id = pixmapItem->property("id").value<uint64_t>();
        switch (pixmapItem->property("type").value<TypeItem>()) {
        case type_object: {
            const ObjectWay* objct = dataprofile_->GetObgectWay(id);
            if (objct) {
                const OperatorPoint* opt = objct->operatorpoint;
                if (opt && opt->type && opt->type->id == 0) {
                    currentmovepoint_ = opt;
                }
            }
            break;
        }
        case type_apply_metka: {
            currentmovepoint_ = dataprofile_->GetApplyePoint(id);
            break;
        }
        case type_referencepoint:
        {
            const ReferencePoint* rp = dataprofile_->GetReferencePoint(id);
            if (rp) {
                const ObjectWay* objct = rp->objectway;
                if (objct) {
                    const OperatorPoint* opt = objct->operatorpoint;
                    if (opt && opt->type && opt->type->id == 0) {
                        currentmovepoint_ = opt;
                    }
                }
            }
            break;
        }
        case type_line:
        {
            const BorderWay* bw = dataprofile_->Get_BorderWay(id);
            if (bw) {
                const ObjectWay* objct = bw->parent;
                if (objct) {
                    const OperatorPoint* opt = objct->operatorpoint;
                    if (opt && opt->type && opt->type->id == 0) {
                        currentmovepoint_ = opt;
                    }
                }
            }
            break;
        }
        default:
            break;
        }
    }
}

void ObjectProcessing::MoveMetk(QMouseEvent *event)
{
    if ((event->buttons() & Qt::LeftButton) && currentmovepoint_) {
        updateDistance(event);
        customplot_->replot();
    }
}

const QSet<uint64_t> ObjectProcessing::Claster_mover(double old, double newkey, QMap<double, ObjectCluster>& clusters)
{
//    qDebug() <<1111 << clusters.size();
    if (!clusters.contains(old)) {
        qInfo() << __FUNCTION__ << "Кластер с ключом" << old << "не найден";//возможно
        return QSet<uint64_t>();
    }
    clusters.insert(newkey, clusters.take(old));
    for (auto& item : clusters[newkey].object) {
        pic_objectway_[item].waycoord->setText(x_axis_->GetLabelWayPoint(clusters[newkey].metka->km, clusters[newkey].metka->m));
    }
//    qDebug() <<2222 << clusters.size();
    return clusters[newkey].object;
}

void ObjectProcessing::Compute_point_mov(const OperatorPoint* newpoint, double syscoor)
{
    //если пикетаж привязан к опорной точке нашей
    const CurrentAnchorPoint* anchor = dataprofile_->GetCurrentAnchorPoint();
    if (anchor && anchor->objectway->operatorpoint->id == newpoint->id) {
        emit Created_mover_piketaje();
        update_all_objectway_lable();
    }
    // Опорная точка
    const ReferencePoint* refe = dataprofile_->GetOperatorpointrReferencePoint(newpoint);
    if (refe) {
        dataprofile_->Compute_Profile();
        lable_referencepoint_[refe->id]->position->setCoords(refe->objectway->operatorpoint->profile->plotIterator->key, refe->objectway->operatorpoint->profile->plotIterator->value);
        Gr_opprofil_->data()->remove(syscoor);
        Gr_opprofil_->addData(refe->objectway->operatorpoint->profile->plotIterator->key, refe->objectway->operatorpoint->profile->plotIterator->value);
        update_operator_point(dataprofile_->GetApplyoperatorpoint(), lable_apply_operatorpoint_);
        update_operator_point(dataprofile_->Getoperatorpoint(), lable_operatorpoint_);
    }
}

void ObjectProcessing::Compute_point_mov_of_objway(uint64_t newpoint, double syscoor)
{
    //если пикетаж привязан к опорной точке нашей
    const CurrentAnchorPoint* anchor = dataprofile_->GetCurrentAnchorPoint();
    if (anchor && anchor->objectway->id == newpoint) {
        emit Created_mover_piketaje();
        update_all_objectway_lable();
    }
    // Опорная точка
    const ReferencePoint* refe = dataprofile_->GetIdObjectWay(newpoint);
    if (refe) {
        dataprofile_->Compute_Profile();
        lable_referencepoint_[refe->id]->position->setCoords(refe->objectway->operatorpoint->profile->plotIterator->key, refe->objectway->operatorpoint->profile->plotIterator->value);
        Gr_opprofil_->data()->remove(syscoor);
        Gr_opprofil_->addData(refe->objectway->operatorpoint->profile->plotIterator->key, refe->objectway->operatorpoint->profile->plotIterator->value);
        update_operator_point(dataprofile_->GetApplyoperatorpoint(), lable_apply_operatorpoint_);
        update_operator_point(dataprofile_->Getoperatorpoint(), lable_operatorpoint_);
    }
}

void ObjectProcessing::Compute_childpoint(QSet<uint64_t>& objs, int64_t delta, QMap<double, ObjectCluster>& clusters, double y)
{
//    qDebug() <<1111 << clusters.size();
    const ObjectWay* obj_new = nullptr;
    double way_syscoor = 0.0;
    for (uint64_t item : objs) {

        obj_new = dataprofile_->GetObgectWay(item);
        way_syscoor = obj_new->operatorpoint->profile->syscoor;

        Compute_point_mov_of_objway(item,  way_syscoor);

        delete_object_isempyty_claster(clusters,  way_syscoor, item, y);

        obj_new = dataprofile_->GetObgectWayMover(item, delta);
        if (obj_new->operatorpoint) {
            if (obj_new->operatorpoint->type->id == 0 ) {
                auto it = lable_apply_operatorpoint_.find(obj_new->operatorpoint->id);
                if (it == lable_apply_operatorpoint_.end())
                    lable_apply_operatorpoint_[obj_new->operatorpoint->id] = SetOperatorPointItem(*obj_new->operatorpoint);
            } else {
                auto it = lable_operatorpoint_.find(obj_new->operatorpoint->id);
                if (it == lable_operatorpoint_.end()) {
                    qDebug() << __func__<< "Не создана или нет точки оператора нужной" ;
                    return;
                }
            }
            SetupPixCoord(item, *obj_new);
            clusters[obj_new->operatorpoint->profile->syscoor].object.insert(item);
            clusters[obj_new->operatorpoint->profile->syscoor].metka = obj_new->operatorpoint;
            pic_objectway_[item].waycoord->setText(x_axis_->GetLabelWayPoint(obj_new->operatorpoint->km, obj_new->operatorpoint->m));
        }
    }
//        qDebug() <<2222<< clusters.size();
}

QSet<uint64_t> ObjectProcessing::Updater_situation(const QSet<uint64_t>& gener, QSet<uint64_t> &child)
{
    QSet<uint64_t> temp = gener;
    const ObjectWay* obj_new = nullptr;
    for (auto item : child) {
       obj_new = dataprofile_->GetObgectWay(item);
       if (obj_new->parent) {
           if (obj_new->parent->begin->id != item) {
               temp.remove(obj_new->parent->begin->id);
           } else {
               temp.remove(obj_new->parent->end->id);
           }
           temp.insert(obj_new->parent->id);
       }
    }
    return temp;
}


void ObjectProcessing::ReleseMetk(QMouseEvent *event)
{
//    qDebug() << 5555 << event;
    if (currentmovepoint_ && cornerText_ && begin_ && end_)
    {
        clearprimitive<QCPItemText>(cornerText_);
        clearprimitive<QCPItemLine>(begin_);
        clearprimitive<QCPItemLine>(end_);

        double x = customplot_->xAxis->pixelToCoord(event->pos().x());//Положение мыши по x на нашем кастомплоте
        tracer_profile_->setGraphKey(x);
        size_t x_id = indexer_profile_.at(tracer_profile_->position->key());
        int64_t delta = x_id - currentmovepoint_->profile->id;

        QMap<double, ObjectCluster>::Iterator above = above_clusters_.find(currentmovepoint_->profile->syscoor);
        QMap<double, ObjectCluster>::Iterator below = below_clusters_.find(currentmovepoint_->profile->syscoor);

        std::pair<QSet<uint64_t>, bool> above_p = dataprofile_->GetobjectUpdatedSit(above != above_clusters_.end() ? above->object : QSet<uint64_t>(), delta);
        std::pair<QSet<uint64_t>, bool> below_p = dataprofile_->GetobjectUpdatedSit(below != below_clusters_.end() ? below->object : QSet<uint64_t>(), delta);
        if (!above_p.second || !below_p.second) {
            qInfo() << __func__ << "Выход за пределы профиля";
            customplot_->replot();
            currentmovepoint_ = nullptr;
            return;
        }

        double syscoor = currentmovepoint_->profile->syscoor;
        Compute_childpoint(above_p.first, delta, above_clusters_, ySpacing_);
        Compute_childpoint(below_p.first, delta, below_clusters_, - ySpacing_);

        const OperatorPoint* newpoint = dataprofile_->updateApplyOperatorPoint(currentmovepoint_->id, x_id);
        Compute_point_mov(newpoint, syscoor);

        if (newpoint && abs(syscoor - newpoint->profile->syscoor) > 1e-9) {
            update_operator_point_item(syscoor, *newpoint, lable_apply_operatorpoint_[newpoint->id]);

            QSet<uint64_t> update_situation = Updater_situation(Claster_mover(syscoor, newpoint->profile->syscoor, above_clusters_) , above_p.first);
            update_situation.unite(Updater_situation(Claster_mover(syscoor, newpoint->profile->syscoor, below_clusters_) , below_p.first));
            emit Created_objectway(update_situation);

            AllCompCluster(); // не оптимально

            UpdaterAllBorder();//обновление всех границ
        }
        customplot_->replot();
        currentmovepoint_ = nullptr;
    }    
}

void ObjectProcessing::linemover(QCPItemLine *&line, QCPGraphData* plotIterator)
{
    if (!line) {
        line = new QCPItemLine(customplot_);
        line->start->setType(QCPItemPosition::ptPlotCoords);
        line->end->setType(QCPItemPosition::ptPlotCoords);
        line->setPen(QPen(Qt::darkBlue, 1));
    }
    double xPos = plotIterator->key;
    double yLower = customplot_->yAxis->range().lower;
    double yUpper = customplot_->yAxis->range().upper;

    line->start->setCoords(xPos, yLower);
    line->end->setCoords(xPos, yUpper);
}

void ObjectProcessing::updateDistance(QMouseEvent *event)
{
    if (currentmovepoint_) {
        double x = customplot_->xAxis->pixelToCoord(event->pos().x());//Положение мыши по x на нашем кастомплоте
        tracer_profile_->setGraphKey(x);
        size_t x_id = indexer_profile_.at(tracer_profile_->position->key());

//        qDebug() << 3333 << currentmovepoint_->id << indexer_profile_.at(tracer_profile_->position->key());
        const Profile* item = dataprofile_->GetItemProfile(x_id);
        if (item) {
            int dx = abs(currentmovepoint_->profile->syscoor - item->syscoor) / 1000;
            if (!cornerText_) {
                cornerText_ = new QCPItemText(customplot_);
                cornerText_->setPositionAlignment(Qt::AlignLeft | Qt::AlignTop);
                cornerText_->position->setType(QCPItemPosition::ptPlotCoords);
                cornerText_->setFont(QFont("Arial", 11, QFont::Bold));
                cornerText_->setColor(Qt::darkBlue);
            }
            cornerText_->setText(QString("Расстояние: %1").arg(QString::number(dx)));
            QCPRange yRange = customplot_->yAxis->range();
            double scl = currentmovepoint_->profile->syscoor - item->syscoor < 0 ? 10 :  - cornerText_->text().size() * 2 + 10;
            cornerText_->position->setCoords(item->plotIterator->key + scl, yRange.lower + 10.0);
            linemover(begin_, currentmovepoint_->profile->plotIterator);
            linemover(end_, item->plotIterator);
        }
    }
}

void ObjectProcessing::delete_border(uint8_t id)
{
   DeletterBorder(id);
   customplot_->replot();
}

void ObjectProcessing::created_border(uint8_t id_spr, uint64_t id_obj)
{
    if (dataprofile_) {
        SetBorder(dataprofile_->CreatedBorderWay(id_spr, id_obj));
        customplot_->replot();
    }
}

void ObjectProcessing::DeletterBorder(uint8_t id)
{
    auto it = line_border_.find(id);
    if (it != line_border_.end()) {
        if (dataprofile_) {
            dataprofile_->DeleteBorderWay(id);
            line_border_.erase(id);
        }
    }
}

void ObjectProcessing::UpdaterAllBorder()
{
    for (auto& f : line_border_) {
        f.second->SetCoords();
    }
}
