#include "objectcurve.h"

const QString ObjectCurve::metka_
{
    "<svg width=\"16\" height=\"32\" viewBox=\"0 0 16 32\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<line x1=\"8\" y1=\"32\" x2=\"8\" y2=\"16\" stroke=\"%1\" stroke-width=\"1\"/>"
    "<polygon points=\"8,16 0,0 16,0\" fill=\"%1\"/>"
    "</svg>"
};

ObjectCurve::ObjectCurve(const Curve* curve, Type type, QCustomPlot* customplot) :
    type_(type), curve_(curve), parent_(customplot)
{
    if (!parent_ || !curve_)
        return;
    sel_metka_ = Instrument::setSVGRender(metka_.arg("red"));
    unc_metka_ = Instrument::setSVGRender(metka_.arg("green"));
    mov_metka_ = Instrument::setSVGRender(metka_.arg("darkBlue"));
    Created();
}

ObjectCurve::~ObjectCurve()
{
    Clear();
}

bool ObjectCurve::isItemValid(QCPAbstractItem* item) const
{
    if (!parent_ || !item)
        return false;

    for (int i = 0; i < parent_->itemCount(); ++i) {
        if (parent_->item(i) == item) {
            return true;
        }
    }
    return false;
}

bool ObjectCurve::isPlottableValid(QCPAbstractPlottable* plottable) const
{
    if (!parent_ || !plottable)
        return false;

    for (int i = 0; i < parent_->plottableCount(); ++i) {
        if (parent_->plottable(i) == plottable) {
            return true;
        }
    }
    return false;
}

void ObjectCurve::Clear()
{
     if (!parent_)
         return;
     if (curve_pic_) {
         if (isPlottableValid(curve_pic_))
             parent_->removePlottable(curve_pic_);
         curve_pic_ = nullptr;
     }
     for (auto& i : metks_) {
         if (i.second && isItemValid(i.second))
             parent_->removeItem(i.second);
     }
     metks_.clear();
}

void ObjectCurve::Created()
{
    if (curve_) {
        switch (type_) {
        case CURVE: {
            Created_CurvePoint(curve_->planpoints);
            break;
        }
        case UROVEN: {
            Created_CurvePoint(curve_->urovenpoints);
            break;
        }
        }
    }
}

void ObjectCurve::Created_CurvePoint(const std::set<CurvePoint>& data)
{
    for (const auto& point : data) {
        CreatedMetkCurve(&point);
    }
    CreatedQCPCurve();
}

void ObjectCurve::CreatedMetkCurve(const CurvePoint* point)
{
    auto& pic = metks_[point->id] = new QCPItemPixmap(parent_);
    pic->setProperty("id", point->id);
    pic->setPixmap(unc_metka_);
    pic->setScaled(false, Qt::IgnoreAspectRatio);
    pic->setSelectable(true);
    pic->setSelectedPen(QPen(Qt::NoPen));
    pic->topLeft->setType(QCPItemPosition::ptPlotCoords);
    pic->topLeft->setCoords(point->profile->syscoor, point->val);
}

void ObjectCurve::CreatedQCPCurve()
{
    if (metks_.empty())
        return;
    if (curve_pic_)
        curve_pic_->data()->clear();
    else {
        curve_pic_ = new QCPCurve(parent_->xAxis, parent_->yAxis);
        curve_pic_->setPen(QPen(Qt::green, 2));
        curve_pic_->setBrush(QColor(0, 0, 255, 100));
        curve_pic_->removeFromLegend();
    }
    Updated_CoordCurve();
}

void ObjectCurve::Updated_CoordCurve()
{
    for (auto& i : metks_) {
       curve_pic_->addData(i.second->topLeft->key(), i.second->topLeft->value());
    }
    const auto& firstMetka = metks_.begin()->second;
    curve_pic_->addData(firstMetka->topLeft->key(), firstMetka->topLeft->value());
}

void ObjectCurve::SetSelected(bool sel)
{

}

