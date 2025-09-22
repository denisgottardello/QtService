#include "qcmainclass.h"

QCMainClass::QCMainClass(QObject *parent, bool RunAsConsole) {
    this->RunAsConsole= RunAsConsole;
    if (RunAsConsole) {
        QCKeyboard *Keyboard= new QCKeyboard(parent);
        connect(Keyboard, SIGNAL(OnData(QString)), this, SLOT(OnData(QString)));
    }
    connect(&Timer, SIGNAL(timeout()), this, SLOT(TimerTimeout()));
    Timer.start(1000);
    UpdateLog("QCMainClass::QCMainClass()");
}

QCMainClass::~QCMainClass() {
    UpdateLog("QCMainClass::~QCMainClass()");
}

void QCMainClass::OnData(QString Data) {
    if (Data.compare("q", Qt::CaseInsensitive)== 0) {
        QCoreApplication::instance()->quit();
    }
}

void QCMainClass::TimerTimeout() {
    UpdateLog("run...");
}

void QCMainClass::UpdateLog(QString Log) {
    QFile FileLog(QDateTime::currentDateTime().toString("yyyyMMdd")+ ".log");
    if (FileLog.open(QIODevice::Append)) {
        FileLog.write(QString(QDateTime::currentDateTime().toString("[hh:mm:ss] ")+ Log+ "\n").toLatin1());
        FileLog.close();
    }
    if (RunAsConsole) qDebug() << Log;
}
