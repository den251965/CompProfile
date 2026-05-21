#include "straightenedslopes.h"

StraightenedSlopes::StraightenedSlopes(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent) :
    QObject(parent),
    customplot_(customplot),
    dataprofile_(dataprofile),
    x_axis_(x_axis)
{
    setup_customplot();
    load_profdata();
    load_straightenedslopes();

    connect(dataprofile_, &DataProfile::all_deltarezults, this, [this]() {
        load_straightenedslopes();
        customplot_->replot();
    });

    customplot_->replot();
}

void StraightenedSlopes::setup_customplot()
{
    Gr_object_ = customplot_->addGraph();
    Gr_object_->setPen(QPen(Qt::black));
    Gr_object_->setName("Уклоны ");
    customplot_->legend->setVisible(true);
    Gr_delta_ = customplot_->addGraph();
    Gr_delta_->setPen(QPen(Qt::black));
    Gr_delta_->removeFromLegend();
    Gr_gr_ = customplot_->addGraph();
    Gr_gr_->setPen(QPen(Qt::black));
    Gr_gr_->removeFromLegend();
    //опорные точки профиля
    customplot_->yAxis->setRange(-1, 17);////// размеры оси Y ВЫСОТА//qp
    customplot_->xAxis->setTicker(x_axis_->GetpAxis());
    customplot_->xAxis->setVisible(false);//X ось просто скрываем
    //Y ось
    customplot_->yAxis->grid()->setZeroLinePen(Qt::NoPen);
    customplot_->yAxis->grid()->setPen(Qt::NoPen);
    customplot_->yAxis->setTickLabelColor(Qt::white);
    customplot_->yAxis->grid()->setSubGridVisible(false);
}

void StraightenedSlopes::load_profdata()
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

void StraightenedSlopes::load_straightenedslopes()
{
    qInfo() <<QTime::currentTime() << __func__ <<  "Старт отображения уклонов";
    Gr_delta_->data()->clear();
    Gr_gr_->data()->clear();
    clearing_text();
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

    double y_begin, y_end, delta;
    double ukl, len;
    double x_ukl, x_len;    


    ukls_.resize(set_inf.size());
    lens_.resize(set_inf.size());
    size_t i = 0;

    QString lb_len, lb_ukl;
    while (end != set_inf.cend()) {
        //
        len = std::abs((*begin)->profile->syscoor - (*end)->profile->syscoor) / 1000;
        delta = (*begin)->profile->point_op - (*end)->profile->point_op;
        ukl = std::abs(delta) / len;
        lb_len = QString::number(len, 'f', 0);
        lb_ukl = QString::number(ukl, 'f', 2);

        //Уклоны
        if (lb_ukl == "0.00") {
            y_begin = 8;
            y_end = 8;
        } else if (delta > 0) {
            y_begin = 16;
            y_end = 0;
        } else {
            y_begin = 0;
            y_end = 16;
        }
        Gr_delta_->addData((*begin)->profile->syscoor, y_begin);
        Gr_delta_->addData((*end)->profile->syscoor, y_end);
        //Границы
        Gr_gr_->addData((*begin)->profile->syscoor, 0);
        Gr_gr_->addData((*begin)->profile->syscoor, 16);
        Gr_gr_->addData((*end)->profile->syscoor, 16);
        Gr_gr_->addData((*end)->profile->syscoor, 0);
        //Уклон
        QCPItemText* label_ukl = new QCPItemText(customplot_);

        label_ukl->setPositionAlignment((*begin)->profile->point_op <= (*end)->profile->point_op ? Qt::AlignBottom | Qt::AlignLeft
                 : Qt::AlignRight | Qt::AlignBottom);

        label_ukl->setSelectable(false);
        label_ukl->setText(lb_ukl);
        x_ukl = (*begin)->profile->point_op <= (*end)->profile->point_op ? (*begin)->profile->syscoor + 1500 : (*end)->profile->syscoor - 1500;
        label_ukl->position->setCoords(x_ukl, 10);
        ukls_[i] = label_ukl;
        //Длинна
        QCPItemText* label_len = new QCPItemText(customplot_);

        label_len->setPositionAlignment((*begin)->profile->point_op <= (*end)->profile->point_op ? Qt::AlignRight | Qt::AlignBottom
                : Qt::AlignBottom | Qt::AlignLeft);

        label_len->setSelectable(false);
        label_len->setText(lb_len);        
        x_len = (*begin)->profile->point_op <= (*end)->profile->point_op ? (*end)->profile->syscoor - 1500 : (*begin)->profile->syscoor + 1500;
        label_len->position->setCoords(x_len, 1);
        lens_[i] = label_len;
        ++begin;
        ++end;
        ++i;
    }
    qInfo() <<QTime::currentTime() << __func__ <<  "Конец отображения уклонов";
}

void StraightenedSlopes::clearing_text()
{
    qInfo() <<QTime::currentTime() << __func__ <<  "старт очистки лейблов";
    for (size_t i = 0; i < ukls_.size(); ++i) {
        if (ukls_[i])
            customplot_->removeItem(ukls_[i]);
        if (lens_[i])
            customplot_->removeItem(lens_[i]);
    }
    ukls_.clear();
    lens_.clear();
    qInfo() <<QTime::currentTime() << __func__ <<  "конец очистки лейблов";
}

