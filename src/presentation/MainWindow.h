#pragma once

#include <vector>

#include <QMainWindow>

#include "domain/Song.h"

class QAction;
class MainController;
class QCloseEvent;
class QTableWidget;

//создание окна приложения
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    void setController(MainController *controller);
    void setSongs(const std::vector<Song> &songs);
    int selectedRow() const;
    void selectRow(int row);

signals:
    void newRequested();
    void openRequested();
    void saveRequested();
    void saveAsRequested();
    void aboutRequested();
    void addSongRequested();
    void deleteSongRequested();
    void showSongInfoRequested();
    void findOldestRequested();
    void sortAscendingRequested();
    void sortDescendingRequested();
    void songDoubleClicked(int row);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onAbout();

private:
    void createActions();
    void createMenus();
    void createToolBar();
    void createCentralWidget();
    void createBottomPanel();
    void connectSignals();

    MainController *m_controller = nullptr;

    QTableWidget *m_tableWidget = nullptr;

    QAction *m_newAction = nullptr;
    QAction *m_openAction = nullptr;
    QAction *m_saveAction = nullptr;
    QAction *m_saveAsAction = nullptr;
    QAction *m_exitAction = nullptr;
    QAction *m_actAbout = nullptr;
    QAction *m_sortAscendingAction = nullptr;
    QAction *m_sortDescendingAction = nullptr;
};
