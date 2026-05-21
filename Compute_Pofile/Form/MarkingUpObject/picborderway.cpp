#include "picborderway.h"
#include "object_processing.h"


PicBorderWay::PicBorderWay(const BorderWay *border, QCustomPlot* customplot)
    : border_(border), parent_(customplot)
{
    Created();
}

void PicBorderWay::Created()
{
    if (IsValidData() && parent_) {
        Create_line();
        Create_lable();
        SetCoords();
    }
}

bool PicBorderWay::IsValidData()
{
    if (!border_ || !border_->parent || !border_->parent->operatorpoint || !border_->parent->operatorpoint->profile) {
        qWarning() << __func__ << "Граница не валидна";
        return false;
    }     
    return true;
}

PicBorderWay::~PicBorderWay()
{
    Clear();
}

void PicBorderWay::Clear()
{
    if (parent_) {
        if (line_) {
            parent_->removeItem(line_);
            line_ = nullptr;
        }
        if (label_) {
            parent_->removeItem(label_);
            label_ = nullptr;
        }
    }
}

QColor PicBorderWay::SetColor()
{
    if (border_ && border_->type) {
        switch (border_->type->id) {
        case 0:
        {
            return Qt::darkGreen;
        }
        case 1:
        {
            return Qt::darkCyan;
        }
        case 2:
        {
            return Qt::darkRed;
        }
        }
    }
    return Qt::black;
}

void PicBorderWay::Create_line()
{
    if (line_)
        parent_->removeItem(line_);
    line_ = new QCPItemLine(parent_);
    line_->setPen(SetColor());
    line_->start->setType(QCPItemPosition::ptPlotCoords);
    line_->end->setType(QCPItemPosition::ptPlotCoords);
    line_->setProperty("type", ObjectProcessing::type_line);
    line_->setProperty("id", border_->id);
}

void PicBorderWay::Create_lable()
{
    if (label_)
        parent_->removeItem(label_);
    label_ = new QCPItemText(parent_);
    label_->setColor(SetColor());
    label_->setText(border_->type->NAME);
    label_->setRotation(Instrument::angle);
    label_->setPositionAlignment(Qt::AlignLeft | Qt::AlignRight);
    label_->position->setType(QCPItemPosition::ptPlotCoords);
    label_->setProperty("type", ObjectProcessing::type_line);
    label_->setProperty("id", border_->id);
}

void PicBorderWay::SetCoords()
{
    if (IsValidData() && parent_ && label_ && line_) {
        const Profile* priv = border_->parent->operatorpoint->profile;
        double key = priv->plotIterator->key;
        line_->start->setCoords(key, parent_->yAxis->range().upper);
        line_->end->setCoords(key, parent_->yAxis->range().lower);
        label_->position->setCoords(key, parent_->yAxis->range().upper);
    }
}

void PicBorderWay::SetSelect(bool sel) {
    line_->setSelected(sel);
    label_->setSelected(sel);
}
