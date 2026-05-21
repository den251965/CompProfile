#include "profile_processing.h"

const QString ProfileMrkProcessing::metka_
{
    "<svg width=\"16\" height=\"32\" viewBox=\"0 0 16 32\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<line x1=\"8\" y1=\"32\" x2=\"8\" y2=\"16\" stroke=\"%1\" stroke-width=\"1\"/>"
    "<polygon points=\"8,16 0,0 16,0\" fill=\"%1\"/>"
    "</svg>"
};

template<typename T>
void ProfileMrkProcessing::clearprimitive(T *&pixmapItem)
{
    if (pixmapItem) {
        customplot_->removeItem(pixmapItem);
        pixmapItem = nullptr;
    }
};

ProfileMrkProcessing::ProfileMrkProcessing(DataProfile *dataprofile, QCustomPlot* customplot, KeyMoveScaled* scaled, WayCoord* x_axis, QObject* parent) :
    QObject(parent),
    customplot_(customplot),
    dataprofile_(dataprofile),    
    x_axis_(x_axis),
    scaled_(scaled)
{
    qDebug() << "Стартуем ProfileMrkProcessing";
    sel_metka_ = Instrument::setSVGRender(metka_.arg("red"));
    unc_metka_ = Instrument::setSVGRender(metka_.arg("green"));
    mov_metka_ = Instrument::setSVGRender(metka_.arg("darkBlue"));

    setup_customplot();
    setup_pushbutton();
    setup_axiswaycoord();
    load_signal_movrment();

    LoadDataProfilGraf();
    AllInflectionPoints();

    setup_tracer();

    customplot_->replot();
}

ProfileMrkProcessing::~ProfileMrkProcessing()
{
    qDebug() << "Закрытие ProfileMrkProcessing";
}

void ProfileMrkProcessing::cleanup()
{
    if (tracer_profile_) {
        tracer_profile_->setGraph(nullptr);
    }    
    customplot_->clearPlottables();
    customplot_->replot();
}

void ProfileMrkProcessing::setup_pushbutton()
{
    if (button_)
        delete button_;
    button_ = new QPushButton("Авторазметка", customplot_);
    button_->setGeometry(10, 10, 150, 30);
    button_->show();
    button_->raise();
    connect(button_, &QPushButton::clicked, this, &ProfileMrkProcessing::automatic_markup);
}

void ProfileMrkProcessing::automatic_markup()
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
    dataprofile_->Compute_Profile_marks();
    AllInflectionPoints();
    customplot_->replot();
}

void ProfileMrkProcessing::setup_customplot()
{
    customplot_->setFocusPolicy(Qt::StrongFocus); // разрешить фокус
    customplot_->setFocus(); // установить фокус
    customplot_->setInteractions(QCP::iSelectItems);//добавляем интерактив к объектам
    //Профиль
    Gr_profil_ = customplot_->addGraph();//Создаем новый график 0
    Gr_profil_->setPen(QPen(Qt::blue));
    Gr_profil_->setName("Разметка профиля");
    customplot_->legend->setVisible(true);
    //Разметка профиля
    Gr_infpoints_ = customplot_->addGraph();
    Gr_infpoints_->setPen(QPen(Qt::red));
    Gr_infpoints_->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle, 5));
    Gr_infpoints_->removeFromLegend();
}

void ProfileMrkProcessing::delete_mark(QCPItemPixmap *item)
{
    if (item) {
        uint64_t id = item->property("id").value<uint64_t>();
        if (dataprofile_->GetDeleteSlopesPoint(id)) {
            metks_.erase(id);
            double key = item->topLeft->key();
            Gr_infpoints_->data()->remove(key);
            clearprimitive(item);
            customplot_->replot();
            curentselect_ = nullptr;
        }
    }
}

void ProfileMrkProcessing::all_delete_mark()
{
//     qDebug() << 8888 << Gr_infpoints_->data()->size();
     dataprofile_->DeleteAllSlopesPoint();
     for (auto& item : metks_) {
         Gr_infpoints_->data()->remove(item.second->topLeft->key());
         clearprimitive(item.second);
     }
     metks_.clear();
}

void ProfileMrkProcessing::setup_axiswaycoord()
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

void ProfileMrkProcessing::load_signal_movrment()
{
    connect(customplot_, &QCustomPlot::mousePress, this, &ProfileMrkProcessing::mousePress);//
    connect(customplot_, &QCustomPlot::mouseMove, this, &ProfileMrkProcessing::MoveMetk);//  Движение мыши
    connect(customplot_, &QCustomPlot::mouseRelease, this, &ProfileMrkProcessing::ReleseMetk);//  Отпускание кнопки мыши
}

