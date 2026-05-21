#ifndef OBJECTCURVE_H
#define OBJECTCURVE_H

#include "qcustomplot.h"
#include "../FileData/dataprofile.h"

////Кривая

class ObjectCurve
{
public:

    enum Type {
        CURVE =0,
        UROVEN,
    };

    ObjectCurve(const Curve* curve, Type type, QCustomPlot* customplot);
    ~ObjectCurve();

    // Запрещаем копирование
    ObjectCurve(const ObjectCurve&) = delete;
    ObjectCurve& operator=(const ObjectCurve&) = delete;

    // Разрешаем перемещение
    ObjectCurve(ObjectCurve&&) = default;
    ObjectCurve& operator=(ObjectCurve&&) = default;

    void Created();
    void Clear();
    void SetSelected(bool sel = false);

private:

    bool isItemValid(QCPAbstractItem* item) const;
    bool isPlottableValid(QCPAbstractPlottable* plottable) const;
    void Created_CurvePoint(const std::set<CurvePoint> &data);
    void CreatedMetkCurve(const CurvePoint* point);
    void CreatedQCPCurve();
    void Updated_CoordCurve();

    static const QString metka_;
    QPixmap sel_metka_;
    QPixmap unc_metka_;
    QPixmap mov_metka_;

    Type type_;
    const Curve* curve_ = nullptr;
    QCustomPlot* parent_ = nullptr;
    QCPCurve* curve_pic_ = nullptr;//Кривая
    std::map<uint64_t, QCPItemPixmap*> metks_; //Метки разметки
};


#endif // OBJECTCURVE_H
