#include "xmlsprobject.h"

const QString XMLSprObject::TreeZapDir()
{
    return QCoreApplication::applicationDirPath() + "/";
};

XMLSprObject::XMLSprObject()
{}

std::unordered_map<uint32_t, SPR_Object> XMLSprObject::LoadSprObject()
{
    return ParseObjXml(TreeZapDir() + "WayObject.xml");
}

QString XMLSprObject::selected(const QString& ish)
{
    QString newColor = "blue";
    QString newp = ish;
    newp.replace("black",
                    QString("%1").arg(newColor));
    return newp;
}

std::unordered_map<uint32_t, SPR_Object> XMLSprObject::ParseObjXml(const QString& filePath) {
    std::unordered_map<uint32_t, SPR_Object> result;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Не удалось открыть файл:" << filePath;
        return result;
    }

    QXmlStreamReader xml(&file);
    SPR_Object currentObj;
    uint32_t currentId = UINT_MAX;
    QString currentElement;

    while (!xml.atEnd() && !xml.hasError()) {
        QXmlStreamReader::TokenType token = xml.readNext();

        if (token == QXmlStreamReader::StartElement) {
            QString elementName = xml.name().toString();

            if (elementName == "Object") {
                currentObj = SPR_Object(); // Сбрасываем структуру
                currentId = xml.attributes().value("id").toUInt();
                currentObj.id = currentId;
            }
            else if (elementName == "labl") {
                currentElement = "labl";
            }
            else if (elementName == "Razm_pol") {
                currentElement = "Razm_pol";
            }
            else if (elementName == "Razm") {
                currentElement = "Razm";
            }
            else if (elementName == "Sitts") {
                currentElement = "Sitts";
            }
            else if (elementName == "lengt") {
                currentElement = "lengt";
            }
            else if (elementName == "dopsm") {
                currentElement = "dopsm";
            }
            else if (elementName == "rotate") {
                currentElement = "rotate";
            }
            else if (elementName == "otm_labl") {
                currentElement = "otm_labl";
            }
            else if (elementName == "otm_labl_end") {
                currentElement = "otm_labl_end";
            }
            else if (elementName == "dop_Razm") {
                currentElement = "dop_Razm";
            }
        }
        else if (token == QXmlStreamReader::Characters) {
            QString text = xml.text().toString().trimmed();

            if (!text.isEmpty()) {
                if (currentElement == "labl") {
                    currentObj.labl = text;
                }
                else if (currentElement == "Razm_pol") {
                    currentObj.Razm_pol = (text == "true");
                }
                else if (currentElement == "Razm") {
                    currentObj.Razm = text;
                    currentObj.Razm_select = selected(currentObj.Razm);
                }
                else if (currentElement == "Sitts") {
                    currentObj.Sitts = text;
                }
                else if (currentElement == "lengt") {
                    currentObj.lengt = (text == "true");
                }
                else if (currentElement == "dopsm") {
                    currentObj.dopsm = (text == "true");
                }
                else if (currentElement == "rotate") {
                    currentObj.rotate = (text == "true");
                }
                else if (currentElement == "otm_labl") {
                    currentObj.otm_labl = text;
                }
                else if (currentElement == "otm_labl_end") {
                    currentObj.otm_labl_end = text;
                }
                else if (currentElement == "dop_Razm") {
                    currentObj.dop_Razm = text;
                    currentObj.dop_Razm_select = selected(currentObj.dop_Razm);
                }
            }
        }
        else if (token == QXmlStreamReader::EndElement) {
            QString elementName = xml.name().toString();

            if (elementName == "Object") {
                if (currentId != UINT_MAX) {
                    result[currentId] = currentObj;
                }
                currentId = -1;
            }
            else if (elementName == "labl" || elementName == "Razm_pol" ||
                     elementName == "Razm" || elementName == "Sitts" ||
                     elementName == "lengt" || elementName == "dopsm" ||
                     elementName == "rotate" || elementName == "otm_labl" ||
                     elementName == "otm_labl_end" || elementName == "dop_Razm") {
                currentElement.clear();
            }
        }
    }

    if (xml.hasError()) {
        qDebug() << "Ошибка парсинга XML:" << xml.errorString();
    }

    file.close();
    qDebug() << "Загружено объектов из справочника :" << result.size();
    return result;
}
