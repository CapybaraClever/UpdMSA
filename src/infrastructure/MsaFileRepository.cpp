#include "infrastructure/MsaFileRepository.h"

#include <QDataStream>
#include <QFile>

#include "infrastructure/BitCounter.h"
#include "infrastructure/MsaErrorTexts.h"

QByteArray MsaFileRepository::serializePayload(const std::vector<Song> &songs)
{
    QByteArray payload;
    QDataStream stream(&payload, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_6_0);

    for (const Song &song : songs) {
        stream << song.title << song.author << static_cast<qint32>(song.year);
    }

    return payload;
}

bool MsaFileRepository::deserializePayload(
    const QByteArray &payload,
    quint32 expectedCount,
    std::vector<Song> &songs,
    QString *errorMessage)
{
    QDataStream stream(payload);
    stream.setVersion(QDataStream::Qt_6_0);

    songs.clear();
    songs.reserve(expectedCount);

    for (quint32 index = 0; index < expectedCount; ++index) {
        if (stream.atEnd()) {
            if (errorMessage) {
                *errorMessage = MsaErrorTexts::unexpectedEndOfData();
            }
            return false;
        }

        Song song;
        qint32 year = 0;
        stream >> song.title >> song.author >> year;
        song.year = year;

        if (stream.status() != QDataStream::Ok) {
            if (errorMessage) {
                *errorMessage = MsaErrorTexts::deserializeFailed();
            }
            return false;
        }

        songs.push_back(std::move(song));
    }

    return true;
}

bool MsaFileRepository::save(const QString &filePath, const std::vector<Song> &songs)
{
    const QByteArray payload = serializePayload(songs);
    const BitCounts bitCounts = countBits(payload);

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_0);

    stream << MagicNumber;
    stream << FormatVersion;
    stream << static_cast<quint32>(songs.size());
    stream << bitCounts.zeros;
    stream << bitCounts.ones;

    if (stream.status() != QDataStream::Ok) {
        return false;
    }

    const qint64 writtenBytes = file.write(payload);
    return writtenBytes == payload.size();
}

bool MsaFileRepository::load(const QString &filePath, std::vector<Song> &songs, QString *errorMessage)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        if (errorMessage) {
            *errorMessage = MsaErrorTexts::unableToOpenFile();
        }
        return false;
    }

    QDataStream stream(&file);
    stream.setVersion(QDataStream::Qt_6_0);

    quint32 magicNumber = 0;
    quint32 formatVersion = 0;
    quint32 recordCount = 0;
    quint64 expectedZeros = 0;
    quint64 expectedOnes = 0;

    stream >> magicNumber >> formatVersion >> recordCount >> expectedZeros >> expectedOnes;

    if (stream.status() != QDataStream::Ok) {
        if (errorMessage) {
            *errorMessage = MsaErrorTexts::invalidFileHeader();
        }
        return false;
    }

    if (magicNumber != MagicNumber) {
        if (errorMessage) {
            *errorMessage = MsaErrorTexts::invalidFileFormat();
        }
        return false;
    }

    if (formatVersion < FormatVersion || formatVersion != FormatVersion) {
        if (errorMessage) {
            *errorMessage = MsaErrorTexts::unsupportedFileVersion();
        }
        return false;
    }

    const QByteArray payload = file.readAll();
    const BitCounts actualCounts = countBits(payload);

    if (actualCounts.zeros != expectedZeros || actualCounts.ones != expectedOnes) {
        if (errorMessage) {
            *errorMessage = MsaErrorTexts::fileCorruptedOrModified();
        }
        return false;
    }

    return deserializePayload(payload, recordCount, songs, errorMessage);
}
