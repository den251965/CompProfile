#include "reportstraightenedslopes.h"

ReportStraightenedSlopes::ReportStraightenedSlopes(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, Type type, QObject* parent) :
    QObject(parent),
    customplot_(customplot),
    dataprofile_(dataprofile),
    x_axis_(x_axis),
    type_(type),
    base_(type == Slopes ? 220 : 150)
{
    qDebug() << "Стартуем" << __func__;
    setup_customplot();
    load_profdata();

    if (!dataprofile_) {
        qWarning() <<__func__ <<  "данные отсутствуют";
        return;
    }

    switch (type) {
    case Slopes: {
        load_ReportStraightenedSlopes(border_way_real());
        break;
    }
    default: {
        load_ReportStraightenedSlopes(compute_rel_ukl());
        break;
    }
    }

    set_border_graf();
    customplot_->replot();
    qDebug() << "Окончание" << __func__;
}

const std::set<const SlopesPoint *, DataProfile::CompareSlopesPointBySyscoor> ReportStraightenedSlopes::border_way_real()
{
    fiks_.clear();
    std::set<const SlopesPoint *, DataProfile::CompareSlopesPointBySyscoor> temp_set;
    if (dataprofile_)
    {
        std::tuple<uint64_t, uint64_t> border = dataprofile_->Min_Max_Border();
        uint64_t id_min = std::get<0>(border);
        uint64_t id_max = std::get<1>(border);
        if (id_min == INT_MAX || id_max == INT_MAX) {
            return temp_set;
        }

        const std::vector<Profile>& prof = dataprofile_->Getprof();
        inclopesPoint(prof[id_min - 1],  temp_set);
        for (auto item : dataprofile_->Getsort_SlopesPoints()) {
            if (id_min <= item->profile->id && id_max >= item->profile->id)
                inclopesPoint(prof[item->profile->id - 1], temp_set);
        }
        inclopesPoint(prof[id_max - 1], temp_set);
    }
    return temp_set;
}

void ReportStraightenedSlopes::setup_customplot()
{
    Gr_object_ = customplot_->addGraph();
    Gr_object_->setPen(QPen(Qt::black));
    Gr_delta_ = customplot_->addGraph();
    Gr_delta_->setPen(QPen(Qt::black));
    Gr_delta_->removeFromLegend();
    Gr_gr_ = customplot_->addGraph();
    Gr_gr_->setPen(QPen(Qt::black));
    //Y ось
    QVector<double> positions;
    QVector<QString> labels;
    QSharedPointer<QCPAxisTickerText> textTicker = customplot_->yAxis->ticker().staticCast<QCPAxisTickerText>();
    positions << base_ + 36 << base_;
    switch (type_) {
    case (Slopes):
    {
        labels  << "Отметки спрямленных уклонов, см" << "Спрямленные уклоны";
        break;
    }
    default :
    {
        labels  << "Отметки профиля, см" << "Существующие уклоны";
        break;
    }
    }
    textTicker->addTicks(positions, labels);
}

void ReportStraightenedSlopes::load_profdata()
{
    Gr_object_->data()->clear();
    if (dataprofile_)
    {
        std::tuple<uint64_t, uint64_t> border = dataprofile_->Min_Max_Border();
        uint64_t id_min = std::get<0>(border);
        uint64_t id_max = std::get<1>(border);
        if (id_min == INT_MAX || id_max == INT_MAX) {
            return;
        }

        const std::vector<Profile>& prof = dataprofile_->Getprof();
        if (prof.size() > 0) {
            double syscoorMin = prof.at(id_min - 1).syscoor;
            double syscoorMax = prof.at(id_max - 1).syscoor;
            Gr_object_->addData(syscoorMin, base_ - base_y_slop);
            Gr_object_->addData(syscoorMax, base_ - base_y_slop);
        }
    }
}

