#ifndef OBJECT_CONTEXTMENU_H
#define OBJECT_CONTEXTMENU_H

#include <QMenu>
#include <QWidget>
#include "object_processing.h"

class Object_contextmenu : public QMenu
{
    Q_OBJECT

public:

    explicit Object_contextmenu(QCPAbstractItem* item, bool piketaje, DataProfile* dataprofile, QWidget *parent = nullptr);

    void showAtPos(const QPoint& pos);

signals:

    void Del_piketaje();//Удалить привязку пикетажа
    //Клик объекта
    void Del_object(QCPAbstractItem* item);
    void Created_referencepoint(QCPAbstractItem* item, double reference);
    void Created_piketaje(uint64_t id, int km, int m);
    //Клик произвольная отметка
    void Del_apply_point(QCPAbstractItem* item);
    //Клик произвольная отметка и отметка оператора
    void Create_objectway(QCPAbstractItem* item, QString lable, uint8_t side_id, uint32_t spr_obj_way_id, uint64_t length, QString lable_begin, QString lable_end);
    //Клик опорная отметка профиля
    void Del_reference_point(uint64_t id);
    void Upd_reference_point(QCPAbstractItem* item, double reference);
    //Границы пути
    void Del_border_point(uint8_t id);
    void Created_border_point(uint8_t id_spr, uint64_t id_obj);


private slots:

    void InputAction(QCPAbstractItem* item, bool piketaje);
    void SetDialog(QCPAbstractItem* item, std::function<void(QGridLayout*, QCPAbstractItem*, QDialog*)> operation);
    double SetDialogReference();
    void SetPiketaje(QGridLayout* pbox, QCPAbstractItem* item, QDialog* parent);
    void SetReference(QCPAbstractItem *item);
    void SetUpdReference(QCPAbstractItem* item);
    void SetObjectWay(QGridLayout *pbox, QCPAbstractItem* item, QDialog *parent);
    void SetBorder(QGridLayout *pbox, QCPAbstractItem* item, QDialog *parent);

//    void retLn(int item, QDialog* parent);

private:

    DataProfile* dataprofile_ = nullptr;


};

#endif // OBJECT_CONTEXTMENU_H
