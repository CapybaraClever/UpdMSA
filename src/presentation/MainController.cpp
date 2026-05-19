#include "presentation/MainController.h"

#include <QAbstractButton>
#include <QFileDialog>
#include <QMessageBox>
#include <QPushButton>

#include "domain/Song.h"
#include "infrastructure/MsaErrorTexts.h"
#include "presentation/AddSongDialog.h"

MainController::MainController(
    std::shared_ptr<MusicArchiveService> service,
    MainWindow *mainWindow,
    QObject *parent)
    : m_service(std::move(service))
    , m_mainWindow(mainWindow)
    , QObject(parent)
{
}

bool MainController::confirmDiscardUnsavedChanges()
{
    if (!m_service->isModified()) {
        return true;
    }

    const SavePromptResult result = promptSaveDiscardCancel();
    return result != SavePromptResult::Cancelled;
}

bool MainController::handleCloseRequest()
{
    return confirmDiscardUnsavedChanges();
}

void MainController::onNewRequested()
{
    if (!confirmDiscardUnsavedChanges()) {
        return;
    }

    m_service->newArchive();
    refreshView();
}

void MainController::onOpenRequested()
{
    if (!confirmDiscardUnsavedChanges()) {
        return;
    }

    const QString filePath = QFileDialog::getOpenFileName(
        m_mainWindow,
        tr("Открыть музыкальный архив"),
        QString(),
        tr("Файлы музыкального архива (*.msa)"));

    if (filePath.isEmpty()) {
        return;
    }

    QString errorMessage;
    if (!m_service->loadFromFile(filePath, &errorMessage)) {
        if (errorMessage == MsaErrorTexts::fileCorruptedOrModified()) {
            QMessageBox::critical(m_mainWindow, tr("Ошибка открытия"), errorMessage);
        } else {
            showError(tr("Ошибка открытия"), errorMessage);
        }
        return;
    }

    refreshView();
}

void MainController::onSaveRequested()
{
    if (!saveWithDialog(false)) {
        return;
    }

    refreshView();
}

void MainController::onSaveAsRequested()
{
    if (!saveWithDialog(true)) {
        return;
    }

    refreshView();
}

void MainController::onAboutRequested()
{
    QMessageBox aboutBox(m_mainWindow);
    aboutBox.setWindowTitle(tr("О программе"));
    aboutBox.setIcon(QMessageBox::Information);
    aboutBox.setTextFormat(Qt::RichText);
    aboutBox.setText(
        tr("<p>Версия 1.1 (Защищенная)</p>"
           "<p>Разработчик: один грустный и бедный студентик</p>"
           "<p>Заказчик: очень умный преподаватель</p>"
           "<p><i>P.S.: спасибо, что нажали на эту кнопочку!</i>"));
    aboutBox.addButton(tr("Хорошее приложение. Ставлю 'Отлично'!"), QMessageBox::AcceptRole);
    aboutBox.exec();
}

void MainController::onAddSongRequested()
{
    AddSongDialog dialog(m_mainWindow);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    Song song;
    song.title = dialog.title();
    song.author = dialog.author();
    song.year = dialog.year();

    m_service->addSong(song);
    refreshView();
    m_mainWindow->selectRow(static_cast<int>(m_service->songs().size()) - 1);
}

void MainController::onDeleteSongRequested()
{
    const int selectedRow = m_mainWindow->selectedRow();
    if (selectedRow < 0) {
        QMessageBox::information(
            m_mainWindow,
            tr("Удаление песни"),
            tr("Выберите песню для удаления."));
        return;
    }

    const auto song = m_service->songAt(selectedRow);
    if (!song.has_value()) {
        return;
    }

    QMessageBox questionBox(
        QMessageBox::Question,
        tr("Удаление песни"),
        tr("Вы уверены, что хотите удалить «%1» (%2)?")
            .arg(song->title, song->author),
        QMessageBox::NoButton,
        m_mainWindow);
    QPushButton *yesButton = questionBox.addButton(tr("Да"), QMessageBox::YesRole);
    QPushButton *noButton = questionBox.addButton(tr("Нет"), QMessageBox::NoRole);
    questionBox.setDefaultButton(noButton);

    questionBox.exec();
    if (questionBox.clickedButton() != yesButton) {
        return;
    }

    m_service->removeSongAt(selectedRow);
    refreshView();
}

