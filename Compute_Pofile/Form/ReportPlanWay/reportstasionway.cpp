#include "reportstasionway.h"


ReportStasionWay::ReportStasionWay(DataProfile* dataprofile, QCustomPlot* customplot, WayCoord* x_axis, QObject* parent) :
    QObject(parent),
    customplot_(customplot),
    dataprofile_(dataprofile),
    x_axis_(x_axis)
{
    qDebug() << "Стартуем" << __func__;
    setup_customplot();
    load_profdata();
    load_Objects();
    customplot_->replot();
    qDebug() << "Выполено" << __func__;
}

void ReportStasionWay::setup_customplot()
{
    Gr_object_ = customplot_->addGraph();
    Gr_object_->setPen(QPen(Qt::black));
    //
    customplot_->yAxis->setRange(0, 320);////// размеры оси Y ВЫСОТА//qp
    customplot_->xAxis->setTicker(x_axis_->GetpAxis());
    customplot_->xAxis->setVisible(false);//X ось просто скрываем
    //Y ось
    QVector<double> positions;
    QVector<QString> labels;
    QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);
    positions << base_;
    labels << "Ситуация";
    textTicker->addTicks(positions, labels);
    customplot_->yAxis->setTicker(textTicker);
    customplot_->yAxis->grid()->setPen(QPen(Qt::NoPen));
}

//Отрисовка 0 графика это линия от начала и доконца графика
void ReportStasionWay::load_profdata()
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
            double syscoorMin = prof.at(id_min).syscoor;
            double syscoorMax = prof.at(id_max).syscoor;
            Gr_object_->addData(syscoorMin, base_);
            Gr_object_->addData(syscoorMax, base_);
        }
    }
}

void ReportStasionWay::load_Objects()
{
    if (dataprofile_)
    {
        std::tuple<uint64_t, uint64_t> border = dataprofile_->Min_Max_Border();
        uint64_t id_min = std::get<0>(border);
        uint64_t id_max = std::get<1>(border);
        if (id_min == INT_MAX || id_max == INT_MAX) {
            return;
        }

        for (const auto& item : dataprofile_->GetObjectWay())
        {
            load_ObjectWay(&item.second, id_min, id_max);
        }
    }
}

void ReportStasionWay::setQCPItemPixmap(const ObjectWay* item)
{
    removeQCPItemPixmap(item->id);
    QCPItemPixmap* newPixmap = new QCPItemPixmap(customplot_);
    newPixmap->topLeft->setType(QCPItemPosition::ptPlotCoords);
    newPixmap->bottomRight->setType(QCPItemPosition::ptPlotCoords);
    situation_[item->id] = newPixmap;
}

void ReportStasionWay::drawPattern61(QPainter &p, int width)
{
    QPen gr(Qt::black, 1);
    p.setPen(gr);
    p.setBrush(QBrush(Qt::black, Qt::BDiagPattern));
    p.drawRect(0, 8, width - 1, 16);
}

void ReportStasionWay::drawPattern62(QPainter &p, int width)
{
    QPen gr(Qt::black, 1, Qt::DashDotLine);
    p.setPen(gr);
    p.setBrush(QBrush(Qt::black, Qt::BDiagPattern));
    p.drawRect(0, 8, width - 1, 16);
}

void ReportStasionWay::drawPattern63(QPainter &p, int width)
{
    QPen gr(Qt::black, 1);
    p.setPen(gr);

    int segmentWidth = qMax(width / 10, 1);
    p.drawRect(6, 10, segmentWidth, 12);
    p.drawLine(6, 8, 6 + segmentWidth, 22);
    p.drawLine(6, 22, 6 + segmentWidth, 8);
    p.drawLine(0, 8, width - 1, 8);
    p.drawLine(0, 4, 0, 12);
    p.drawLine(width - 1, 4, width - 1, 12);
    p.drawLine(0, 24, width - 1, 24);
    p.drawLine(0, 20, 0, 28);
    p.drawLine(width - 1, 20, width - 1, 28);
}

