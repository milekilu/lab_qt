#include "mainwindow.h"
#include <QVBoxLayout>
#include <QFileDialog>
#include <QStatusBar>
#include <QDir>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Файловий оглядач (Qt)");
    resize(700, 500);

    //центральний віджет та вертикальне компонування
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    //кнопка вибору директорії
    selectDirBtn = new QPushButton("Обрати директорію", this);
    layout->addWidget(selectDirBtn);

    //модель файлової системи та дерево
    dirModel = new QFileSystemModel(this);
    dirModel->setRootPath(QDir::homePath());

    treeView = new QTreeView(this);
    treeView->setModel(dirModel);
    treeView->setRootIndex(dirModel->index(QDir::homePath()));
    treeView->setColumnWidth(0, 300); //ширина стовпця з іменами
    layout->addWidget(treeView);

    setCentralWidget(centralWidget);

    //QLabel у нижньому рядку стану
    pathLabel = new QLabel("Обраний шлях: " + QDir::homePath(), this);
    statusBar()->addWidget(pathLabel, 1);

    //підключення сигналів до слотів
    connect(selectDirBtn, &QPushButton::clicked, this, &MainWindow::chooseDirectory);
    connect(treeView, &QTreeView::clicked, this, &MainWindow::onItemClicked);
}

void MainWindow::chooseDirectory() {
    QString dir = QFileDialog::getExistingDirectory(
        this,
        "Оберіть директорію",
        QDir::homePath(),
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
    );

    if (!dir.isEmpty()) {
        treeView->setRootIndex(dirModel->setRootPath(dir));
        pathLabel->setText("Повний шлях: " + dir);
    }
}

void MainWindow::onItemClicked(const QModelIndex &index) {
    QString fullPath = dirModel->filePath(index);
    pathLabel->setText("Повний шлях: " + fullPath);
}