void ReportStraightenedSlopes::inclopesPoint(const Profile& item, std::set<const SlopesPoint *, DataProfile::CompareSlopesPointBySyscoor> &temp_set)
{
    SlopesPoint temp;
    temp.id = fiks_.size();
    temp.profile = &item;
    fiks_.emplace(temp.id, std::move(temp));
    temp_set.insert(&fiks_[fiks_.size() - 1]);
}

const std::set<const SlopesPoint *, DataProfile::CompareSlopesPointBySyscoor> ReportStraightenedSlopes::compute_rel_ukl()
{
    fiks_.clear();
    std::set<const SlopesPoint *, DataProfile::CompareSlopesPointBySyscoor> temp_set;

    std::vector<Profile>& vec_prof = dataprofile_->getUploadProfile();

    std::tuple<uint64_t, uint64_t> border = dataprofile_->Min_Max_Border();
    uint64_t id_min = std::get<0>(border);
    uint64_t id_max = std::get<1>(border);
    if (id_min == INT_MAX || id_max == INT_MAX) {
        return temp_set;
    }

    if (!x_axis_)
        return temp_set;
    QSharedPointer<QCPAxisTickerWay>& axis = x_axis_->GetpAxis();
    QMap<double, int>& kilometr = axis->kilometr();
    auto km_begin = kilometr.cbegin();
    QMap<double, int>& piket = axis->piket();
    auto pik_begin = piket.cbegin();

    uint64_t i = id_min - 1;
    inclopesPoint(vec_prof[i], temp_set);

    while (i <= id_max - 1 && pik_begin != piket.cend()) {
        if (pik_begin.key() < vec_prof[id_min - 1].plotIterator->key) {
            ++pik_begin;
            continue;
        }
        if (vec_prof[i].plotIterator->key < pik_begin.key()){
            ++i;
        } else {
            inclopesPoint(vec_prof[i], temp_set);
            ++pik_begin;
        }
    }

    i = id_min;
    while (i <= id_max - 1 && km_begin != kilometr.cend()) {
        if (km_begin.key() < vec_prof[id_min - 1].plotIterator->key) {
            ++km_begin;
            continue;
        }
        if (vec_prof[i].plotIterator->key < km_begin.key()){
            ++i;
        } else {
            inclopesPoint(vec_prof[i], temp_set);
            ++km_begin;
        }
    }

    if (type_ == metr50) {
        auto begin = fiks_.begin();
        auto end = std::next(begin);

        i = id_min;

        double key;
        while (end != fiks_.end()) {
            key = (begin->second.profile->plotIterator->key +end->second.profile->plotIterator->key) / 2;
            if (key < vec_prof[id_min - 1].plotIterator->key) {
                ++begin;
                ++end;
                continue;
            } else if (vec_prof[i].plotIterator->key < key){
                ++i;
            } else {
                inclopesPoint(vec_prof[i], temp_set);
                ++begin;
                ++end;
            }
        }
    }

    inclopesPoint(vec_prof[id_max - 1], temp_set);


    return temp_set;
}

