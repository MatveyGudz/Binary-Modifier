#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QCheckBox>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QRadioButton>
#include "filemodifier.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStartButtonClicked();
    void updatePollingInterval(int newInterval);

private:
    QLineEdit *inputMaskLineEdit;
    QLineEdit *outputDirLineEdit;
    QCheckBox *deleteInputCheckBox;
    QComboBox *overwriteActionComboBox;
    QSpinBox *pollingIntervalSpinBox;
    QLineEdit *xorValueLineEdit;
    QPushButton *startButton;
    QRadioButton *singleRunRadioButton;
    QRadioButton *intervalRunRadioButton;
    FileModifier *fileModifier;
};

#endif
