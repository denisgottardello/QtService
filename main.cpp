#include "QTranslator"
#if defined(Q_OS_LINUX) || defined(Q_OS_MACOS)
    #include "signal.h"
    #include "sys/stat.h"
    #include "qcmainclass.h"
    #include "QCoreApplication"
    #include "unistd.h"
#else
    #include "qtservice4win.h"
#endif

#if defined(Q_OS_LINUX) || defined(Q_OS_MACOS)
    void SignalHandles(int Value) {
        if (Value== SIGSTOP) {
            qDebug() << ("QtServiceTest: stopping daemon SIGSTOP\n");
            QCoreApplication::instance()->quit();
        } else if (Value== SIGTERM) {
            qDebug() << ("QtServiceTest: stopping daemon SIGTERM\n");
            QCoreApplication::instance()->quit();
        } else if (Value== SIGUSR1) {
            qDebug() << ("QtServiceTest: stopping daemon SIGUSR1\n");
            QCoreApplication::instance()->quit();
        }
    }
#endif

int main(int argc, char *argv[]) {
    #if Q_OS_WIN
        bool RunAsConsole= false;
        QFileInfo FileInfo(argv[0]);
        QDir::setCurrent(FileInfo.absoluteDir().absolutePath());
        for (int count= 0; count< argc; count++) {
            if (QString(argv[count]).compare("-RunAsConsole")== 0) {
                RunAsConsole= true;
                break;
            }
        }
        if (RunAsConsole) {
            QCoreApplication CoreApplication(argc, argv);
            QTranslator Translator, Translator2;
            if (Translator.load("QtServiceTest_"+ QLocale::system().name(), ":/Translations")) CoreApplication.installTranslator(&Translator);
            if (Translator2.load("qt_"+ QLocale::system().name(), ":/Translations")) CoreApplication.installTranslator(&Translator2);
            QCMainClass MainClass(&CoreApplication, RunAsConsole);
            Q_UNUSED(MainClass);
            qDebug() << "QtService Test in console mode";
            return CoreApplication.exec();
        } else {
            QtService4Win Service4Win("QtService Test");
            return Service4Win.run();
        }
    #endif
    #if defined(Q_OS_LINUX) || defined(Q_OS_MACOS)
        bool RunAsService= false;
        for (int count= 0; count< argc; count++) {
            if (QString(argv[count]).compare("--AsService")== 0) {
                RunAsService= true;
                break;
            }
        }
        if (RunAsService) {
            if (argc> 0) {
                if (QDir::setCurrent(QFileInfo(argv[0]).absoluteDir().path())) {
                    #if defined(Q_OS_LINUX)
                        pid_t pid= fork();
                        if (pid< 0) exit(EXIT_FAILURE);
                        if (pid> 0) exit(EXIT_SUCCESS);
                        if (setsid()< 0) exit(EXIT_FAILURE);
                    #endif
                    signal(SIGSTOP, SignalHandles);
                    signal(SIGTERM, SignalHandles);
                    signal(SIGUSR1, SignalHandles);
                    #if defined(Q_OS_LINUX)
                        umask(0);
                    #endif
                } else return 0;
            } else return 0;
        }
        QCoreApplication CoreApplication(argc, argv);
        QTranslator Translator, Translator2;
        if (Translator.load("QtServiceTest_"+ QLocale::system().name(), ":/Translations")) CoreApplication.installTranslator(&Translator);
        if (Translator2.load("qt_"+ QLocale::system().name(), ":/Translations")) CoreApplication.installTranslator(&Translator2);
        QCMainClass MainClass(&CoreApplication, !RunAsService);
        Q_UNUSED(MainClass);
        if (RunAsService) qDebug() << "QtServiceTest in daemon mode";
        else {
            qDebug() << "QtServiceTest in console mode, other commands:";
            qDebug() << "--service to run in daemon mode";
        }
        return CoreApplication.exec();
    #endif
}
