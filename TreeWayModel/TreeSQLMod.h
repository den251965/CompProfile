#ifndef TREEMODELSQL_H
#define TREEMODELSQL_H

#include <QAbstractItemModel>
#include <QIcon>
#include <algorithm>
#include <QDateTime>
#include <QDebug>
#include <unordered_map>

///* Наше дерево путей
/// Получаемое из БД путем SQL *////
class LoadTree;
class BDConnector;

struct Data_way
{
    uint8_t siteid = 0;
    QString name_siteid = "";
    uint8_t typeway = 100;
    uint32_t upnom = 0;
    QString name_upnom = "";
    QString putnom = "";
    QString assetnum = "";
};
Q_DECLARE_METATYPE(Data_way)
Q_DECLARE_METATYPE(Data_way*)
Q_DECLARE_METATYPE(const Data_way*)

class TreeSQLModel : public QAbstractItemModel
{
    Q_OBJECT

public:

    explicit TreeSQLModel(QObject *parent = 0);
    ~TreeSQLModel();

    enum TYPEITEM {
        ROOT,
        SITEID,
        TYPE,
        UPNOM,
        WAY,
    };

    void setDB(BDConnector* database);
    void AddsItems(const QModelIndex &parent, std::vector <Data_way>& temp);//Вставка вектором
    void ResetModel();
    QModelIndex index(int row, int column, const QModelIndex &parent) const;
	QModelIndex parent(const QModelIndex &child) const;
    int rowCount(const QModelIndex &parent) const;
    int columnCount(const QModelIndex &parent) const;
    QVariant data(const QModelIndex &index, int role) const;
	QVariant headerData(int section, Qt::Orientation orientation, int role) const;
    bool hasChildren(const QModelIndex &parent) const;
    bool canFetchMore(const QModelIndex &parent) const;
    void fetchMore(const QModelIndex &parent);
    const Data_way* Get_Dats(const QModelIndex &index) const;
    TYPEITEM Get_Depth(const QModelIndex &index);
    QString Get_type(int i) const;

    QString Titul(const QModelIndex &index) const;
    QIcon Decor(const QModelIndex &index) const;

    enum Columns
    {
        RamificationColumn,
        NameColumn = RamificationColumn,
        ColumnCount
    };

private slots:

    void fetchRootDor();

private:

    struct NodeInfo;
    std::vector<NodeInfo> nodes_;

    int findRow(const NodeInfo* nodeInfo) const;
    static const QMap<TYPEITEM, QIcon> icon_;
    static std::unordered_map<int, QString> type;
    std::unique_ptr<LoadTree> loader_;

};

#endif // TREEMODELSQL_H
