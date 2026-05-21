#ifndef Profile_contextmenu_H
#define Profile_contextmenu_H

#include <QMenu>
#include <QWidget>
#include "profile_processing.h"

class Profile_contextmenu : public QMenu
{
    Q_OBJECT

public:

    explicit Profile_contextmenu(QCPItemPixmap *item, QWidget *parent = nullptr);

    void showAtPos(const QPoint& pos);

signals:

    void Del_point(QCPItemPixmap* item);
    void All_Del_points();

private slots:

    void InputAction(QCPItemPixmap *item);
    void AllDeleteMarks();


};

#endif // Profile_contextmenu_H
