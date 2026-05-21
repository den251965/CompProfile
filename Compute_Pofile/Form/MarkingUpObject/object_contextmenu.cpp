#include "object_contextmenu.h"

#include <QDebug>

Object_contextmenu::Object_contextmenu(QCPAbstractItem* item, bool piketaje, DataProfile* dataprofile, QWidget *parent) : QMenu(parent), dataprofile_(dataprofile)
{
    InputAction(item, piketaje);
}

void Object_contextmenu::showAtPos(const QPoint& pos)
{
    exec(pos);
}

void Object_contextmenu::InputAction(QCPAbstractItem* item, bool piketaje)
{
    if (piketaje) {
        QAction* del_piketaje = new QAction("Удалить точку привязки пикетажа", this);
        connect(del_piketaje, &QAction::triggered, this, [&] () {
            emit Del_piketaje();
        });
        addAction(del_piketaje);
    }
    ObjectProcessing::TypeItem current = item->property("type").value<ObjectProcessing::TypeItem>();
    switch (current) {
    case ObjectProcessing::type_object:
    {
        QAction* del_obj_action = new QAction("Удалить выделенный объект", this);
        connect(del_obj_action, &QAction::triggered, this, [this, item] () {
            emit Del_object(item);
        });
        addAction(del_obj_action);

        QAction* creat_referencepoint_action = new QAction("Привязать опорную отметку профиля", this);
        connect(creat_referencepoint_action, &QAction::triggered, this, [this, item] () {
            SetReference(item);
        });
        addAction(creat_referencepoint_action);

        QAction* creat_piketaje_action = new QAction("Привязать точку отсчета пикетажа", this);
        connect(creat_piketaje_action, &QAction::triggered, this, [this, item] () {
            SetDialog(item, [this](QGridLayout* pbox, QCPAbstractItem* item, QDialog* parent) {
                SetPiketaje(pbox, item, parent);
            });
        });
        addAction(creat_piketaje_action);

        QAction* creat_border_action = new QAction("Привязать границу пути", this);
        connect(creat_border_action, &QAction::triggered, this, [this, item] () {
            SetDialog(item, [this](QGridLayout* pbox, QCPAbstractItem* item, QDialog* parent) {
                SetBorder(pbox, item, parent);
            });
        });
        addAction(creat_border_action);

        break;
    }
    case ObjectProcessing::type_apply_metka:
    {
        QAction* del_apple_oper_action = new QAction("Удалить произвольную отметку оператора", this);
        connect(del_apple_oper_action, &QAction::triggered, this, [this, item] () {
            emit Del_apply_point(item);
        });
        addAction(del_apple_oper_action);
        QAction* add_obj_action = new QAction("Ввести объект", this);
        connect(add_obj_action, &QAction::triggered, this, [this, item] () {
            SetDialog(item, [this](QGridLayout* pbox, QCPAbstractItem* item, QDialog* parent) {
                SetObjectWay(pbox, item, parent);
            });
        });
        addAction(add_obj_action);
        break;
    }
    case ObjectProcessing::type_operator_metka:
    {
        QAction* add_obj_action = new QAction("Ввести объект", this);
        connect(add_obj_action, &QAction::triggered, this, [this, item] () {
            SetDialog(item, [this](QGridLayout* pbox, QCPAbstractItem* item, QDialog* parent) {
                SetObjectWay(pbox, item, parent);
            });
        });
        addAction(add_obj_action);
        break;
    }
    case ObjectProcessing::type_referencepoint:
    {
        QAction* del_ref_action = new QAction("Удалить опорную отметку профиля", this);
        connect(del_ref_action, &QAction::triggered, this, [this, item] () {
            uint64_t id = item->property("id").value<uint64_t>();
            emit Del_reference_point(id);
        });
        addAction(del_ref_action);
        QAction* upd_ref_action = new QAction("Отредактировать опорную отметку профиля", this);
        connect(upd_ref_action , &QAction::triggered, this, [this, item] () {
            SetUpdReference(item);
        });
        addAction(upd_ref_action);
        break;
    }
    case ObjectProcessing::type_line:
    {
        QAction* del_border_action = new QAction("Удалить границу", this);
        connect(del_border_action, &QAction::triggered, this, [this, item] () {
            uint64_t id = item->property("id").value<uint8_t>();
            emit Del_border_point(id);
        });
        addAction(del_border_action);
        break;
    }
    }
}

void Object_contextmenu::SetDialog(QCPAbstractItem* item, std::function<void(QGridLayout*, QCPAbstractItem*, QDialog*)> operation)
{
    QDialog* piketajeForm = new QDialog();
    piketajeForm->setWindowModality(Qt::ApplicationModal);
    piketajeForm->setAttribute(Qt::WA_DeleteOnClose);
    QGridLayout* pbox = new QGridLayout(piketajeForm);
    operation(pbox, item, piketajeForm);
    piketajeForm->setLayout(pbox);
    piketajeForm->exec();
}

