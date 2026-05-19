#pragma once

#include <memory>
#include <optional>
#include <vector>

#include <QString>

#include "application/IMusicArchiveRepository.h"
#include "domain/Song.h"

//тут само ядро
class MusicArchiveService
{
public:
    explicit MusicArchiveService(std::shared_ptr<IMusicArchiveRepository> repository);

    const std::vector<Song> &songs() const;
    bool isModified() const;
    bool hasCurrentFile() const;
    QString currentFilePath() const;

    void newArchive();
    bool loadFromFile(const QString &filePath, QString *errorMessage = nullptr);
    bool saveToFile(const QString &filePath, QString *errorMessage = nullptr);
    bool saveCurrentFile(QString *errorMessage = nullptr);

    void addSong(const Song &song);
    bool removeSongAt(int index);
    std::optional<int> findOldestSongIndex() const;
    void sortByTitleAscending();
    void sortByTitleDescending();

    std::optional<Song> songAt(int index) const;

private:
    void markModified();
    void markSaved(const QString &filePath);

    std::shared_ptr<IMusicArchiveRepository> m_repository;
    std::vector<Song> m_songs;
    QString m_currentFilePath;
    bool m_modified = false;
};
