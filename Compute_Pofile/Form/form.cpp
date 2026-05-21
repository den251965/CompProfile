#include "form.h"
#include "ui_form.h"

Form::Form(TYPE_GRAF type, BDConnector* apriorBD, const DataFiles* current_file, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Form),
    type_(type),
    data_apr_(std::make_unique<DATA_APR>(apriorBD, current_file)),
    current_file_(current_file)
{
    ui->setupUi(this);

    dataprofile_ = std::make_unique<DataProfile> (current_file, this);

    SetupAxis();
    SetupGraf();

    // Создаем новое событие нажатия кнопки (правая стрелка)
    QKeyEvent pressEvent(QEvent::KeyPress, Qt::Key_Right, Qt::NoModifier);

    // Отправляем событие целевой виджету
    QApplication::sendEvent(this, &pressEvent);

    // Дополнительно можно послать событие отпускания клавиши 
    QKeyEvent releaseEvent(QEvent::KeyRelease, Qt::Key_Right, Qt::NoModifier);
    QApplication::sendEvent(this, &releaseEvent); 

    connect(dataprofile_.get(), &DataProfile::BeginENDModel, this,
        [this](int km, int m, int km_1, int m_1) {
            emit BeginENDModel(km, m, km_1, m_1);
        }
    );

}  

void Form::SetupAxis()
{
    x_axis_ = std::make_unique<WayCoord> (data_apr_.get(), dataprofile_.get());
    x_axis_->SetCurrentAnchorPoint(dataprofile_->GetCurrentAnchorPoint());

    switch (type_) {
    case OBJECT:
    {
        connect(dataprofile_.get(), &DataProfile::UpdatePiketaje, this,
            [this]() {
                x_axis_->SetCurrentAnchorPoint(dataprofile_->GetCurrentAnchorPoint());
                if (obj_) {
                    obj_->update_all_objectway_lable();
                }
                ui->qcustomplot_2->replot();
            }
        );
        connect(dataprofile_.get(), &DataProfile::UpdateOperatorPointWayCoor, this,
                [this](OperatorPoint& apply_operpoint) {
            x_axis_->ComputeNewApplyOperatorpoint(apply_operpoint);
        });
        break;
    }
    case CURVES:
    case PROFIL:
    case REZULT:
    {
        break;
    }
    }

}

void Form::Clearing_graf(QCustomPlot* customplot)
{
    if (customplot) {
        customplot->clearPlottables();
        customplot->clearItems();
        customplot->replot();
    }
}

Form::~Form()
{
    qDebug() << "Удаление формы обработки";
    Clearing_graf(ui->qcustomplot_1);
    Clearing_graf(ui->qcustomplot_2);
    Clearing_graf(ui->qcustomplot_3);

    delete obj_;
    delete planobj_;
    delete profmark_;
    delete slop_;
    delete dlinf_;
    delete curv_;
    delete urov_;
    delete rep_prf_;
    delete rep_way_;
    delete rep_slp_;
    delete rep_slp_such_;
    delete rep_pln_;
    delete rep_km_;
    delete ui;
}