void MainController::onShowSongInfoRequested()
{
    const int selectedRow = m_mainWindow->selectedRow();
    if (selectedRow < 0) {
        QMessageBox::information(
            m_mainWindow,
            tr("Информация о песне"),
            tr("Выберите песню для просмотра."));
        return;
    }

    showSongInfo(selectedRow);
}

void MainController::onFindOldestRequested()
{
    const auto oldestIndex = m_service->findOldestSongIndex();
    if (!oldestIndex.has_value()) {
        QMessageBox::information(
            m_mainWindow,
            tr("Найти старейшую"),
            tr("Архив пуст."));
        return;
    }

    m_mainWindow->selectRow(*oldestIndex);
}

void MainController::onSortAscendingRequested()
{
    m_service->sortByTitleAscending();
    refreshView();
}

void MainController::onSortDescendingRequested()
{
    m_service->sortByTitleDescending();
    refreshView();
}

void MainController::onSongDoubleClicked(int row)
{
    showSongInfo(row);
}

void MainController::refreshView()
{
    m_mainWindow->setSongs(m_service->songs());
    updateWindowTitle();
}

void MainController::updateWindowTitle()
{
    QString title = tr("Музыкальный архив");
    if (m_service->hasCurrentFile()) {
        title = tr("%1 — Музыкальный архив").arg(m_service->currentFilePath());
    }

    if (m_service->isModified()) {
        title.append(QStringLiteral(" *"));
    }

    m_mainWindow->setWindowTitle(title);
}

MainController::SavePromptResult MainController::promptSaveDiscardCancel()
{
    QMessageBox promptBox(
        QMessageBox::Warning,
        tr("Несохранённые изменения"),
        tr("В архиве есть несохранённые изменения. Сохранить их?"),
        QMessageBox::NoButton,
        m_mainWindow);

    QPushButton *saveButton = promptBox.addButton(tr("Сохранить"), QMessageBox::AcceptRole);
    QPushButton *discardButton = promptBox.addButton(tr("Не сохранять"), QMessageBox::DestructiveRole);
    QPushButton *cancelButton = promptBox.addButton(tr("Отмена"), QMessageBox::RejectRole);
    promptBox.setDefaultButton(saveButton);

    promptBox.exec();

    QAbstractButton *clickedButton = promptBox.clickedButton();
    if (clickedButton == cancelButton) {
        return SavePromptResult::Cancelled;
    }

    if (clickedButton == discardButton) {
        return SavePromptResult::Discarded;
    }

    if (saveWithDialog(false)) {
        return SavePromptResult::Saved;
    }

    return SavePromptResult::Cancelled;
}

bool MainController::saveWithDialog(bool forceDialog)
{
    QString targetPath = m_service->currentFilePath();

    if (forceDialog || targetPath.isEmpty()) {
        targetPath = QFileDialog::getSaveFileName(
            m_mainWindow,
            tr("Сохранить музыкальный архив"),
            QString(),
            tr("Файлы музыкального архива (*.msa)"));

        if (targetPath.isEmpty()) {
            return false;
        }

        if (!targetPath.endsWith(QStringLiteral(".msa"), Qt::CaseInsensitive)) {
            targetPath.append(QStringLiteral(".msa"));
        }
    }

    QString errorMessage;
    if (!m_service->saveToFile(targetPath, &errorMessage)) {
        showError(tr("Ошибка сохранения"), errorMessage);
        return false;
    }

    return true;
}

void MainController::showSongInfo(int row)
{
    const auto song = m_service->songAt(row);
    if (!song.has_value()) {
        return;
    }

    QMessageBox::information(
        m_mainWindow,
        tr("Информация о песне"),
        tr("Название: %1\nАвтор: %2\nГод: %3")
            .arg(song->title, song->author, QString::number(song->year)));
}

void MainController::showError(const QString &title, const QString &message)
{
    QMessageBox::critical(m_mainWindow, title, message);
}
