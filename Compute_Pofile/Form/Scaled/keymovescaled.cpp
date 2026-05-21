#include "keymovescaled.h"

double KeyMoveScaled::scaledKo_ = 0.1;

KeyMoveScaled::KeyMoveScaled(QCustomPlot* customplot) : gen_customplot_(customplot)
{}

void KeyMoveScaled::SetChildCustomplot(QCustomPlot* child_customplot)
{
    child_customplot_.push_back(child_customplot);
}

void KeyMoveScaled::ResizeChild()
{
    for (auto item : child_customplot_) {
        if (item && gen_customplot_) {
            item->xAxis->setRange(gen_customplot_->xAxis->range());
            item->replot();
        }
    }
}

inline int KeyMoveScaled::scaleFactor(double minVal, double maxVal) {
    return qRound(qFabs(maxVal - minVal) * scaledKo_);
}

void KeyMoveScaled::setRangetGraf_X(double xMin,double  xMax){
    gen_customplot_->xAxis->setRange(xMin, xMax);
    ResizeChild();
}

void KeyMoveScaled::setRangetGraf_Y(double yMin,double  yMax){
    gen_customplot_->yAxis->setRange(yMin, yMax);
}

void KeyMoveScaled::keyPressEvent(QKeyEvent *event)
{
    if (gen_customplot_->graphCount() < 1) {
        return;
    }
//    qDebug()<<event;
    QCPGraph* graph = gen_customplot_->graph(0); // получаем первый график
    QSharedPointer<QCPGraphDataContainer> pData = graph->data(); // получаем контейнер данных
    int key = event->key();
    int X_min = gen_customplot_->xAxis->range().lower;
    int X_max = gen_customplot_->xAxis->range().upper;
    int Y_min = gen_customplot_->yAxis->range().lower;
    int Y_max = gen_customplot_->yAxis->range().upper;
    //масштабы
    int deltaX = scaleFactor(X_min, X_max);
    int deltaY = scaleFactor(Y_min, Y_max);

    // Обработка движений и масштабирования
    switch(key) {
    // Увеличение по X
    case Qt::Key_Plus:
        setRangetGraf_X(X_min, X_max - deltaX);
        break;

    // Уменьшение по X
    case Qt::Key_Minus:
        setRangetGraf_X(X_min, X_max + deltaX);
        break;

    // Перемещение влево по X
    case Qt::Key_Left: {
       if (X_min - deltaX > pData.data()->at(0)->key - deltaX * 2)
           setRangetGraf_X(X_min - deltaX, X_max - deltaX);
        break;
    }
    // Перемещение вправо по X
     case Qt::Key_Right: {
        if (X_max + deltaX < pData.data()->at(pData->size() - 1)->key + deltaX * 2)
            setRangetGraf_X(X_min + deltaX, X_max + deltaX);
     break;
     }
    // Увеличение по Y
    case Qt::Key_Z:
    case 1071:
        setRangetGraf_Y(Y_min, Y_max + deltaY);
        break;

    // Уменьшение по Y
    case Qt::Key_X:
    case 1063:
        setRangetGraf_Y(Y_min, Y_max - deltaY);
        break;

    // Перемещение вверх по Y
    case Qt::Key_Up:
        setRangetGraf_Y(Y_min + deltaY, Y_max + deltaY);
        break;

    // Перемещение вниз по Y
    case Qt::Key_Down:
        setRangetGraf_Y(Y_min - deltaY, Y_max - deltaY);
        break;
    default:
        break;
    }
    gen_customplot_->replot();
}
