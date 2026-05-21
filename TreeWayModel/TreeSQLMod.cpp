#include "TreeSQLMod.h"
#include "loadtree.h"

//Тип пути
std::unordered_map<int, QString> TreeSQLModel::type
{
    { 0 , "Главные" },// 0 - Главный
    { 1 , "Прочие"  },// 1 - Прочий
};

QString TreeSQLModel::Get_type(int i) const
{
    auto it = type.find(i);
    if (it != type.end())
        return it->second;
    else
        return "";
}

//Финальные картинки в зависимости от типа объектов
const QMap<TreeSQLModel::TYPEITEM, QIcon> TreeSQLModel::icon_
{
    { TreeSQLModel::ROOT,  {QIcon(":tree/treeimg/dor.svg")}},
    { TreeSQLModel::SITEID,  {QIcon(":tree/treeimg/vetka.svg") }},
    { TreeSQLModel::TYPE,  {QIcon(":tree/treeimg/vetka.svg") }},
    { TreeSQLModel::UPNOM,  {QIcon(":tree/treeimg/vetka.svg") }},
    { TreeSQLModel::WAY ,  {QIcon(":tree/treeimg/put.svg") }},
};

TreeSQLModel::TreeSQLModel(QObject *parent) :
    QAbstractItemModel(parent),
    loader_(std::make_unique<LoadTree>(this))
{    
    fetchRootDor();//Корневые узлы
    connect( loader_.get(), &LoadTree::adds_items, this, &TreeSQLModel::AddsItems);
}

void TreeSQLModel::setDB(BDConnector* database) {
    loader_->setDB(database);
}

struct TreeSQLModel::NodeInfo
{
    NodeInfo(TYPEITEM type = ROOT, Data_way data = Data_way(), NodeInfo* parent = nullptr):
        type(type),
        data(std::move(data)),
        parent(parent),
		mapped(false)
    {}

    TYPEITEM type;
    Data_way data;
    std::vector <NodeInfo> children;
    NodeInfo* parent = nullptr;
    bool mapped = false;
};

TreeSQLModel::~TreeSQLModel()
{}

void TreeSQLModel::ResetModel() {
    beginResetModel();
    nodes_.clear();
    fetchRootDor();
    endResetModel();
}

QModelIndex TreeSQLModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();
    if (!parent.isValid())
        return createIndex(row, column, const_cast<NodeInfo*>(&nodes_[row]));
    NodeInfo* parentInfo = static_cast<NodeInfo*>(parent.internalPointer());
    return createIndex(row, column, &parentInfo->children[row]);
}

QModelIndex TreeSQLModel::parent(const QModelIndex &child) const
{
    if (!child.isValid())
        return QModelIndex();
    NodeInfo* childInfo = static_cast<NodeInfo*>(child.internalPointer());
    NodeInfo* parentInfo = childInfo->parent;
    if (!parentInfo)
        return QModelIndex();
    if (parentInfo->parent) {
        const std::vector<NodeInfo>& siblings = parentInfo->parent->children;
        for (size_t i = 0; i < siblings.size(); ++i) {
            if (&siblings[i] == parentInfo)
                return createIndex(i, 0, parentInfo);
        }
    } else {
        for (size_t i = 0; i < nodes_.size(); ++i) {
            if (&nodes_[i] == parentInfo)
                return createIndex(i, 0, parentInfo);
        }
    }
    return QModelIndex();
}

int TreeSQLModel::findRow(const NodeInfo *nodeInfo) const
{
    if (!nodeInfo->parent) {
        // Корневой узел
        for (size_t i = 0; i < nodes_.size(); ++i) {
            if (&nodes_[i] == nodeInfo)
                return i;
        }
    } else {
        // Дочерний узел
        const std::vector<NodeInfo>& siblings = nodeInfo->parent->children;
        for (size_t i = 0; i < siblings.size(); ++i) {
            if (&siblings[i] == nodeInfo)
                return i;
        }
    }
    return -1;
}

int TreeSQLModel::rowCount(const QModelIndex &parent) const
{
    if (!parent.isValid())
        return nodes_.size();
    const NodeInfo* parentInfo = static_cast<const NodeInfo*>(parent.internalPointer());
    return parentInfo->children.size();
}

int TreeSQLModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return ColumnCount;
}

//Получение данных
QVariant TreeSQLModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();    
    switch (index.column())
    {
    case NameColumn:
        switch (role)
        {
        case Qt::DisplayRole:
            return Titul(index);
        case Qt::DecorationRole:
            return Decor(index);
        case Qt::UserRole: {
            const Data_way* item = Get_Dats(index);
            return QVariant::fromValue(item);

            const NodeInfo* nodeInfo = static_cast<NodeInfo*>(index.internalPointer());
            return QVariant::fromValue(&nodeInfo->data);
        }
        default:
            return QVariant();
        }
    }
	return QVariant();
}

QString TreeSQLModel::Titul(const QModelIndex &index) const
{
    const NodeInfo* nodeInfo = static_cast<NodeInfo*>(index.internalPointer());
    const Data_way& t = nodeInfo->data;
    switch (nodeInfo->type)
    {
    case ROOT:
        return "Все";
    case SITEID://Дороги
        return "Дорога : " + QString::number(t.siteid)+" : " + t.name_siteid;
    case TYPE://Тип пути(главные и прочие)
        return Get_type(t.typeway);
    case UPNOM://Направления
        return QString::number(t.upnom) + " : " + t.name_upnom;
    case WAY://Сами пути
        return "Путь: " + t.putnom;
    default:
        return "";
    }
    return "";
}

QIcon TreeSQLModel::Decor(const QModelIndex &index) const
{
    const NodeInfo* nodeInfo = static_cast<NodeInfo*>(index.internalPointer());
    auto temp = icon_.find(nodeInfo->type);
    return temp != icon_.end() ? temp.value() : QIcon();
}

const Data_way* TreeSQLModel::Get_Dats(const QModelIndex &index) const
{
    if (!index.isValid())
        return nullptr;
    const NodeInfo* indexInfo = static_cast<NodeInfo*>(index.internalPointer());
    return &indexInfo->data;
}

TreeSQLModel::TYPEITEM TreeSQLModel::Get_Depth(const QModelIndex &index) {
    if (!index.isValid())
        return ROOT;
    const NodeInfo* indexInfo = static_cast<NodeInfo*>(index.internalPointer());
    return indexInfo->type;
}

//Подписи столбцов
QVariant TreeSQLModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    const QStringList headers = {"Пути"};
    if (orientation == Qt::Horizontal && role == Qt::DisplayRole && section < headers.size())
        return headers[section];
    return QVariant();
}

bool TreeSQLModel::canFetchMore(const QModelIndex &parent) const
{
    if (!parent.isValid())
            return false;
    const NodeInfo* parentInfo = static_cast<const NodeInfo*>(parent.internalPointer());
    return !parentInfo->mapped;
}

void TreeSQLModel::fetchMore(const QModelIndex &parent)
{
    if (!parent.isValid())
        return;
    NodeInfo* parentInfo = static_cast<NodeInfo*>(parent.internalPointer());
    if (parentInfo->mapped)
        return;
    if (parentInfo->type != WAY) {
        loader_->Load(parent, parentInfo->data, parentInfo->type);
    }
}

void TreeSQLModel::AddsItems(const QModelIndex &parent, std::vector <Data_way>& temp)
{
    NodeInfo* parentInfo = static_cast< NodeInfo*>(parent.internalPointer());
    beginInsertRows(parent, 0, temp.size() - 1);
    parentInfo->children.reserve(temp.size());
    TYPEITEM children_item = static_cast<TYPEITEM>(static_cast<int>(parentInfo->type) + 1);
    for (auto& item : temp) {
        parentInfo->children.emplace_back(children_item, std::move(item), parentInfo);
    }
    parentInfo->mapped = true;
    endInsertRows();
}

bool TreeSQLModel::hasChildren(const QModelIndex &parent) const
{
    if (parent.isValid())
    {
        const NodeInfo* parentInfo = static_cast<const NodeInfo*>(parent.internalPointer());
        if (parentInfo->type == WAY)
            return false;
        if (!parentInfo->mapped)
            return true;
    }
    return QAbstractItemModel::hasChildren(parent);
}

void TreeSQLModel::fetchRootDor()
{
    nodes_.push_back(NodeInfo());
}
