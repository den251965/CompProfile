#include "reportplan.h"


ReportPlan::ReportPlan(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent) :
    QObject(parent),
    customplot_(customplot),
    dataprofile_(dataprofile),
    x_axis_(x_axis)
{
    qDebug() << "Стартуем" << __func__;
    setup_customplot();
    load_profdata();
    set_border();

    customplot_->replot();
    qDebug() << "Окончание" << __func__;
}

void ReportPlan::setup_customplot()
{
    Gr_object_ = customplot_->addGraph();
    Gr_object_->setPen(QPen(Qt::black));
    //
    customplot_->xAxis->setTicker(x_axis_->GetpAxis());
    customplot_->xAxis->setVisible(false);//X ось просто скрываем
    //Y ось
    QVector<double> positions;
    QVector<QString> labels;
    QSharedPointer<QCPAxisTickerText> textTicker = customplot_->yAxis->ticker().staticCast<QCPAxisTickerText>();
    positions << base_ + base_y_slop;
    labels  << "План пути";
    textTicker->addTicks(positions, labels);
}

//Отрисовка 0 графика это линия от начала и доконца графика
void ReportPlan::load_profdata()
{
    Gr_object_->data()->clear();

    std::tuple<uint64_t, uint64_t> border = dataprofile_->Min_Max_Border();
    uint64_t id_min = std::get<0>(border);
    uint64_t id_max = std::get<1>(border);
    if (id_min == INT_MAX || id_max == INT_MAX) {
        return;
    }

    if (dataprofile_)
    {
        const std::vector<Profile>& prof = dataprofile_->Getprof();
        if (prof.size() > 0) {
            double syscoorMin = prof.at(id_min - 1).syscoor;
            double syscoorMax = prof.at(id_max - 1).syscoor;
            Gr_object_->addData(syscoorMin, base_ + base_y_slop);
            Gr_object_->addData(syscoorMax, base_ + base_y_slop);
        }
    }
}

void ReportPlan::set_border()
{
    QPointer<QCPItemLine> line = new QCPItemLine(customplot_);
    line->start->setType(QCPItemPosition::ptPlotCoords);
    line->end->setType(QCPItemPosition::ptPlotCoords);
    line->start->setCoords(customplot_->xAxis->range().lower,base_);
    line->end->setCoords(customplot_->xAxis->range().upper, base_);
    connect(customplot_->xAxis,
            static_cast<void (QCPAxis::*)(const QCPRange &, const QCPRange &)>(&QCPAxis::rangeChanged),
            this, [line](const QCPRange &ty, const QCPRange &) {
        line->start->setCoords(ty.lower, base_);
        line->end->setCoords(ty.upper, base_);
    });
}
