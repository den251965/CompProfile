#include "curves_processing.h"

CurvesProcessing::CurvesProcessing(Type type, DataProfile *dataprofile, QCustomPlot* customplot, KeyMoveScaled* scaled, WayCoord* x_axis, QObject* parent) :
    QObject(parent),
    type_(type),
    customplot_(customplot),
    dataprofile_(dataprofile),    
    x_axis_(x_axis),
    scaled_(scaled)
{
    qDebug() << "Стартуем CurvesProcessing";

    setup_customplot();
    if (type_ == CURVE)
        setup_pushbutton();
    setup_axiswaycoord();
    load_signal_movrment();

    LoadDataPlanGraf();
    AllCurvePoints();

//    setup_tracer();
    if (type_ == UROVEN) {
        connect(dataprofile_, &DataProfile::UrovenAll, this, [this] () {
            metks_.clear();
            AllCurvePoints();
            customplot_->replot();
        });
    }

    customplot_->replot();
}

CurvesProcessing::~CurvesProcessing()
{
    qDebug() << "Закрытие CurvesProcessing";
}

void CurvesProcessing::cleanup()
{
    if (tracer_profile_) {
        tracer_profile_->setGraph(nullptr);
    }    
    customplot_->clearPlottables();
    customplot_->replot();
}

void CurvesProcessing::setup_pushbutton()
{
    if (button_)
        delete button_;
    button_ = new QPushButton("Авторазметка", customplot_);
    button_->setGeometry(10, 10, 150, 30);
    button_->show();
    button_->raise();
    connect(button_, &QPushButton::clicked, this, &CurvesProcessing::automatic_markup);
}

void CurvesProcessing::automatic_markup()
{
    if (metks_.size() > 0) {
        QDialog* Form = new QDialog();
        Form->setWindowModality(Qt::ApplicationModal);
        QGridLayout* pbox = new QGridLayout(Form);
        Form->setWindowTitle("Разметка");
        QLabel* text = new QLabel(Form);
        text->setText("Заменить существующую разметку ?");
        pbox->addWidget(text);

        QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Form);
        buttonBox->button(QDialogButtonBox::Ok)->setText("Да");
        buttonBox->button(QDialogButtonBox::Cancel)->setText("Отмена");
        pbox->addWidget(buttonBox);

        connect(buttonBox, &QDialogButtonBox::accepted, Form, &QDialog::accept);
        connect(buttonBox, &QDialogButtonBox::rejected, Form, &QDialog::reject);
        Form->setLayout(pbox);

        // Запускаем диалог
        if (Form->exec() == QDialog::Accepted) {
            delete Form;
            all_delete_mark();

        } else {
            qDebug() << "Отменено";
            delete Form;
            return;
        }
    }
    dataprofile_->Compute_Curves_marks();
    AllCurvePoints();
    customplot_->replot();
}

void CurvesProcessing::setup_customplot()
{
    customplot_->setFocusPolicy(Qt::StrongFocus); // разрешить фокус
    customplot_->setFocus(); // установить фокус
    customplot_->setInteractions(QCP::iSelectItems);//добавляем интерактив к объектам
    //Кривизна
    Gr_plan_ = customplot_->addGraph();
    Gr_plan_->setPen(QPen(Qt::gray));    
    //Ср.кривизна
    Gr_plan_sr_ = customplot_->addGraph();
    Gr_plan_sr_->setPen(QPen(Qt::blue));    
    customplot_->legend->setVisible(true);
    if (type_ == CURVE) {
        Gr_plan_->setName("Кривизна");
        Gr_plan_sr_->setName("Cр.Кривизна");
    } else {
        Gr_plan_->setName("Уровень");
        Gr_plan_sr_->setName("Ср.Уровень");
    }
    //Разметка профиля
    Gr_curve_ = customplot_->addGraph();
    Gr_curve_->setPen(QPen(Qt::red));
    Gr_curve_->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle, 5));
    Gr_curve_->removeFromLegend();
}

