#ifndef XMLSPROBJECT_H
#define XMLSPROBJECT_H

#include <unordered_map>
#include <QXmlStreamReader>

#include "StructDataFile.h"

/*Загрузка справочника объектов из XML
 */

class XMLSprObject
{
public:

    XMLSprObject();

    static std::unordered_map<uint32_t, SPR_Object> LoadSprObject();

private slots:

    static std::unordered_map<uint32_t, SPR_Object> ParseObjXml(const QString& filePath);
    static QString selected(const QString& ish);

private:

    static const QString TreeZapDir();

};

#endif // XMLSPROBJECT_H
