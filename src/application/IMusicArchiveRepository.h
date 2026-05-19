#pragma once

#include <QString>
#include <vector>

#include "domain/Song.h"

class IMusicArchiveRepository
{
public:
    virtual ~IMusicArchiveRepository() = default;

    virtual bool save(const QString &filePath, const std::vector<Song> &songs) = 0;
    virtual bool load(const QString &filePath, std::vector<Song> &songs, QString *errorMessage = nullptr) = 0;
};
