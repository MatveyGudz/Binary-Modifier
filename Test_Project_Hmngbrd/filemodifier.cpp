#include "filemodifier.h"
#include <QFile>
#include <QDir>
#include <QFileInfo>
#include <iostream>

FileModifier::FileModifier(const QString& workingDir, const QString& inputMask, bool deleteInput, bool overwriteFiles, quint64 xorValue, int pollingInterval)
    : workingDir(workingDir), inputMask(inputMask), deleteInput(deleteInput), overwriteFiles(overwriteFiles), xorValue(xorValue), pollingInterval(pollingInterval) {
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &FileModifier::processFiles);
}

void FileModifier::start() {
    timer->start(pollingInterval);
}

void FileModifier::setPollingInterval(int interval) {
    pollingInterval = interval;
    if (timer->isActive()) {
        timer->setInterval(pollingInterval);
    }
}

void FileModifier::processFilesOnce() {
    processFiles();
}

void FileModifier::processFiles() {
    QDir dir(workingDir);
    QStringList fileList = dir.entryList(QStringList() << inputMask, QDir::Files);

    for (const QString& fileName : fileList) {
        QFileInfo fileInfo(workingDir + "/" + fileName);

        if (!fileInfo.isWritable()) {
            continue;
        }

        QString outputFilePath = workingDir + "/" + fileInfo.fileName();

        if (!overwriteFiles) {
            int counter = 1;
            while (QFile::exists(outputFilePath)) {
                outputFilePath = workingDir + "/" + fileInfo.completeBaseName() + "_" + QString::number(counter++) + "." + fileInfo.suffix();
            }
        } else {
            outputFilePath = workingDir + "/" + fileInfo.completeBaseName() + "_temp." + fileInfo.suffix();
        }

        QFile inputFile(fileInfo.absoluteFilePath());
        if (!inputFile.open(QIODevice::ReadOnly)) {
            std::cerr << "Failed to open input file: " << fileInfo.absoluteFilePath().toStdString() << std::endl;
            continue;
        }

        QFile outputFile(outputFilePath);
        if (!outputFile.open(QIODevice::WriteOnly)) {
            std::cerr << "Failed to open output file: " << outputFilePath.toStdString() << std::endl;
            inputFile.close();
            continue;
        }

        QByteArray data = inputFile.readAll();
        for (int i = 0; i < data.size(); ++i) {
            data[i] = data[i] ^ reinterpret_cast<char*>(&xorValue)[i % 8];
        }
        outputFile.write(data);

        inputFile.close();
        outputFile.close();

        if (overwriteFiles) {
            QFile::remove(fileInfo.absoluteFilePath());
            QFile::rename(outputFilePath, fileInfo.absoluteFilePath());
        } else if (deleteInput) {
            QFile::remove(fileInfo.absoluteFilePath());
        }
    }
}
