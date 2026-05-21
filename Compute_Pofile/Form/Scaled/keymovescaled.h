#ifndef KEYMOVESCALED_H
#define KEYMOVESCALED_H

#include "qcustomplot.h"


/* Масштаб и перемещение клавиатурой */

class KeyMoveScaled
{
public:

    KeyMoveScaled(QCustomPlot* customplot);

    void SetChildCustomplot(QCustomPlot* child_customplot);
    void setRangetGraf_X(double xMin,double  xMax); // Границы по X
    void setRangetGraf_Y(double yMin, double  yMax); // Границы по Y
    void keyPressEvent(QKeyEvent *event); // нажатие клавиш, для зумирования

private slots:

    int scaleFactor(double minVal, double maxVal);// Вспомогательная функция для вычисления масштабного коэффициента
    void ResizeChild();

private:

    QCustomPlot* gen_customplot_ = nullptr; // Главный кастомплот
    std::vector<QCustomPlot*> child_customplot_; // дочерние зависят от главного
    static double scaledKo_;

};

#endif // KEYMOVESCALED_H
