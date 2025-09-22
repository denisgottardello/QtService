#ifndef QCMAINCLASS_H
#define QCMAINCLASS_H

#include "qckeyboard.h"
#include "QDateTime"
#include "QDebug"
#include "QDir"
#include "QFile"
#include "QTimer"

class QCMainClass : public QObject
{
    Q_OBJECT

public:
    QCMainClass(QObject *parent, bool RunAsConsole);
    ~QCMainClass();

private slots:
    void OnData(QString Data);
    void TimerTimeout();

private:
    bool RunAsConsole= false;
    QTimer Timer;
    void UpdateLog(QString Log);

};

#endif // QCMAINCLASS_H
