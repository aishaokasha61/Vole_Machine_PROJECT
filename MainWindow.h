#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QLineEdit>
#include "VoleSimulator.h" // Include your simulator

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLoadProgramClicked();
    void onStepClicked();
    void onRunClicked();
    void onEditMemoryClicked();

private:
    void updateUI();
    void setupUI();

    QTableWidget *memoryTable;
    QTableWidget *registerTable;
    QTextEdit *outputDisplay;
    QLineEdit *addressInput;
    QLineEdit *valueInput;
    QPushButton *loadBtn, *stepBtn, *runBtn, *editBtn;

    VoleSimulator simulator; // The actual simulator object
};

#endif // MAINWINDOW_H