void ReportStraightenedSlopes::load_ReportStraightenedSlopes(const std::set<const SlopesPoint*, DataProfile::CompareSlopesPointBySyscoor>& set_inf)
{
    qInfo() <<QTime::currentTime() << __func__ <<  "Старт отображения уклонов";
    Gr_delta_->data()->clear();
    Gr_gr_->data()->clear();

    if (set_inf.size() < 2) {
        qInfo() <<__func__ <<  "точек спрямленных уклонов меньше 2";
        return;
    }
    auto begin = set_inf.cbegin();
    auto end = std::next(set_inf.cbegin());

    double y_begin, y_end, delta;
    double ukl, len;
    double x_ukl, x_len, x_prof;


    ukls_.resize(set_inf.size());
    lens_.resize(set_inf.size());
    prof_.resize(set_inf.size());
    size_t i = 0;
    double y_min = base_ - base_y_slop, y_max = base_ + base_y_slop;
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
            y_begin = base_;
            y_end = base_;
        } else if (delta > 0) {
            y_begin = y_max;
            y_end = y_min;
        } else {
            y_begin = y_min;
            y_end = y_max;
        }
        Gr_delta_->addData((*begin)->profile->syscoor, y_begin);
        Gr_delta_->addData((*end)->profile->syscoor, y_end);
        //Границы
        Gr_gr_->addData((*begin)->profile->syscoor, y_min);
        Gr_gr_->addData((*begin)->profile->syscoor, y_max);
        Gr_gr_->addData((*end)->profile->syscoor, y_max);
        Gr_gr_->addData((*end)->profile->syscoor, y_min);
        //Уклон
        QCPItemText* label_ukl = new QCPItemText(customplot_);
        label_ukl->setPositionAlignment((*begin)->profile->point_op <= (*end)->profile->point_op ? Qt::AlignBottom | Qt::AlignLeft
                 : Qt::AlignRight | Qt::AlignBottom);

        label_ukl->setSelectable(false);
        label_ukl->setText(lb_ukl);
        x_ukl = (*begin)->profile->point_op <= (*end)->profile->point_op ? (*begin)->profile->syscoor + 1500 : (*end)->profile->syscoor - 1500;
        label_ukl->position->setCoords(x_ukl, y_max - 10);
        ukls_[i] = label_ukl;
        //Длинна
        QCPItemText* label_len = new QCPItemText(customplot_);
        label_len->setPositionAlignment((*begin)->profile->point_op <= (*end)->profile->point_op ? Qt::AlignRight | Qt::AlignBottom
                : Qt::AlignBottom | Qt::AlignLeft);

        label_len->setSelectable(false);
        label_len->setText(lb_len);        
        x_len = (*begin)->profile->point_op <= (*end)->profile->point_op ? (*end)->profile->syscoor - 1500 : (*begin)->profile->syscoor + 1500;
        label_len->position->setCoords(x_len, y_min);
        lens_[i] = label_len;
        //Высоты
        QCPItemText* label_prof = new QCPItemText(customplot_);

        label_prof->setPositionAlignment(Qt::AlignBottom | Qt::AlignVCenter);
        label_prof->setRotation(270);
        label_prof->setSelectable(false);
        label_prof->setText(QString::number((*begin)->profile->point_op / 100));
        x_prof = (*begin)->profile->syscoor;
        label_prof->position->setCoords(x_prof, y_max + 2);
        prof_[i] = label_prof;
        ++begin;
        ++end;
        ++i;
    }

    QCPItemText* label_prof = new QCPItemText(customplot_);

    label_prof->setPositionAlignment(Qt::AlignBottom | Qt::AlignVCenter);
    label_prof->setRotation(270);
    label_prof->setSelectable(false);
    label_prof->setText(QString::number((*begin)->profile->point_op / 10));
    x_prof = (*begin)->profile->syscoor;
    label_prof->position->setCoords(x_prof, y_max + 2);
    prof_[i] = label_prof;

    qInfo() <<QTime::currentTime() << __func__ <<  "Конец отображения уклонов";
}

void ReportStraightenedSlopes::set_border(double y_gr)
{
    QPointer<QCPItemLine> line = new QCPItemLine(customplot_);
    line->start->setType(QCPItemPosition::ptPlotCoords);
    line->end->setType(QCPItemPosition::ptPlotCoords);
    line->start->setCoords(customplot_->xAxis->range().lower, y_gr);
    line->end->setCoords(customplot_->xAxis->range().upper, y_gr);
    connect(customplot_->xAxis,
            static_cast<void (QCPAxis::*)(const QCPRange &, const QCPRange &)>(&QCPAxis::rangeChanged),
            this, [line, y_gr](const QCPRange &ty, const QCPRange &) {
        line->start->setCoords(ty.lower, y_gr);
        line->end->setCoords(ty.upper, y_gr);
    });
}

void ReportStraightenedSlopes::set_border_graf()
{
    set_border(base_ + 54);
    set_border(base_ + base_y_slop);
    set_border(base_ - base_y_slop);
}
