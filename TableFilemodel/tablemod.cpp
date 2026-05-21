#include "tablemod.h"
#include "loadfiletable.h"

TableMod::TableMod(QObject *parent) :
    QAbstractTableModel(parent),
    loader_(std::make_unique<LoadFileTable>(this))
{
    connect(loader_.get(), &LoadFileTable::adds_items, this, &TableMod::AddsItems);
    connect(loader_.get(), &LoadFileTable::delete_item, this, &TableMod::DeleteItem);
    connect(loader_.get(), &LoadFileTable::adds_all, this, &TableMod::LoadAllItems);
}

TableMod::~TableMod()
{}

void TableMod::setDB(BDConnector* database) {
    loader_->setDB(database);
    loader_->LoadAllItems();
}

LoadFileTable* TableMod::Get_Loader() {
    return loader_.get();
}

int TableMod::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return files_.size();
}

int TableMod::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return COLUMN_COUNT;
}

QVariant TableMod::data(const QModelIndex &index, int role) const
{
    int row = index.row();
    const DataFiles& item = files_[row];
    Column column = static_cast<Column>(index.column());
    switch (role)
    {
    case Qt::DisplayRole:
    {
        switch (column)
        {
        case NAME:
        {
            return item.name;
        }
        case DATE:
        {
            return item.datetime.date();
        }
        case KM_BEGIN:
        {
            return item.Km_begin;
        }
        case M_BEGIN:
        {
            return item.m_begin;
        }
        case KM_END:
        {
            return item.Km_end;
        }
        case M_END:
        {
            return item.m_end;
        }
        default:
            break;
        }
    }
    case Qt::TextAlignmentRole :
        return Qt::AlignCenter;
    case Qt::UserRole:
    {
        const DataFiles* item = Get_Data(index);
        return QVariant::fromValue(item);
    }
    }
    return QVariant();
}

const DataFiles* TableMod::Get_Data(const QModelIndex &index) const {
    return !index.isValid() ? nullptr : &files_[index.row()];
}

QVariant TableMod::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();
    if (orientation == Qt::Horizontal)
    {
        Column column = static_cast<Column>(section);
        switch (column)
        {
        case NAME:
        {
            return QVariant(QString::fromUtf8("Поездка"));
        }
        case DATE:
        {
            return QVariant(QString::fromUtf8("Дата"));
        }
        case KM_BEGIN:
        {
            return QVariant(QString::fromUtf8("Начало КМ"));
        }
        case M_BEGIN:
        {
            return QVariant(QString::fromUtf8("Начало М"));
        }
        case KM_END:
        {
            return QVariant(QString::fromUtf8("Конец КМ"));
        }
        case M_END:
        {
            return QVariant(QString::fromUtf8("Конец М"));
        }
        default:
            break;
        }
    }
    return QVariant();
}

void TableMod::Clearing()
{
    beginResetModel();
    endResetModel();
}

void TableMod::AddsItems(DataFiles& add_item)
{
    beginInsertRows(QModelIndex(), files_.size(), files_.size());
    files_.push_back(std::move(add_item));
    endInsertRows();
}

void TableMod::DeleteItem(const QModelIndex &index)
{
    if (!index.isValid()) {
            return;
    }
    int row = index.row();
    beginRemoveRows(QModelIndex(), row, row);
    auto it = files_.begin();
    std::advance(it, row);
    files_.erase(it);
    endRemoveRows();
}

void TableMod::LoadAllItems(std::vector<DataFiles> &temp)
{
    if (temp.empty()) {
        return;
    }
    int currentSize = files_.size();
    int newSize = currentSize + temp.size();
    beginInsertRows(QModelIndex(), currentSize, newSize - 1);
    for (auto& item : temp)
    {
        files_.push_back(std::move(item));
    }
    endInsertRows();
}

bool TableMod::updateRowFields(size_t row, DataFiles newData)
{
    if (row >= files_.size())
        return false;

    DataFiles &item = files_[row];
    item = std::move(newData);

    for (int col = 0; col < COLUMN_COUNT; ++col) {
        QModelIndex idx = createIndex(row, col);
        emit dataChanged(idx, idx, {Qt::EditRole, Qt::DisplayRole});
    }

    return true;
}
