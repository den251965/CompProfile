#ifndef CONTEXTMENU_H
#define CONTEXTMENU_H

#include <QMenu>
#include "../tablemod.h"
#include "../loadfiletable.h"

class ContextMenu : public QMenu
{
    Q_OBJECT
public:
    explicit ContextMenu(TableMod* model, const QModelIndex &index, QWidget *parent = nullptr);

    void showAtPos(const QPoint& pos);

signals:

    void Compute_Obgect(const QModelIndex& index);
    void Compute_Curves(const QModelIndex& index);
    void Compute_Profile(const QModelIndex& index);
    void Report_Obgect(const QModelIndex& index);
    void Report_Profile(const QModelIndex& index);     

private slots:

    void InputAction(const QModelIndex& index);
    void onAddFile();

private:

    TableMod* model_ = nullptr;
};

#endif // CONTEXTMENU_H
