#pragma once

#include <QCoreApplication>
#include <QString>

//все-все ошибоки загрузки .msa
namespace MsaErrorTexts {

inline QString unableToOpenFile()
{
    return QCoreApplication::translate("MsaFileRepository", "Не удалось открыть файл.");
}

inline QString invalidFileHeader()
{
    return QCoreApplication::translate("MsaFileRepository", "Некорректный заголовок файла.");
}

inline QString invalidFileFormat()
{
    return QCoreApplication::translate("MsaFileRepository", "Неверный формат файла.");
}

inline QString unsupportedFileVersion()
{
    return QCoreApplication::translate("MsaFileRepository", "Неподдерживаемая версия файла.");
}

inline QString fileCorruptedOrModified()
{
    return QCoreApplication::translate("MsaFileRepository", "Файл повреждён или изменён");
}

inline QString unexpectedEndOfData()
{
    return QCoreApplication::translate("MsaFileRepository", "Неожиданный конец файла при чтении данных песен.");
}

inline QString deserializeFailed()
{
    return QCoreApplication::translate("MsaFileRepository", "Ошибка десериализации данных песен.");
}

}