void CurvesProcessing::delete_mark(QCPItemPixmap *item)
{
    if (item) {
//        uint64_t id = item->property("id").value<uint64_t>();
//        if (dataprofile_->GetDeleteSlopesPoint(id)) {
//            metks_.erase(id);
//            double key = item->topLeft->key();
//            Gr_curve_->data()->remove(key);
//            clearprimitive(item);
//            customplot_->replot();
//            curentselect_ = nullptr;
//        }
    }
}

void CurvesProcessing::all_delete_mark()
{
////     qDebug() << 8888 << Gr_curve_->data()->size();
//     dataprofile_->DeleteAllSlopesPoint();
//     for (auto& item : metks_) {
//         Gr_curve_->data()->remove(item.second->topLeft->key());
//         clearprimitive(item.second);
//     }
//     metks_.clear();
}

void CurvesProcessing::setup_axiswaycoord()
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

void CurvesProcessing::load_signal_movrment()
{
    connect(customplot_, &QCustomPlot::mousePress, this, &CurvesProcessing::mousePress);//
    connect(customplot_, &QCustomPlot::mouseMove, this, &CurvesProcessing::MoveMetk);//  Движение мыши
    connect(customplot_, &QCustomPlot::mouseRelease, this, &CurvesProcessing::ReleseMetk);//  Отпускание кнопки мыши
}

//void CurvesProcessing::setup_tracer()
//{
//    if (tracer_profile_)
//        delete tracer_profile_;
//    tracer_profile_ = new QCPItemTracer(customplot_);
//    tracer_profile_->setGraph(Gr_plan_);
//    //test
////    tracer_profile_->setStyle(QCPItemTracer::tsCircle);
////    tracer_profile_->setPen(QPen(Qt::green, 2));
//    //real
//    tracer_profile_->setStyle(QCPItemTracer::tsNone);
//    tracer_profile_->setPen(QPen(Qt::NoPen));
//    tracer_profile_->setSelectable(false);
//}

void CurvesProcessing::LoadDataPlanGraf()
{
    QSharedPointer<QCPGraphDataContainer> pData = QSharedPointer<QCPGraphDataContainer>(new QCPGraphDataContainer);
    Gr_plan_sr_->setData(pData);
    for (auto &item_graf : dataprofile_->Getprof())
    {
        if (type_ == CURVE) {
            QCPGraphData iter(item_graf.syscoor, item_graf.plan_sr);
            pData->add(std::move(iter));
            indexer_profile_[item_graf.syscoor] = item_graf.id - 1;
            Gr_plan_->addData(item_graf.syscoor, item_graf.plan);
        } else {
            QCPGraphData iter(item_graf.syscoor, item_graf.urov_sr);
            pData->add(std::move(iter));
            indexer_profile_[item_graf.syscoor] = item_graf.id - 1;
            Gr_plan_->addData(item_graf.syscoor, item_graf.urov);
        }
    }
    dataprofile_->input_prof(*pData);
    StartWindow();
}




void CurvesProcessing::StartWindow()
{
    if (scaled_) {
        if (Gr_plan_) {
            QCPGraphDataContainer* container = Gr_plan_->data().get();
            if (container && !container->isEmpty()) {
                auto firstPoint = container->begin();
                if (firstPoint) {
                    if (type_ == CURVE) {
                        scaled_->setRangetGraf_X(firstPoint->key - 1000000.0, firstPoint->key + 5000000.0);
                        scaled_->setRangetGraf_Y(firstPoint->value - 150.0, firstPoint->value + 150.0);
                    } else {
                        customplot_->yAxis->setRange(firstPoint->value - 150.0, firstPoint->value + 150.0);
                    }
                }
            }
        }
    }
}

void CurvesProcessing::AllCurvePoints()
{
    if (Gr_curve_) {
        for (const auto& item_graf : dataprofile_->getCurves())
        {
           SetCurvePoint(&item_graf.second);
        }
    }
}

void CurvesProcessing::SetCurvePoint(const Curve *item)
{
    if (item) {
        metks_[item->id] = std::make_unique<ObjectCurve>(item, static_cast<ObjectCurve::Type>(type_), customplot_);
    }
}

