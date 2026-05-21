#pragma once
#ifndef GeneratorReport_H
#define GeneratorReport_H

#include <QObject>
#include <QCoreApplication>
#include "../TableFilemodel/tablemod.h"
#include "bdconnector.h"
#include <QXmlStreamReader>
#include <QSqlRecord>

class GeneratorReport : public QObject
{
    Q_OBJECT
public:
    explicit GeneratorReport(const DataFiles *current_file, QObject *parent = nullptr);

//    ~GeneratorReport();

private:

//    struct Atributes{
//        QString key;
//        QString value;

//        Atributes(const QString& k, const QString& v) : key(k), value(v) {}
//    };

    enum Type{
        Cell = 0,
        Row,
    };

    static const QString TreeZapDir();
    static const QString ReepZapDir();
    static const QString Report();

    const DataFiles* current_file_ = nullptr;
    std::unique_ptr<BDConnector> file_congress_;

    void Form_report();

    void Created_Start(QXmlStreamReader &XMLstr, QTextStream& outStream);
    void Created_end(const QString &name, QTextStream& outStream);
    void RecucleNode(QXmlStreamReader &XMLstr, QTextStream &outStream);
    void CopyChildNode(QXmlStreamReader &XMLstr, QTextStream& outStream);

    void Set_Header(QXmlStreamReader &XMLstr, QTextStream& outStream);
    void Comp_Cell(QXmlStreamReader &XMLstr, QTextStream& outStream);
    void Set_Cells(QXmlStreamReader &XMLstr, QTextStream& outStream);
    void Set_Rows(QXmlStreamReader &XMLstr, QTextStream& outStream);
    void Set_TableHeader(QXmlStreamReader &XMLstr, QTextStream& outStream);
    QString SetTypeHeader(int type);
    void Set_Cell(const QString& data, const QString& attributes_cell, QTextStream& outStream);
    QString Read_Attributes(QXmlStreamReader &XMLstr);
    std::unique_ptr<QFile> CreatedReportFile(QXmlStreamReader &XMLstr);
    void SQLQuery(const QString& query, const QString& attributes_rows, const QString& attributes_cell, QTextStream &outStream, Type type);
    void extract_sqlQuerie(QXmlStreamReader &XMLstr);


    QMap<QString, QString> sqlQueries_;
    QString attributes_row_;
    QString attributes_cell_;


};

#endif // GeneratorReport_H
