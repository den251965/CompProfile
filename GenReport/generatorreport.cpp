#include "generatorreport.h"

const QString GeneratorReport::TreeZapDir()
{
    return QCoreApplication::applicationDirPath() + "/TemplReports/";
};

const QString GeneratorReport::ReepZapDir()
{
    return QCoreApplication::applicationDirPath() + "/report/";
};

const QString GeneratorReport::Report()
{
    QString file = "ved_profile_object_way.xml";
    return TreeZapDir() + file;
};

GeneratorReport::GeneratorReport(const DataFiles* current_file, QObject *parent) : QObject(parent), current_file_(current_file)
{
    if (current_file_) {
        QString filepach =  QString("%1%2.ovs").arg(current_file_->directory).arg(current_file_->name);
        file_congress_ = std::make_unique<BDConnector>(1, "localhost", filepach, BDConnector::LANG_OPT::ALL, this);
        Form_report();
    }
}

void GeneratorReport::Created_Start(QXmlStreamReader &XMLstr, QTextStream& outStream)
{
    outStream << "<" << XMLstr.name().toString();
    for (const auto& attr : XMLstr.attributes()) {
        outStream << " " << attr.name().toString()
                  << "=\"" << attr.value().toString() << "\"";
    }
    outStream << ">" << "\n";
}

void GeneratorReport::Created_end(const QString &name, QTextStream& outStream)
{
    outStream << "</" << name << ">" << "\n";
}

void GeneratorReport::CopyChildNode(QXmlStreamReader &XMLstr, QTextStream& outStream)
{
    QString name = XMLstr.name().toString();
    Created_Start(XMLstr, outStream);
    while (!(XMLstr.isEndElement() && XMLstr.name() == name)) {
        XMLstr.readNext();
        if (XMLstr.isStartElement()) {
            CopyChildNode(XMLstr, outStream);
        }
        else if (XMLstr.isCharacters()) {
            if  (XMLstr.text().toString() != "\n")
                outStream << XMLstr.text().toString();
        }
        else if (XMLstr.isComment()) {
            outStream << "<!--" << XMLstr.text().toString() << "-->";
        }
    }

    Created_end(name, outStream);
}

void GeneratorReport::Set_Header(QXmlStreamReader &XMLstr, QTextStream& outStream)
{
    QString name = XMLstr.name().toString();
    Created_Start(XMLstr, outStream);

    QString content;

        while (!(XMLstr.isEndElement() && XMLstr.name() == name)) {
            QXmlStreamReader::TokenType token = XMLstr.readNext();
            if (token == QXmlStreamReader::Characters) {
                content += XMLstr.text().toString();
            }
            else if (token == QXmlStreamReader::StartElement && XMLstr.name() == "br") {
                content += "<br>";
                XMLstr.readNext();
                if (XMLstr.tokenType() == QXmlStreamReader::Characters) {
                    QString afterBr = XMLstr.text().toString();
                    if (!afterBr.trimmed().isEmpty()) {
                        content += afterBr.arg(SetTypeHeader(current_file_->typeway))
                                         .arg(current_file_->upnom)
                                         .arg(current_file_->putnom);
                    }
                    XMLstr.readNext();
                }
            }
        }
        outStream << content;

    Created_end(name, outStream);
}

void GeneratorReport::Set_TableHeader(QXmlStreamReader &XMLstr, QTextStream& outStream)
{
    QString templ_row_b = "<tr%1>", templ_row_e = "</tr>";
    outStream << templ_row_b.arg(attributes_row_) << "\n";
    QString thText = XMLstr.readElementText();
    outStream << "<th>" << thText << "</th>" << "\n";
    while (!(XMLstr.isEndElement() && XMLstr.name() == "tr")) {
        XMLstr.readNext();
        if (XMLstr.isStartElement()) {
            QString thText = XMLstr.readElementText();
            outStream << "<th>" << thText << "</th>" << "\n";
        }
    }
    outStream << templ_row_e << "\n";
}

void GeneratorReport::Comp_Cell(QXmlStreamReader &XMLstr, QTextStream& outStream)
{
    attributes_cell_ = Read_Attributes(XMLstr);
    QString tdText = XMLstr.readElementText();
    auto it = sqlQueries_.find(tdText);
    if (it != sqlQueries_.end()) {
        SQLQuery(it.value(), attributes_row_, attributes_cell_, outStream, Cell);
    } else {
        Set_Cell(tdText, attributes_cell_, outStream);
    }
}

void GeneratorReport::Set_Cells(QXmlStreamReader &XMLstr, QTextStream& outStream)
{
    QString templ_row_b = "<tr%1>", templ_row_e = "</tr>";
    outStream << templ_row_b.arg(attributes_row_) << "\n";

    Comp_Cell(XMLstr, outStream);

    while (!(XMLstr.isEndElement() && XMLstr.name() == "tr")) {
        XMLstr.readNext();
        if (XMLstr.isStartElement()) {
            Comp_Cell(XMLstr, outStream);
        }
    }
    outStream << templ_row_e << "\n";
}

void GeneratorReport::Set_Rows(QXmlStreamReader &XMLstr, QTextStream& outStream)
{
    QString trText = XMLstr.text().toString();
    if (!trText.trimmed().isEmpty()) {
        auto it = sqlQueries_.find(trText);
        if (it != sqlQueries_.end()) {
            SQLQuery(it.value(), attributes_row_, attributes_cell_, outStream, Row);
        } else {
            //Пропускаем, если не запрос
        }
    }
}

