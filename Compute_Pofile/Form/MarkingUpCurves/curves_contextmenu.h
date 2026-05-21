#ifndef Curves_contextmenu_H
#define Curves_contextmenu_H

#include <QMenu>
#include <QWidget>
#include "curves_processing.h"

class Curves_contextmenu : public QMenu
{
    Q_OBJECT

public:

    explicit Curves_contextmenu(QCPItemPixmap *item, QWidget *parent = nullptr);

    void showAtPos(const QPoint& pos);

signals:

    void Del_point(QCPItemPixmap* item);
    void All_Del_points();

private slots:

    void InputAction(QCPItemPixmap *item);
    void AllDeleteMarks();


};

#endif // Curves_contextmenu_H