void Object_contextmenu::SetPiketaje(QGridLayout* pbox, QCPAbstractItem* item, QDialog* parent)
{
    if (parent && pbox) {
        parent->setWindowTitle("Введите Км и м");
        //лейбл километр
        QLabel* ln_km = new QLabel(parent);
        ln_km->setText("Км");
        pbox->addWidget(ln_km);
        //числовое значение км
        QLineEdit* km = new QLineEdit(parent);
        km->setValidator( new QIntValidator(-100, 99999, parent));
        km->setText("0");
        pbox->addWidget(km);
        //лейбл метр
        QLabel* ln_m = new QLabel(parent);
        ln_m->setText("м");
        pbox->addWidget(ln_m);
        //числовое значение м
        QLineEdit* m = new QLineEdit(parent);
        m->setValidator( new QIntValidator(0, 2000, parent));
        m->setText("0");
        pbox->addWidget(m);
        QDialogButtonBox * buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        //Подписи кнопок
        buttonBox->button(QDialogButtonBox::Ok)->setText("Ок");
        buttonBox->button(QDialogButtonBox::Cancel)->setText("Отмена");
        pbox->addWidget(buttonBox);
        connect(buttonBox, &QDialogButtonBox::accepted, this, [this, item, parent, km, m] () {
            uint64_t id = item->property("id").value<uint64_t>();
            emit Created_piketaje(id, km->text().toInt(), m->text().toInt());
            parent->accept();
        });
        connect(buttonBox, &QDialogButtonBox::rejected, parent, &QDialog::reject);
    }
}

double Object_contextmenu::SetDialogReference()
{
    QDialog* ReferenceForm = new QDialog();
    ReferenceForm->setWindowModality(Qt::ApplicationModal);
    QGridLayout* pbox = new QGridLayout(ReferenceForm);
    ReferenceForm->setWindowTitle("Введите опорную точку в см");
    QLabel* ln = new QLabel("Опорная точка профиля, см", ReferenceForm);
    pbox->addWidget(ln);

    QLineEdit* ref = new QLineEdit(ReferenceForm);
    ref->setValidator(new QIntValidator(-100000, 999990, ReferenceForm));
    ref->setText("0");
    pbox->addWidget(ref);

    QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, ReferenceForm);
    buttonBox->button(QDialogButtonBox::Ok)->setText("Ок");
    buttonBox->button(QDialogButtonBox::Cancel)->setText("Отмена");
    pbox->addWidget(buttonBox);

    // Подключаем кнопки к стандартным слотам диалога
    connect(buttonBox, &QDialogButtonBox::accepted, ReferenceForm, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, ReferenceForm, &QDialog::reject);

    ReferenceForm->setLayout(pbox);

    double result = std::numeric_limits<double>::lowest();
    connect(buttonBox, &QDialogButtonBox::accepted, ReferenceForm, [&result, ref]() {
        result = ref->text().toDouble() * 10;
    });


    // Запускаем диалог
    if (ReferenceForm->exec() == QDialog::Accepted) {
        delete ReferenceForm;
        return result;
    } else {
        qDebug() << "Отменено";
        delete ReferenceForm;
        return std::numeric_limits<double>::lowest();
    }
}


void Object_contextmenu::SetReference(QCPAbstractItem* item)
{
    double ref = SetDialogReference();
    if (ref != std::numeric_limits<double>::lowest()) {
        emit Created_referencepoint(item, ref);
    }
}

void Object_contextmenu::SetUpdReference(QCPAbstractItem* item)
{
    double ref = SetDialogReference();
    if (ref != std::numeric_limits<double>::lowest()) {
        emit Upd_reference_point(item, ref);
    }
}