void ProfileMrkProcessing::setup_tracer()
{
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

void ProfileMrkProcessing::LoadDataProfilGraf()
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

void ProfileMrkProcessing::StartWindow()
{
    if (scaled_) {
        if (Gr_profil_) {
            QCPGraphDataContainer* container = Gr_profil_->data().get();
            if (container && !container->isEmpty()) {
                auto firstPoint = container->begin();
                if (firstPoint) {
                    scaled_->setRangetGraf_X(firstPoint->key - 10000, firstPoint->key + 1000000);
                    scaled_->setRangetGraf_Y(firstPoint->value - 20, firstPoint->value + 20);
                }
            }
        }
    }
}

void ProfileMrkProcessing::AllInflectionPoints()
{
    if (Gr_infpoints_) {
        for (const auto& item_graf : dataprofile_->Getsort_SlopesPoints())
        {
           SetInflectionPoint(item_graf);
        }
    }
}

void ProfileMrkProcessing::SetInflectionPoint(const SlopesPoint* item)
{
    if (item) {
        Gr_infpoints_->data()->add(*item->profile->plotIterator);
        QCPItemPixmap* pic = new QCPItemPixmap(customplot_);
        pic->setProperty("id", item->id);
        pic->setPixmap(unc_metka_);
        pic->setScaled(false, Qt::IgnoreAspectRatio);
        pic->setSelectable(true);
        pic->setSelectedPen(QPen(Qt::NoPen));
        pic->topLeft->setType(QCPItemPosition::ptPlotCoords);
        pic->topLeft->setCoords(item->profile->plotIterator->key, item->profile->plotIterator->value);
        metks_[item->id] = pic;
    }
}

void ProfileMrkProcessing::CreatedInflectionPoint(QCPItemTracer* tracer_profile)
{
    if (tracer_profile) {
        const SlopesPoint* new_item = dataprofile_->SetCreatedSlopesPoint(indexer_profile_.at(tracer_profile->position->key()));
        if (new_item) {
            SetInflectionPoint(new_item);
        }
    }
}

void ProfileMrkProcessing::SetupKeyTracer(QMouseEvent *event)
{
    QPoint pixelPos = event->pos();
    double x = customplot_->xAxis->pixelToCoord(pixelPos.x());
//    tracer_operatorpoint_->setGraphKey(x);
//    tracer_operatorpoint_->setVisible(true);
    tracer_profile_->setGraphKey(x);
}

QCPItemPixmap* ProfileMrkProcessing::SearchCurrentSelect(const QPoint& checkPoint)
{
    if (auto fiitem = customplot_->itemAt(checkPoint)) {
        if (auto* pixItem = qobject_cast<QCPItemPixmap*>(fiitem)) {
            return pixItem;
        }
    }
    return nullptr;
}

void ProfileMrkProcessing::mousePress(QMouseEvent *event)
{
    customplot_->deselectAll();
    SetupKeyTracer(event);
    if (curentselect_)
        curentselect_->setPixmap(unc_metka_);

    curentselect_ = SearchCurrentSelect(event->pos());

    if (curentselect_)
        curentselect_->setPixmap(sel_metka_);

    customplot_->replot();

    if (event->button() == Qt::LeftButton) {
        LeftPress(curentselect_);
    } else if (event->button() == Qt::RightButton) {
        LoadContexMenu(curentselect_, event);
    }
}

void ProfileMrkProcessing::LoadContexMenu(QCPItemPixmap* item, QMouseEvent *event)
{
    Profile_contextmenu* contmenu = new Profile_contextmenu(item, customplot_);
    connect(contmenu, &Profile_contextmenu::Del_point, this, &ProfileMrkProcessing::delete_mark);//Удаление точки разметки профиля
    connect(contmenu, &Profile_contextmenu::All_Del_points,  this, [&] () {
        all_delete_mark();
        customplot_->replot();
    });//Удаление точки разметки профиля
    contmenu->setAttribute(Qt::WA_DeleteOnClose);
    contmenu->showAtPos(event->globalPos());
}

void ProfileMrkProcessing::LeftPress(QCPItemPixmap* item)
{
     customplot_->replot();
//     qDebug() << 89568 <<tracer_operatorpoint_->position->key()<<tracer_profile_->position->key();
     if (!item || (std::abs(item->topLeft->key() - tracer_profile_->position->key()) > delta_x_operpoint_)) {
         CreatedInflectionPoint(tracer_profile_);
     }
     customplot_->replot();
}

void ProfileMrkProcessing::MoveMetk(QMouseEvent *event)
{
//    qDebug() << 3333 << event;
    if ((event->buttons() & Qt::LeftButton) && curentselect_) {
        if (!movepoint_) {
            movepoint_ = new QCPItemPixmap(customplot_);
            movepoint_->setPixmap(mov_metka_);
            movepoint_->setScaled(false, Qt::IgnoreAspectRatio);
            movepoint_->setSelectable(true);
            movepoint_->setSelectedPen(QPen(Qt::NoPen));
            movepoint_->topLeft->setType(QCPItemPosition::ptPlotCoords);
        }
        double x = customplot_->xAxis->pixelToCoord(event->pos().x());//Положение мыши по x на нашем кастомплоте
        tracer_profile_->setGraphKey(x);
        customplot_->replot();
        movepoint_->topLeft->setCoords(tracer_profile_->position->key(), tracer_profile_->position->value());
        customplot_->replot();
    }
}

void ProfileMrkProcessing::ReleseMetk(QMouseEvent *event)
{
//    qDebug() << 5555 << event;
    if (curentselect_)
    {
        double x = customplot_->xAxis->pixelToCoord(event->pos().x());//Положение мыши по x на нашем кастомплоте
        tracer_profile_->setGraphKey(x);
        customplot_->replot();
        size_t x_id = indexer_profile_.at(tracer_profile_->position->key());
        uint64_t id = curentselect_->property("id").value<uint64_t>();
        const SlopesPoint* new_item = dataprofile_->SetMoverSlopesPoint(id, x_id);
        if (new_item) {
            double key = curentselect_->topLeft->key();
            Gr_infpoints_->data()->remove(key);
            Gr_infpoints_->data()->add(*new_item->profile->plotIterator);
            curentselect_->topLeft->setCoords(new_item->profile->plotIterator->key, new_item->profile->plotIterator->value);
            if (movepoint_) {
                clearprimitive(movepoint_);
                movepoint_ = nullptr;
            }
        }
        curentselect_->setPixmap(unc_metka_);
        curentselect_ = nullptr;
        customplot_->replot();
    }
}