void Form::SetupGraf()
{
    scaled_ = std::make_unique<KeyMoveScaled>(ui->qcustomplot_1);
    scaled_->SetChildCustomplot(ui->qcustomplot_2);
    scaled_->SetChildCustomplot(ui->qcustomplot_3);
    switch (type_) {
    case OBJECT:
    {
        if (obj_)
            delete obj_;
        obj_ = new ObjectProcessing (dataprofile_.get(), ui->qcustomplot_1, scaled_.get(), x_axis_.get(), this);
        connect(obj_, &ObjectProcessing::Created_piketaje, this, &Form::updating_piketaje);
        connect(obj_, &ObjectProcessing::Created_mover_piketaje, this,
                [this]() {
            x_axis_->Updating();
        });
        if (planobj_)
            delete planobj_;
        planobj_ = new StasionWay(dataprofile_.get(), ui->qcustomplot_3, x_axis_.get(), this);
        //сигнал на обновление объекта на плане
        connect(obj_, &ObjectProcessing::Created_objectway, this,
                [this](QSet<uint64_t>& obj) {
            planobj_->Create_selected_object_way(obj);
        });
        //сигнал на удалеение объекта на плане
        connect(obj_, &ObjectProcessing::Deleted_objectway, this,
                [this](QSet<uint64_t>& obj) {
            planobj_->Delete_selected_object_way(obj);
        });       
        break;
    }
    case CURVES:
    {
        if (curv_)
            delete curv_;
        curv_ = new CurvesProcessing(CurvesProcessing::CURVE, dataprofile_.get(), ui->qcustomplot_1, scaled_.get(), x_axis_.get(), this);
        if (urov_)
            delete urov_;
        urov_ = new CurvesProcessing(CurvesProcessing::UROVEN, dataprofile_.get(), ui->qcustomplot_2, scaled_.get(), x_axis_.get(), this);
        break;
    }
    case PROFIL:
    {
        if (profmark_)
            delete profmark_;
        profmark_ = new ProfileMrkProcessing(dataprofile_.get(), ui->qcustomplot_1, scaled_.get(), x_axis_.get(), this);
        if (dlinf_)
            delete dlinf_;
        dlinf_ = new DeltaInflectionPoints(dataprofile_.get(), ui->qcustomplot_2, x_axis_.get(), this);

        if (slop_)
            delete slop_;
        slop_ = new StraightenedSlopes(dataprofile_.get(), ui->qcustomplot_3, x_axis_.get(), this);
        break;
    }
    case REZULT:
    {
        if (rep_prf_)
            delete rep_prf_;
        rep_prf_ = new ReportObjectProfile(dataprofile_.get(), ui->qcustomplot_1, scaled_.get(), x_axis_.get(), this);
        if (rep_way_)
            delete rep_way_;
        rep_way_ = new ReportStasionWay(dataprofile_.get(), ui->qcustomplot_2, x_axis_.get(), this);
        if (rep_slp_)
            delete rep_slp_;
        rep_slp_ = new ReportStraightenedSlopes(dataprofile_.get(), ui->qcustomplot_2, x_axis_.get(), ReportStraightenedSlopes::Slopes, this);
        if (rep_slp_such_)
            delete rep_slp_such_;
        ReportStraightenedSlopes::Type type = current_file_->typeway == 0 ? ReportStraightenedSlopes::Piket :
                                                                            ReportStraightenedSlopes::metr50;
        rep_slp_such_ = new ReportStraightenedSlopes(dataprofile_.get(), ui->qcustomplot_2, x_axis_.get(), type, this);
        if ( rep_pln_)
            delete  rep_pln_;
        rep_pln_ = new ReportPlan(dataprofile_.get(), ui->qcustomplot_2, x_axis_.get(), this);
        if ( rep_km_)
            delete  rep_km_;
        rep_km_ = new ReportKilometr(dataprofile_.get(), ui->qcustomplot_2, x_axis_.get(), this);
        rep_prf_->StartWindow();
        break;
    }
    }
}

void Form::Settings()
{
    switch (type_) {
    case OBJECT:
    {
        setWindowTitle("Разметка объектов профиля");
        ui->qcustomplot_2->setVisible(false);
        ui->qcustomplot_3->setFixedHeight(ui->qcustomplot_1->height() * 2 / 3);
        break;
    }
    case PROFIL:
    {
        setWindowTitle("Разметка профиля");
        ui->qcustomplot_2->setFixedHeight(ui->qcustomplot_1->height() * 2 / 3);
        ui->qcustomplot_3->setFixedHeight(ui->qcustomplot_1->height() / 2);
        break;
    }
    case CURVES:
        setWindowTitle("Разметка кривых");
        ui->qcustomplot_3->setVisible(false);
        break;
    case REZULT:
    {
        setWindowTitle("Исполненый профиль");
        ui->qcustomplot_3->setVisible(false);
        break;
    }
    }
}

void Form::keyPressEvent(QKeyEvent *event)
{
    if (scaled_) {
        scaled_->keyPressEvent(event);
    }
}

void Form::updating_piketaje(uint64_t id, int km, int m)
{
    qDebug() << km << m;
    if (!data_apr_->IsCoordInRange(km, m)) {
        QMessageBox::warning(this, "Точка привязки пикетажа", "Неверный ввод координаты км или м");
        return;
    }
    dataprofile_->setPiketaje(id, km, m);
}
