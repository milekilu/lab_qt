#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileSystemModel>
#include <QTreeView>
#include <QLabel>
#include <QPushButton>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void chooseDirectory();
    void onItemClicked(const QModelIndex &index);

private:
    QPushButton *selectDirBtn;
    QTreeView *treeView;
    QFileSystemModel *dirModel;
    QLabel *pathLabel;
};

#endif
