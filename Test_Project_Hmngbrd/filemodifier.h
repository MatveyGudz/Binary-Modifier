#ifndef FILEMODIFIER_H
#define FILEMODIFIER_H

#include <QObject>
#include <QTimer>

class FileModifier : public QObject {
    Q_OBJECT

public:
    FileModifier(const QString& workingDir, const QString& inputMask, bool deleteInput, bool overwriteFiles, quint64 xorValue, int pollingInterval);
    void start();
    void setPollingInterval(int interval);
    void processFilesOnce();

private slots:
    void processFiles();

private:
    QString workingDir;
    QString inputMask;
    bool deleteInput;
    bool overwriteFiles;
    quint64 xorValue;
    int pollingInterval;
    QTimer *timer;
};

#endif