void Object_contextmenu::SetObjectWay(QGridLayout* pbox, QCPAbstractItem* item, QDialog* parent)
{
    parent->setWindowTitle("Введите объект");

    QLabel *stit = new QLabel();
    stit->setText("Тип наносимого объекта");
    pbox->addWidget(stit);
    QComboBox* typ = new QComboBox(parent);
    int index = 0;
    for (const auto &item : dataprofile_->getSprObject())
    {
        typ->addItem(item.second.labl);
        typ->setItemData(index, item.first, Qt::UserRole);
        ++index;
    }
    pbox->addWidget(typ);

    QLabel *pd = new QLabel(parent);
    pd->setText("Название или номер");
    pbox->addWidget(pd);
    QLineEdit* name = new QLineEdit(parent);
    pbox->addWidget(name);

    QLabel* stor_pd = new QLabel(parent);
    stor_pd->setText("Расположение объекта(Сторонность");
    pbox->addWidget(stor_pd);
    QComboBox* stor = new QComboBox(parent);
    index = 0;
    for (const auto& item : dataprofile_->getSprSide())
    {
        stor->addItem(item.second.NAME);
        stor->setItemData(index, item.first, Qt::UserRole);
        ++index;
    }
    pbox->addWidget(stor);
    stor->setCurrentText(0);

    QLabel* pd_3 = new QLabel(parent);
    pd_3->setText("Длинна объекта, м");
    pbox->addWidget(pd_3);
    QLineEdit* len = new QLineEdit(parent);
    len->setValidator(new QIntValidator(0, 999990, parent));
    pbox->addWidget(len);

    QLabel* pd_1 = new QLabel(parent);
    pd_1->setText("Название начала объекта");
    pbox->addWidget(pd_1);
    QLineEdit* name_begin = new QLineEdit(parent);
    pbox->addWidget(name_begin);

    QLabel* pd_2 = new QLabel(parent);
    pd_2->setText("Название конца объекта");
    pbox->addWidget(pd_2);
    QLineEdit* name_end = new QLineEdit(parent);
    pbox->addWidget(name_end);

    connect(typ, static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, [this, name, pd_1, name_begin, pd_2, name_end, typ, pd_3, len, parent] (int index) {
        if (!name || !dataprofile_) {
            qWarning() << "Null pointer in lambda";
            return;
        }
        if (index < 0)
            return;
        const auto& sprObjects = dataprofile_->getSprObject();
        uint32_t id = typ->itemData(index).toUInt();
        auto it = sprObjects.find(id);
        if (it != sprObjects.end()) {
            name->setText(it->second.lengt ? it->second.labl : it->second.otm_labl);
            if (it->second.lengt) {
                pd_1->setVisible(true);
                name_begin->setVisible(true);
                pd_2->setVisible(true);
                name_end->setVisible(true);
                pd_3->setVisible(true);
                len->setVisible(true);
                name_begin->setText(it->second.otm_labl);
                name_end->setText(it->second.otm_labl_end);
            } else {
               pd_1->setVisible(false);
               name_begin->setVisible(false);
               pd_2->setVisible(false);
               name_end->setVisible(false);
               pd_3->setVisible(false);
               len->setVisible(false);
            }
            parent->adjustSize();
        } else {
            qWarning() << "Object with ID" << index << "not found in map";
            name->clear();
        }
    });
    if  (typ->count() > 1) {
        typ->setCurrentIndex(1);
    }

    QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, parent);
    buttonBox->button(QDialogButtonBox::Ok)->setText("Ок");
    buttonBox->button(QDialogButtonBox::Cancel)->setText("Отмена");
    pbox->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, [this, item, name, name_begin, name_end, typ, stor, len, parent] () {
        uint32_t spr_obj_way_id = typ->itemData(typ->currentIndex()).toUInt();
        uint8_t side_id = stor->itemData(stor->currentIndex()).toInt();
        const SPR_Object* spr_obj = dataprofile_->GetSPR_Object(spr_obj_way_id);
        if (spr_obj->lengt && len->text().toUInt() < dataprofile_->GetDopLength()) {
            QMessageBox::warning(this, "Ошибка ввода объекта", "Недопустимая длинна " + len->text() + " меньше чем " + QString::number(dataprofile_->GetDopLength()));
        } else {
            emit Create_objectway(item, name->text(), side_id, spr_obj_way_id, len->text().toInt(), name_begin->text(), name_end->text());
            parent->accept();
        }
    });
    connect(buttonBox, &QDialogButtonBox::rejected, parent, &QDialog::reject);
}

void Object_contextmenu::SetBorder(QGridLayout *pbox, QCPAbstractItem* item, QDialog *parent)
{
    QLabel* stor_pd = new QLabel(parent);
    stor_pd->setText("Выберите тип границы");
    pbox->addWidget(stor_pd);

    QComboBox* stor = new QComboBox(parent);
    int index = 0;
    for (const auto& item : dataprofile_->getSPRBorderWay())
    {
        if (dataprofile_->GetFilingin(item.first)) {
            stor->addItem(item.second.NAME);
            stor->setItemData(index, item.first, Qt::UserRole);
            ++index;
        }
    }
    pbox->addWidget(stor);
    stor->setCurrentText(0);

    QDialogButtonBox* buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, parent);
    buttonBox->button(QDialogButtonBox::Ok)->setText("Ок");
    buttonBox->button(QDialogButtonBox::Cancel)->setText("Отмена");
    pbox->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, [this, item, stor, parent] () {
            int type = stor->currentData(Qt::UserRole).toInt();
            uint64_t id_obj = item->property("id").value<uint64_t>();
            Created_border_point(type, id_obj);
            parent->accept();
        });

    connect(buttonBox, &QDialogButtonBox::rejected, parent, &QDialog::reject);
}

