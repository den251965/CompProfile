#include "reportkilometr.h"


ReportKilometr::ReportKilometr(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent) :
    QObject(parent),
    customplot_(customplot),
    dataprofile_(dataprofile),
    x_axis_(x_axis)
{
    qDebug() << "Стартуем" << __func__;
    setup_customplot();
    set_kilometr();
    set_pikets();
    set_border();

    customplot_->replot();
    qDebug() << "Окончание" << __func__;
}

void ReportKilometr::setup_customplot()
{
    Gr_object_ = customplot_->addGraph();
    Gr_object_->setPen(QPen(Qt::black));
    //
    customplot_->xAxis->setTicker(x_axis_->GetpAxis());
    customplot_->xAxis->setSubTicks(true);
    customplot_->xAxis->grid()->setSubGridVisible(true);// отображение линий подсетки
    customplot_->xAxis->setVisible(true);
    //Y ось
    QVector<double> positions;
    QVector<QString> labels;
    QSharedPointer<QCPAxisTickerText> textTicker = customplot_->yAxis->ticker().staticCast<QCPAxisTickerText>();
    positions << base_ + 5 << base_ / 2;
    labels  << "Пикеты" << "Километры";
    textTicker->addTicks(positions, labels);
}

void ReportKilometr::set_kilometr()
{
    std::tuple<uint64_t, uint64_t> border = dataprofile_->Min_Max_Border();
    uint64_t id_min = std::get<0>(border);
    uint64_t id_max = std::get<1>(border);
    if (id_min == INT_MAX || id_max == INT_MAX) {
        return;
    }

    std::vector<Profile>& vec_prof = dataprofile_->getUploadProfile();
    QSharedPointer<QCPAxisTickerWay>& axis = x_axis_->GetpAxis();
    QMap<double, int>& kilometr = axis->kilometr();
    auto km_begin = kilometr.cbegin();
    SPR_Object obj =  dataprofile_->getSprObject().at(3); //ось эц
    uint64_t i = id_min - 1;
    while (i <= id_max - 1 && km_begin != kilometr.cend()) {
        if (km_begin.key() < vec_prof[id_min - 1].plotIterator->key) {
            ++km_begin;
            continue;
        }
        if (vec_prof[i].plotIterator->key < km_begin.key()){
            ++i;
        } else {
            QCPItemPixmap* pic = new QCPItemPixmap(customplot_);
            pic->setScaled(false, Qt::IgnoreAspectRatio);
            pic->topLeft->setType(QCPItemPosition::ptPlotCoords);
            pic->setSelectedPen(QPen(Qt::NoPen));
            QPixmap ty = Instrument::setSVGRender(obj.Razm);
            pic->setPixmap(Instrument::povort(ty, 180));
            pic->topLeft->setCoords(vec_prof[i].plotIterator->key, 0);
            ++km_begin;
        }
    }

}

void ReportKilometr::set_pikets()
{
    std::tuple<uint64_t, uint64_t> border = dataprofile_->Min_Max_Border();
    uint64_t id_min = std::get<0>(border);
    uint64_t id_max = std::get<1>(border);
    if (id_min == INT_MAX || id_max == INT_MAX) {
        return;
    }

    std::vector<Profile>& vec_prof = dataprofile_->getUploadProfile();
    QSharedPointer<QCPAxisTickerWay>& axis = x_axis_->GetpAxis();
    QMap<double, int>& piket = axis->piket();
    auto pk_begin = piket.cbegin();
    SPR_Object obj =  dataprofile_->getSprObject().at(3); //ось эц
    uint64_t i = id_min - 1;
    while (i <= id_max- 1 && pk_begin != piket.cend()) {
        if (pk_begin.key() < vec_prof[id_min - 1].plotIterator->key) {
            ++pk_begin;
            continue;
        }
        if (vec_prof[i].plotIterator->key < pk_begin.key()){
            ++i;
        } else {
            QCPItemText* txt = new QCPItemText(customplot_);
            txt->setPositionAlignment(Qt::AlignCenter | Qt::AlignVCenter);
            txt->setText(QString::number(pk_begin.value()));
            txt->setSelectedPen(QPen(Qt::NoPen));
            txt->position->setCoords(vec_prof[i].plotIterator->key, base_ + 6);
            ++pk_begin;
        }
    }
}

void ReportKilometr::set_border()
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
