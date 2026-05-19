#include <memory>

#include <QLocale>
#include <QApplication>

#include "application/MusicArchiveService.h"
#include "infrastructure/MsaFileRepository.h"
#include "presentation/MainController.h"
#include "presentation/MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);

    QLocale::setDefault(QLocale(QLocale::Russian, QLocale::Russia));

    QApplication::setApplicationName(QStringLiteral("Музыкальный архив"));
    QApplication::setApplicationVersion(QStringLiteral("1.1.0"));
    QApplication::setOrganizationName(QStringLiteral("MusicArchive"));

    auto repository = std::make_shared<MsaFileRepository>();
    auto service = std::make_shared<MusicArchiveService>(repository);

    MainWindow mainWindow;
    MainController controller(service, &mainWindow, &mainWindow);
    mainWindow.setController(&controller);

    //подрубаем сигналы UI к слотам контроллера, вьюшка сообщает о действиях юзера
    QObject::connect(&mainWindow, &MainWindow::newRequested, &controller, &MainController::onNewRequested);
    QObject::connect(&mainWindow, &MainWindow::openRequested, &controller, &MainController::onOpenRequested);
    QObject::connect(&mainWindow, &MainWindow::saveRequested, &controller, &MainController::onSaveRequested);
    QObject::connect(&mainWindow, &MainWindow::saveAsRequested, &controller, &MainController::onSaveAsRequested);
    QObject::connect(&mainWindow, &MainWindow::aboutRequested, &controller, &MainController::onAboutRequested);
    QObject::connect(&mainWindow, &MainWindow::addSongRequested, &controller, &MainController::onAddSongRequested);
    QObject::connect(&mainWindow, &MainWindow::deleteSongRequested, &controller, &MainController::onDeleteSongRequested);
    QObject::connect(&mainWindow, &MainWindow::showSongInfoRequested, &controller, &MainController::onShowSongInfoRequested);
    QObject::connect(&mainWindow, &MainWindow::findOldestRequested, &controller, &MainController::onFindOldestRequested);
    QObject::connect(&mainWindow, &MainWindow::sortAscendingRequested, &controller, &MainController::onSortAscendingRequested);
    QObject::connect(&mainWindow, &MainWindow::sortDescendingRequested, &controller, &MainController::onSortDescendingRequested);
    QObject::connect(&mainWindow, &MainWindow::songDoubleClicked, &controller, &MainController::onSongDoubleClicked);

    mainWindow.show();
    return application.exec();
}