void ReportStasionWay::drawPattern64(QPainter &p, int width)
{
    QPen gr(Qt::black, 1);
    p.setPen(gr);
    p.drawRect(0, 10, width - 1, 12);

    for (int i = 80; i < width - 1; i += 160) {
        if (i - 20 >= 0 && i + 20 < width) {
            p.drawLine(i - 20, 10, i, 4);
            p.drawLine(i + 20, 10, i, 4);
            p.drawLine(i - 20, 22, i, 28);
            p.drawLine(i + 20, 22, i, 28);
        }
    }
}

QPixmap ReportStasionWay::lengtPix(uint32_t id_type, double lng)
{
    int g = qCeil(lng) * 10;
    QPixmap fg(g, 32);
    fg.fill(Qt::transparent);
    QPainter p(&fg);
    p.setRenderHint(QPainter::Antialiasing);
    switch (id_type) {
    case 61:
        drawPattern61(p, g);
        break;
    case 62:
        drawPattern62(p, g);
        break;
    case 63:
        drawPattern63(p, g);
        break;
    case 64:
        drawPattern64(p, g);
        break;
    default:
        break;
    }
    p.end();
    return fg;
}

QPixmap ReportStasionWay::setSVGRender(const QString& svg)
{
    return Instrument::setSVGRender(svg);
}

bool ReportStasionWay::is_BorderWay(const ObjectWay *item, uint64_t id_min, uint64_t id_max)
{
    if (item->spr_object->lengt) {
        uint64_t id_beg = item->begin->operatorpoint->profile->id;
        uint64_t id_end = item->end->operatorpoint->profile->id;
        if (id_beg < id_min || id_beg > id_max || id_end < id_min || id_end > id_max)
            return false;
    } else {
        if (!item->operatorpoint || item->operatorpoint->profile->id < id_min || item->operatorpoint->profile->id > id_max)
            return false;
    }
    return true;
}

void ReportStasionWay::load_ObjectWay(const ObjectWay* item, uint64_t id_min, uint64_t id_max)
{
    if (!item || item->parent || !item->spr_object || item->spr_object->Sitts.isEmpty()) {
        return;
    }
    const SPR_Object* type = item->spr_object;
    //Стороооность
    //если сторонность труе... а указан положени 0 по центру то сносим объект на право ( типа по умолчанию)
    int8_t side = (item->spr_side->id != 0 && !type->dopsm) ? 0 : item->spr_side->id;

    double y = delta_y_[side];
    double x = item->spr_object->lengt ? item->begin->operatorpoint->profile->syscoor : item->operatorpoint->profile->syscoor;

    if (!is_BorderWay(item, id_min, id_max)) {
        return;
    }

    setQCPItemPixmap(item);
    QCPItemPixmap* oppt = situation_[item->id];

    oppt->setScaled(type->lengt, Qt::IgnoreAspectRatio);
    //Загрузка картинки
    QPixmap ty = type->lengt ? lengtPix(type->id, item->lengt) : setSVGRender(type->Sitts);
    //Разворот
    if (type->rotate && side == -1)
        oppt->setPixmap(Instrument::povort(ty, 180));   //если поворот допустим и левое положение то разворот
    else
        oppt->setPixmap(ty);
    //Позиционирование
    oppt->topLeft->setCoords(x, y);
    if (type->lengt) {
        y += (side == 0) ? 12 : 10;
        x = item->end->operatorpoint->profile->syscoor;//        x += item->lengt * 1000;
        oppt->bottomRight->setCoords(x, y);
    }
}

void ReportStasionWay::removeQCPItemPixmap(uint32_t key)
{
    auto it = situation_.find(key);
    if (it != situation_.end() && it->second && it->second->parentPlot()) {
        it->second->parentPlot()->removeItem(it->second);
        situation_.erase(it);
    }
}
