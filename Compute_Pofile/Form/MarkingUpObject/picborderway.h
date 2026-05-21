#ifndef PICBORDERWAY_H
#define PICBORDERWAY_H

#include "qcustomplot.h"
#include "../FileData/dataprofile.h"
#include "../instrument.h"

///////
/// \brief The PicBorderWay class
///\
///

class PicBorderWay
{
public:

    PicBorderWay() = default;
    PicBorderWay(const BorderWay* border, QCustomPlot* customplot);
    ~PicBorderWay();

    // Запрещаем копирование
    PicBorderWay(const PicBorderWay&) = delete;
    PicBorderWay& operator=(const PicBorderWay&) = delete;

    // Разрешаем перемещение
    PicBorderWay(PicBorderWay&&) = default;
    PicBorderWay& operator=(PicBorderWay&&) = default;

    void SetCoords();
    void Clear();
    void SetSelect(bool sel = false);

private:

    const BorderWay* border_ = nullptr;
    QCustomPlot* parent_ = nullptr;
    QPointer<QCPItemLine> line_ = nullptr;//Граница
    QPointer<QCPItemText> label_ = nullptr;//надпись к объекту

    void Created();
    bool IsValidData();
    QColor SetColor();
    void Create_line();
    void Create_lable();

};

#endif // PICBORDERWAY_H
