#ifndef QTSERVICE4WIN_H
#define QTSERVICE4WIN_H

#include "qcmainclass.h"
#include "QCoreApplication"
#include "QDebug"
#include "Windows.h"

class QtService4Win : public QObject
{
    Q_OBJECT

public:
    QtService4Win(int argc, char *argv[], QString Description);
    void run();

private:

};

#endif // QTSERVICE4WIN_H
