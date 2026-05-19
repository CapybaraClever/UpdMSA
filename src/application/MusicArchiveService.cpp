#include "application/MusicArchiveService.h"

#include <QCoreApplication>
#include <algorithm>

MusicArchiveService::MusicArchiveService(std::shared_ptr<IMusicArchiveRepository> repository)
    : m_repository(std::move(repository))
{
}

const std::vector<Song> &MusicArchiveService::songs() const
{
    return m_songs;
}

bool MusicArchiveService::isModified() const
{
    return m_modified;
}

bool MusicArchiveService::hasCurrentFile() const
{
    return !m_currentFilePath.isEmpty();
}

QString MusicArchiveService::currentFilePath() const
{
    return m_currentFilePath;
}

void MusicArchiveService::newArchive()
{
    m_songs.clear();
    m_currentFilePath.clear();
    m_modified = false;
}

bool MusicArchiveService::loadFromFile(const QString &filePath, QString *errorMessage)
{
    std::vector<Song> loadedSongs;
    if (!m_repository->load(filePath, loadedSongs, errorMessage)) {
        return false;
    }

    m_songs = std::move(loadedSongs);
    markSaved(filePath);
    return true;
}

bool MusicArchiveService::saveToFile(const QString &filePath, QString *errorMessage)
{
    if (!m_repository->save(filePath, m_songs)) {
        if (errorMessage) {
            *errorMessage = QCoreApplication::translate("MusicArchiveService", "Не удалось сохранить файл.");
        }
        return false;
    }

    markSaved(filePath);
    return true;
}

bool MusicArchiveService::saveCurrentFile(QString *errorMessage)
{
    if (m_currentFilePath.isEmpty()) {
        if (errorMessage) {
            *errorMessage = QCoreApplication::translate("MusicArchiveService", "Путь к файлу не указан.");
        }
        return false;
    }

    return saveToFile(m_currentFilePath, errorMessage);
}

void MusicArchiveService::addSong(const Song &song)
{
    m_songs.push_back(song);
    markModified();
}

bool MusicArchiveService::removeSongAt(int index)
{
    if (index < 0 || index >= static_cast<int>(m_songs.size())) {
        return false;
    }

    m_songs.erase(m_songs.begin() + index);
    markModified();
    return true;
}

std::optional<int> MusicArchiveService::findOldestSongIndex() const
{
    if (m_songs.empty()) {
        return std::nullopt;
    }

    const auto it = std::min_element(
        m_songs.begin(),
        m_songs.end(),
        [](const Song &left, const Song &right) {
            return left.year < right.year;
        });

    return static_cast<int>(std::distance(m_songs.begin(), it));
}

void MusicArchiveService::sortByTitleAscending()
{
    std::sort(m_songs.begin(), m_songs.end(), [](const Song &left, const Song &right) {
        return QString::localeAwareCompare(left.title, right.title) < 0;
    });
    markModified();
}

void MusicArchiveService::sortByTitleDescending()
{
    std::sort(m_songs.begin(), m_songs.end(), [](const Song &left, const Song &right) {
        return QString::localeAwareCompare(left.title, right.title) > 0;
    });
    markModified();
}

std::optional<Song> MusicArchiveService::songAt(int index) const
{
    if (index < 0 || index >= static_cast<int>(m_songs.size())) {
        return std::nullopt;
    }

    return m_songs.at(static_cast<std::size_t>(index));
}

void MusicArchiveService::markModified()
{
    m_modified = true;
}

void MusicArchiveService::markSaved(const QString &filePath)
{
    m_currentFilePath = filePath;
    m_modified = false;
}