//void CurvesProcessing::CreatedCurvePoint(QCPItemTracer* tracer_profile)
//{
//    if (tracer_profile) {
//        const SlopesPoint* new_item = dataprofile_->SetCreatedSlopesPoint(indexer_profile_.at(tracer_profile->position->key()));
//        if (new_item) {
//            SetCurvePoint(new_item);
//        }
//    }
//}

//void CurvesProcessing::SetupKeyTracer(QMouseEvent *event)
//{
//    QPoint pixelPos = event->pos();
//    double x = customplot_->xAxis->pixelToCoord(pixelPos.x());
////    tracer_operatorpoint_->setGraphKey(x);
////    tracer_operatorpoint_->setVisible(true);
//    tracer_profile_->setGraphKey(x);
//}

//QCPItemPixmap* CurvesProcessing::SearchCurrentSelect(const QPoint& checkPoint)
//{
//    if (auto fiitem = customplot_->itemAt(checkPoint)) {
//        if (auto* pixItem = qobject_cast<QCPItemPixmap*>(fiitem)) {
//            return pixItem;
//        }
//    }
//    return nullptr;
//}

void CurvesProcessing::mousePress(QMouseEvent *event)
{
//    customplot_->deselectAll();
//    SetupKeyTracer(event);
//    if (curentselect_)
//        curentselect_->setPixmap(unc_metka_);

//    curentselect_ = SearchCurrentSelect(event->pos());

//    if (curentselect_)
//        curentselect_->setPixmap(sel_metka_);

//    customplot_->replot();

//    if (event->button() == Qt::LeftButton) {
//        LeftPress(curentselect_);
//    } else if (event->button() == Qt::RightButton) {
//        LoadContexMenu(curentselect_, event);
//    }
}

void CurvesProcessing::LoadContexMenu(QCPItemPixmap* item, QMouseEvent *event)
{
    Curves_contextmenu* contmenu = new Curves_contextmenu(item, customplot_);
    connect(contmenu, &Curves_contextmenu::Del_point, this, &CurvesProcessing::delete_mark);//Удаление точки разметки профиля
    connect(contmenu, &Curves_contextmenu::All_Del_points,  this, [&] () {
        all_delete_mark();
        customplot_->replot();
    });//Удаление точки разметки профиля
    contmenu->setAttribute(Qt::WA_DeleteOnClose);
    contmenu->showAtPos(event->globalPos());
}

//void CurvesProcessing::LeftPress(QCPItemPixmap* item)
//{
//     customplot_->replot();
////     qDebug() << 89568 <<tracer_operatorpoint_->position->key()<<tracer_profile_->position->key();
//     if (!item || (std::abs(item->topLeft->key() - tracer_profile_->position->key()) > delta_x_operpoint_)) {
//         CreatedCurvePoint(tracer_profile_);
//     }
//     customplot_->replot();
//}

void CurvesProcessing::MoveMetk(QMouseEvent *event)
{
////    qDebug() << 3333 << event;
//    if ((event->buttons() & Qt::LeftButton) && curentselect_) {
//        if (!movepoint_) {
//            movepoint_ = new QCPItemPixmap(customplot_);
//            movepoint_->setPixmap(mov_metka_);
//            movepoint_->setScaled(false, Qt::IgnoreAspectRatio);
//            movepoint_->setSelectable(true);
//            movepoint_->setSelectedPen(QPen(Qt::NoPen));
//            movepoint_->topLeft->setType(QCPItemPosition::ptPlotCoords);
//        }
//        double x = customplot_->xAxis->pixelToCoord(event->pos().x());//Положение мыши по x на нашем кастомплоте
//        tracer_profile_->setGraphKey(x);
//        customplot_->replot();
//        movepoint_->topLeft->setCoords(tracer_profile_->position->key(), tracer_profile_->position->value());
//        customplot_->replot();
//    }
}

void CurvesProcessing::ReleseMetk(QMouseEvent *event)
{




}
