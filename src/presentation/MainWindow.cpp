#include "presentation/MainWindow.h"

#include <QAbstractItemView>
#include <QAction>
#include <QCloseEvent>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QMenu>
#include <QMenuBar>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QToolBar>
#include <QVBoxLayout>
#include <QWidget>

#include "presentation/MainController.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("Музыкальный архив"));
    resize(800, 500);

    createActions();
    createMenus();
    createToolBar();
    createCentralWidget();
    createBottomPanel();
    connectSignals();
}

void MainWindow::setController(MainController *controller)
{
    m_controller = controller;
}

void MainWindow::setSongs(const std::vector<Song> &songs)
{
    m_tableWidget->setRowCount(0);

    for (const Song &song : songs) {
        const int row = m_tableWidget->rowCount();
        m_tableWidget->insertRow(row);

        auto *titleItem = new QTableWidgetItem(song.title);
        auto *authorItem = new QTableWidgetItem(song.author);
        auto *yearItem = new QTableWidgetItem(QString::number(song.year));

        titleItem->setFlags(titleItem->flags() & ~Qt::ItemIsEditable);
        authorItem->setFlags(authorItem->flags() & ~Qt::ItemIsEditable);
        yearItem->setFlags(yearItem->flags() & ~Qt::ItemIsEditable);

        m_tableWidget->setItem(row, 0, titleItem);
        m_tableWidget->setItem(row, 1, authorItem);
        m_tableWidget->setItem(row, 2, yearItem);
    }

    m_tableWidget->resizeColumnToContents(2);
}

int MainWindow::selectedRow() const
{
    const QList<QTableWidgetItem *> selectedItems = m_tableWidget->selectedItems();
    if (selectedItems.isEmpty()) {
        return -1;
    }

    return selectedItems.first()->row();
}

void MainWindow::selectRow(int row)
{
    if (row < 0 || row >= m_tableWidget->rowCount()) {
        return;
    }

    m_tableWidget->selectRow(row);
    m_tableWidget->scrollToItem(m_tableWidget->item(row, 0));
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (m_controller && !m_controller->handleCloseRequest()) {
        event->ignore();
        return;
    }

    event->accept();
}

void MainWindow::onAbout()
{
    emit aboutRequested();
}

void MainWindow::createActions()
{
    m_newAction = new QAction(tr("&Создать"), this);
    m_newAction->setShortcut(QKeySequence::New);

    m_openAction = new QAction(tr("&Открыть..."), this);
    m_openAction->setShortcut(QKeySequence::Open);

    m_saveAction = new QAction(tr("&Сохранить"), this);
    m_saveAction->setShortcut(QKeySequence::Save);

    m_saveAsAction = new QAction(tr("Сохранить &как..."), this);
    m_saveAsAction->setShortcut(QKeySequence::SaveAs);

    m_exitAction = new QAction(tr("В&ыход"), this);
    m_exitAction->setShortcut(QKeySequence::Quit);

    m_actAbout = new QAction(tr("&О программе"), this);

    m_sortAscendingAction = new QAction(tr("Сортировка от А до Я"), this);
    m_sortDescendingAction = new QAction(tr("Сортировка от Я до А"), this);
}

void MainWindow::createMenus()
{
    QMenu *fileMenu = menuBar()->addMenu(tr("&Файл"));
    fileMenu->addAction(m_newAction);
    fileMenu->addAction(m_openAction);
    fileMenu->addSeparator();
    fileMenu->addAction(m_saveAction);
    fileMenu->addAction(m_saveAsAction);
    fileMenu->addSeparator();
    fileMenu->addAction(m_exitAction);

    menuBar()->addAction(m_actAbout);
}

void MainWindow::createToolBar()
{
    QToolBar *sortToolBar = addToolBar(tr("Сортировка"));
    sortToolBar->setMovable(false);
    sortToolBar->addAction(m_sortAscendingAction);
    sortToolBar->addAction(m_sortDescendingAction);
}

void MainWindow::createCentralWidget()
{
    m_tableWidget = new QTableWidget(this);
    m_tableWidget->setColumnCount(3);
    m_tableWidget->setHorizontalHeaderLabels({tr("Название"), tr("Автор"), tr("Год")});
    m_tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableWidget->verticalHeader()->setVisible(false);
    m_tableWidget->setAlternatingRowColors(true);

    QHeaderView *header = m_tableWidget->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::Stretch);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    header->setSectionResizeMode(2, QHeaderView::ResizeToContents);
}

void MainWindow::createBottomPanel()
{
    auto *panelWidget = new QWidget(this);
    auto *layout = new QHBoxLayout(panelWidget);
    layout->setContentsMargins(8, 8, 8, 8);

    auto *addButton = new QPushButton(tr("Добавить"), panelWidget);
    auto *deleteButton = new QPushButton(tr("Удалить"), panelWidget);
    auto *infoButton = new QPushButton(tr("Инф"), panelWidget);
    auto *findOldestButton = new QPushButton(tr("Найти старейшую"), panelWidget);

    layout->addWidget(addButton);
    layout->addWidget(deleteButton);
    layout->addWidget(infoButton);
    layout->addStretch();
    layout->addWidget(findOldestButton);

    auto *centralLayout = new QVBoxLayout;
    centralLayout->setContentsMargins(0, 0, 0, 0);
    centralLayout->addWidget(m_tableWidget);
    centralLayout->addWidget(panelWidget);

    auto *centralContainer = new QWidget(this);
    centralContainer->setLayout(centralLayout);
    setCentralWidget(centralContainer);

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addSongRequested);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSongRequested);
    connect(infoButton, &QPushButton::clicked, this, &MainWindow::showSongInfoRequested);
    connect(findOldestButton, &QPushButton::clicked, this, &MainWindow::findOldestRequested);
}

void MainWindow::connectSignals()
{
    connect(m_newAction, &QAction::triggered, this, &MainWindow::newRequested);
    connect(m_openAction, &QAction::triggered, this, &MainWindow::openRequested);
    connect(m_saveAction, &QAction::triggered, this, &MainWindow::saveRequested);
    connect(m_saveAsAction, &QAction::triggered, this, &MainWindow::saveAsRequested);
    connect(m_exitAction, &QAction::triggered, this, &QWidget::close);
    connect(m_actAbout, &QAction::triggered, this, &MainWindow::onAbout);
    connect(m_sortAscendingAction, &QAction::triggered, this, &MainWindow::sortAscendingRequested);
    connect(m_sortDescendingAction, &QAction::triggered, this, &MainWindow::sortDescendingRequested);

    connect(
        m_tableWidget,
        &QTableWidget::cellDoubleClicked,
        this,
        [this](int row, int /*column*/) {
            emit songDoubleClicked(row);
        });
}
