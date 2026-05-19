#pragma once

#include <memory>

#include <QObject>

#include "application/MusicArchiveService.h"
#include "presentation/MainWindow.h"

//контроллер-прослойка между вьюшкой и логикой
class MainController : public QObject
{
    Q_OBJECT

public:
    MainController(std::shared_ptr<MusicArchiveService> service, MainWindow *mainWindow, QObject *parent = nullptr);

    bool confirmDiscardUnsavedChanges();
    bool handleCloseRequest();

public slots:
    void onNewRequested();
    void onOpenRequested();
    void onSaveRequested();
    void onSaveAsRequested();
    void onAboutRequested();
    void onAddSongRequested();
    void onDeleteSongRequested();
    void onShowSongInfoRequested();
    void onFindOldestRequested();
    void onSortAscendingRequested();
    void onSortDescendingRequested();
    void onSongDoubleClicked(int row);

private:
    enum class SavePromptResult {
        Saved,
        Discarded,
        Cancelled
    };

    void refreshView();
    void updateWindowTitle();
    SavePromptResult promptSaveDiscardCancel();
    bool saveWithDialog(bool forceDialog);
    void showSongInfo(int row);
    void showError(const QString &title, const QString &message);

    std::shared_ptr<MusicArchiveService> m_service;
    MainWindow *m_mainWindow = nullptr;
};