void GeneratorReport::RecucleNode(QXmlStreamReader &XMLstr, QTextStream& outStream)
{
    QString name = XMLstr.name().toString();
    Created_Start(XMLstr, outStream);

    while (!XMLstr.atEnd()) {
        QXmlStreamReader::TokenType token = XMLstr.readNext();
        if (token == QXmlStreamReader::StartElement) {

            if (XMLstr.name() =="head") {
                CopyChildNode(XMLstr, outStream);
            }

            if (XMLstr.name() == "STYLE") {
                CopyChildNode(XMLstr, outStream);
            }

            if (XMLstr.name() =="body") {
                    RecucleNode(XMLstr, outStream);
            }

            if (XMLstr.name() =="h3") {
                Set_Header(XMLstr, outStream);
            }

            if (XMLstr.name() =="table") {
                RecucleNode(XMLstr, outStream);
            }

            if (XMLstr.name() =="tr") {
                attributes_cell_.clear();
                attributes_row_ = Read_Attributes(XMLstr);

                while (!(XMLstr.isEndElement() && XMLstr.name() == "tr")) {
                    XMLstr.readNext();

                    if (XMLstr.isStartElement() && XMLstr.name() == "th") {
                        Set_TableHeader(XMLstr, outStream);
                    }

                    if (XMLstr.isStartElement() && XMLstr.name() == "td") {
                        Set_Cells(XMLstr, outStream);
                    }

                    if (XMLstr.tokenType() == QXmlStreamReader::Characters) {
                        Set_Rows(XMLstr, outStream);
                    }
                }
            }

        }
    }
    Created_end(name, outStream);
}


void GeneratorReport::Form_report()
{
    QString reportPath = Report();
    QFile file(reportPath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Не удалось открыть файл:" << reportPath;
        return;
    }

    QXmlStreamReader XMLstr(&file);
    std::unique_ptr<QFile> filereport;
    QTextStream outStream;

    sqlQueries_.clear();
    attributes_row_.clear();
    attributes_cell_.clear();

    while(!XMLstr.atEnd())
    {
        QXmlStreamReader::TokenType token = XMLstr.readNext();
        if (token == QXmlStreamReader::StartElement)
        {
            if (XMLstr.name() == "report") {
                continue;
            } else if (XMLstr.name() == "out_file") {
                filereport = CreatedReportFile(XMLstr);
                if (!filereport) {
                    return;
                }
                outStream.setDevice(filereport.get());
                outStream.setCodec("utf-8");
            } else if (XMLstr.name() == "sql") {
                extract_sqlQuerie(XMLstr);
            } else if (XMLstr.name() == "html") {
                RecucleNode(XMLstr, outStream);
            }
        }
    }
}

QString GeneratorReport::SetTypeHeader(int type)
{
   return type == 0 ? "Направления " : "Станция ";
}

QString GeneratorReport::Read_Attributes(QXmlStreamReader& XMLstr)
{
    QString temp ="";
    for (const auto& attr : XMLstr.attributes()) {
        temp += " " + attr.name().toString() + "=" + attr.value().toString();
    }
    return temp;
}

void GeneratorReport::Set_Cell(const QString& data, const QString& attributes_cell, QTextStream& outStream)
{
    static QString templ_cell = "<td%1>%2</td>\n";
    outStream << templ_cell.arg(attributes_cell).arg(data);
}

void GeneratorReport::SQLQuery(const QString& query, const QString& attributes_rows, const QString& attributes_cell,
                               QTextStream& outStream, Type type)
{
    QSqlQuery data = file_congress_->EXECFromStr(__func__, query);
    QString templ_row_b = "<tr%1>", templ_row_e = "</tr>\n";
    QString value;
    while (data.next()) {
        if (type == Row) {
            outStream << templ_row_b.arg(attributes_rows);
        }
        for (int i = 0; i < data.record().count(); ++i) {
            Set_Cell(data.value(i).toString(), attributes_cell, outStream);
        }
        if (type == Row) {
            outStream << templ_row_e;
        }
    }
}

std::unique_ptr<QFile> GeneratorReport::CreatedReportFile(QXmlStreamReader& XMLstr)
{
    QString outFileName = XMLstr.readElementText();
    if (outFileName.isEmpty()) {
        qDebug() << "Пустое название фаила";
        return nullptr;
    }

    QDir dir(ReepZapDir());
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            qDebug() << "Не удалось создать директорию:" << ReepZapDir();
            return nullptr;
        }
    }

    QString reportPathname = ReepZapDir() + outFileName.arg(current_file_->upnom).arg(current_file_->putnom);
     auto filereport = std::make_unique<QFile>(reportPathname);
    if (!filereport->open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "Не удалось открыть файл:" << reportPathname;
        return nullptr;
    }
    return filereport;
}

void GeneratorReport::extract_sqlQuerie(QXmlStreamReader &XMLstr)
{
    int id = XMLstr.attributes().value("id").toInt();
    QString query = XMLstr.readElementText();
    static QString key = "{{QUERY_RESULTS_%1}}";
    sqlQueries_[key.arg(id)] = std::move(query);
}
