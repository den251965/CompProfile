#include "curves_contextmenu.h"

#include <QDebug>

Curves_contextmenu::Curves_contextmenu(QCPItemPixmap* item, QWidget *parent) : QMenu(parent)
{
    InputAction(item);
}

void Curves_contextmenu::showAtPos(const QPoint& pos)
{
    exec(pos);
}

void Curves_contextmenu::InputAction(QCPItemPixmap* item)
{
    if (item) {
        QAction* del_obj_action = new QAction("Удалить текущую кривую", this);
        connect(del_obj_action, &QAction::triggered, this, [this, item] () {
            emit Del_point(item);
        });
        addAction(del_obj_action);
    }
    QAction* del_allobj_action = new QAction("Удалить всю разметку кривых", this);
    connect(del_allobj_action, &QAction::triggered, this, &Curves_contextmenu::AllDeleteMarks);
    addAction(del_allobj_action);
}

void Curves_contextmenu::AllDeleteMarks()
{
    QDialog* Form = new QDialog();
    Form->setWindowModality(Qt::ApplicationModal);
    QGridLayout* pbox = new QGridLayout(Form);
    Form->setWindowTitle("Разметка");
    QLabel* text = new QLabel(Form);
    text->setText("Удалить всю разметку?");
    pbox->addWidget(text);

    QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Form);
    buttonBox->button(QDialogButtonBox::Ok)->setText("Да");
    buttonBox->button(QDialogButtonBox::Cancel)->setText("Отмена");
    pbox->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, Form, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, Form, &QDialog::reject);
    Form->setLayout(pbox);

    // Запускаем диалог
    if (Form->exec() == QDialog::Accepted) {
        delete Form;
        emit All_Del_points();
    } else {
        qDebug() << "Отменено";
        delete Form;
    }
}
