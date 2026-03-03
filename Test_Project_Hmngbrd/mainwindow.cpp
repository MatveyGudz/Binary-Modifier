#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QDir>
#include <QFileDialog>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), fileModifier(nullptr) {

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    mainLayout->addWidget(new QLabel("Маска входного файла:"));
    inputMaskLineEdit = new QLineEdit("*.bin", this);
    mainLayout->addWidget(inputMaskLineEdit);

    mainLayout->addWidget(new QLabel("Директория для обработки файлов:"));
    outputDirLineEdit = new QLineEdit(QDir::currentPath(), this);
    QPushButton *browseButton = new QPushButton("Обзор...");
    QHBoxLayout *outputDirLayout = new QHBoxLayout();
    outputDirLayout->addWidget(outputDirLineEdit);
    outputDirLayout->addWidget(browseButton);
    mainLayout->addLayout(outputDirLayout);

    connect(browseButton, &QPushButton::clicked, this, [this]() {
        QString dir = QFileDialog::getExistingDirectory(this, "Выберите директорию");
        if (!dir.isEmpty()) {
            outputDirLineEdit->setText(dir);
        }
    });

    deleteInputCheckBox = new QCheckBox("Удалить входные файлы после обработки", this);
    mainLayout->addWidget(deleteInputCheckBox);

    mainLayout->addWidget(new QLabel("При совпадении имени файла:"));
    overwriteActionComboBox = new QComboBox(this);
    overwriteActionComboBox->addItems({"Перезаписать", "Добавить счётчик"});
    mainLayout->addWidget(overwriteActionComboBox);

    connect(overwriteActionComboBox, &QComboBox::currentTextChanged, this, [this]() {
        bool isOverwrite = (overwriteActionComboBox->currentText() == "Перезаписать");
        deleteInputCheckBox->setEnabled(!isOverwrite);
    });

    mainLayout->addWidget(new QLabel("Значение для XOR (в шестнадцатеричном формате):"));
    xorValueLineEdit = new QLineEdit("1234567890ABCDEF", this);
    mainLayout->addWidget(xorValueLineEdit);

    singleRunRadioButton = new QRadioButton("Разовый запуск", this);
    intervalRunRadioButton = new QRadioButton("Запуск по интервалу", this);
    intervalRunRadioButton->setChecked(true);

    mainLayout->addWidget(singleRunRadioButton);
    mainLayout->addWidget(intervalRunRadioButton);

    connect(singleRunRadioButton, &QRadioButton::toggled, this, [this](bool checked) {
        pollingIntervalSpinBox->setEnabled(!checked);
    });

    mainLayout->addWidget(new QLabel("Периодичность опроса (мс):"));
    pollingIntervalSpinBox = new QSpinBox(this);
    pollingIntervalSpinBox->setMinimum(0);
    pollingIntervalSpinBox->setSingleStep(10);
    pollingIntervalSpinBox->setValue(0);
    mainLayout->addWidget(pollingIntervalSpinBox);

    connect(pollingIntervalSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::updatePollingInterval);

    startButton = new QPushButton("Начать обработку", this);
    mainLayout->addWidget(startButton);
    connect(startButton, &QPushButton::clicked, this, &MainWindow::onStartButtonClicked);

    setCentralWidget(centralWidget);
    setWindowTitle("File Modifier");
    resize(400, 300);
}

MainWindow::~MainWindow() {
    if (fileModifier) delete fileModifier;
}

void MainWindow::onStartButtonClicked() {
    QString workingDir = outputDirLineEdit->text();
    QString inputMask = inputMaskLineEdit->text();
    bool deleteInput = deleteInputCheckBox->isChecked();
    bool overwriteFiles = (overwriteActionComboBox->currentText() == "Перезаписать");
    quint64 xorValue = xorValueLineEdit->text().toULongLong(nullptr, 16);
    int pollingInterval = pollingIntervalSpinBox->value();

    if (fileModifier) {
        delete fileModifier;
        fileModifier = nullptr;
    }

    fileModifier = new FileModifier(workingDir, inputMask, deleteInput, overwriteFiles, xorValue, pollingInterval);

    if (singleRunRadioButton->isChecked()) {
        fileModifier->processFilesOnce();
    } else {
        fileModifier->setPollingInterval(pollingInterval);
        fileModifier->start();
    }
}

void MainWindow::updatePollingInterval(int newInterval) {
    if (fileModifier) {
        qDebug() << "Updating polling interval to:" << newInterval;
        fileModifier->setPollingInterval(newInterval);
    }
}
