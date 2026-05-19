#pragma once

#include <vector>

#include <QByteArray>
#include <QString>

#include "application/IMusicArchiveRepository.h"

//репозиторий msa c проверкой целостности по подсчёту битов
class MsaFileRepository : public IMusicArchiveRepository
{
public:
    bool save(const QString &filePath, const std::vector<Song> &songs) override;
    bool load(const QString &filePath, std::vector<Song> &songs, QString *errorMessage = nullptr) override;

private:
    static constexpr quint32 MagicNumber = 0x4D534100U;
    static constexpr quint32 FormatVersion = 2U;

    static QByteArray serializePayload(const std::vector<Song> &songs);
    static bool deserializePayload(const QByteArray &payload, quint32 expectedCount, std::vector<Song> &songs, QString *errorMessage);
};
