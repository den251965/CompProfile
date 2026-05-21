#include "deltainflectionpoints.h"
#include "../../../Setting/setting.h"

DeltaInflectionPoints::DeltaInflectionPoints(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent) :
    QObject(parent),
    customplot_(customplot),
    dataprofile_(dataprofile),
    x_axis_(x_axis)
{
    setup_customplot();
    load_profdata();
    all_deltarezults();
    customplot_->replot();

    connect(dataprofile_, &DataProfile::all_deltarezults, this, [this]() {
        all_deltarezults();
        customplot_->replot();
    });
}

void DeltaInflectionPoints::setup_customplot()
{
    Gr_object_ = customplot_->addGraph();
    Gr_object_->setPen(QPen(Qt::black));
    Gr_object_->setName("Отклонения профиля в мм");
    customplot_->legend->setVisible(true);

    Gr_delta_ = customplot_->addGraph();
    Gr_delta_->setPen(QPen(Qt::blue, 2));
    Gr_delta_->removeFromLegend();

    //опорные точки профиля
    double h_dop = Setting::ReadSetting(Setting::PROFILEDEVIATION).toDouble();

    customplot_->yAxis->setRange(-h_dop - 50, h_dop + 50);////// размеры оси Y ВЫСОТА//qp
    customplot_->xAxis->setTicker(x_axis_->GetpAxis());
    customplot_->xAxis->setVisible(true);
    //Y ось
    QVector<double> positions;
    QVector<QString> labels;
    QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);
    positions << -h_dop << h_dop;
    labels << QString::number(-h_dop) << QString::number(h_dop);
    textTicker->addTicks(positions, labels);
    customplot_->yAxis->setTicker(textTicker);
    customplot_->yAxis->grid()->setPen(QPen(Qt::red, 2));
}

//Отрисовка 0 графика это линия от начала и доконца графика
void DeltaInflectionPoints::load_profdata()
{
    Gr_object_->data()->clear();
    if (dataprofile_)
    {
        const std::vector<Profile>& prof = dataprofile_->Getprof();
        if (prof.size() > 0) {
            double syscoorMin = prof.at(0).syscoor;
            double syscoorMax = prof.at(prof.size() - 1).syscoor;
            Gr_object_->addData(syscoorMin, 0);
            Gr_object_->addData(syscoorMax, 0);
        }
    }
}

void DeltaInflectionPoints::all_deltarezults()
{
    qInfo() <<QTime::currentTime() << __func__ <<  "Старт отображения отклонений";
    Gr_delta_->data()->clear();
    if (!dataprofile_) {
        qWarning() <<__func__ <<  "данные отсутствуют";
        return;
    }
    const std::set<const SlopesPoint*, DataProfile::CompareSlopesPointBySyscoor>& set_inf = dataprofile_->Getsort_SlopesPoints();
    if (set_inf.size() < 2) {
        qInfo() <<__func__ <<  "точек спрямленных уклонов меньше 2";
        return;
    }
    auto begin = set_inf.cbegin();
    auto end = std::next(set_inf.cbegin());

    double len = std::abs((*end)->profile->syscoor - (*begin)->profile->syscoor);
    double ukl_seg = ((*end)->profile->point_op - (*begin)->profile->point_op) / len;
    double h_seg, delta;
    const std::vector<Profile>& prof = dataprofile_->Getprof();
    for (size_t i = (*begin)->profile->id - 1; i < prof.size(); ++i) {
        if (end == set_inf.cend())
            break;
        len = std::abs(prof[i].syscoor - (*begin)->profile->syscoor);
        delta = 0.0;
        if (prof[i].inflectionpoint) {
            if (prof[i].inflectionpoint->id == (*end)->id) {
                begin = end;
                ++end;
                if (end != set_inf.cend()) {
                    len = std::abs((*end)->profile->syscoor - (*begin)->profile->syscoor);
                    ukl_seg = ((*end)->profile->point_op - (*begin)->profile->point_op) / len;
                }
            }
        } else {
            h_seg = (*begin)->profile->point_op + ukl_seg * len;
            delta = prof[i].point_op - h_seg;
        }
        Gr_delta_->addData(prof[i].syscoor, delta);
    }
    qInfo() <<QTime::currentTime() << __func__ <<  "Конец отображения отклонений";
}
