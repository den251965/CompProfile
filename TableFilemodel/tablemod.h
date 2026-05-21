#ifndef TABLEMOD_H
#define TABLEMOD_H

#include <QAbstractTableModel>
#include <QDateTime>
#include <algorithm>
#include <deque>
#include <memory>

class LoadFileTable;
class BDConnector;

struct DataFiles {
    uint64_t id;
    QString name;
    QString directory;
    uint8_t siteid;
    uint8_t typeway;
    uint32_t upnom;
    QString putnom;
    QDateTime datetime;
    int32_t Km_begin;
    int16_t m_begin;
    int32_t Km_end;
    int16_t m_end;
};
Q_DECLARE_METATYPE(DataFiles)
Q_DECLARE_METATYPE(DataFiles*)
Q_DECLARE_METATYPE(const DataFiles*)

class TableMod : public QAbstractTableModel
{
    Q_OBJECT

public:

    explicit TableMod(QObject *parent = 0);
    ~TableMod();

    enum Column {
        NAME,
        DATE,
        KM_BEGIN,
        M_BEGIN,
        KM_END,
        M_END,
        COLUMN_COUNT
    };

    void setDB(BDConnector* database);
    void Clearing();
    int rowCount(const QModelIndex &parent) const;
    int columnCount(const QModelIndex &parent) const;
    QVariant data(const QModelIndex &index, int role) const;
    QVariant headerData(int section, Qt::Orientation orientation, int role) const;
    const DataFiles* Get_Data(const QModelIndex &index) const;
    void AddsItems(DataFiles& add_item);
    void DeleteItem(const QModelIndex &index);
    LoadFileTable* Get_Loader();
    void LoadAllItems(std::vector<DataFiles>& temp);
    bool updateRowFields(size_t row, DataFiles newData);

private:

   std::deque<DataFiles> files_;
   std::unique_ptr<LoadFileTable> loader_;

};

#endif // TABLEMOD_H
