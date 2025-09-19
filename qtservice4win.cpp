#include "qtservice4win.h"

QCMainClass *pQCMainClass= nullptr;
static char **Argv= nullptr;
static int Argc= 0;
static LPWSTR ServiceName= nullptr;
static SERVICE_STATUS ServiceStatus= {};
static SERVICE_STATUS_HANDLE StatusHandle= nullptr;
static void WINAPI ServiceCtrlHandler(DWORD CtrlCode);
static void WINAPI ServiceMain(DWORD argc, LPWSTR *argv);

std::vector<std::string> ConvertWideArgs(DWORD dwArgc, LPWSTR *lpszArgv) {
    std::vector<std::string> Result;
    for (DWORD count= 0; count< dwArgc; count++) {
        int Size= WideCharToMultiByte(CP_UTF8, 0, lpszArgv[count], -1, nullptr, 0, nullptr, nullptr);
        std::string arg(Size, 0);
        WideCharToMultiByte(CP_UTF8, 0, lpszArgv[count], -1, &arg[0], Size, nullptr, nullptr);
        Result.push_back(arg);
    }
    return Result;
}

void WINAPI ServiceCtrlHandler(DWORD CtrlCode) {
    if (CtrlCode== SERVICE_CONTROL_STOP) {
        ServiceStatus.dwCurrentState= SERVICE_STOPPED;
        SetServiceStatus(StatusHandle, &ServiceStatus);
        delete pQCMainClass;
        QCoreApplication::quit();
    }
}

void WINAPI ServiceMain(DWORD argc, LPWSTR *argv) {
    StatusHandle= RegisterServiceCtrlHandlerW(ServiceName, ServiceCtrlHandler);
    if (StatusHandle) {
        ServiceStatus.dwCheckPoint= 0;
        ServiceStatus.dwControlsAccepted= SERVICE_ACCEPT_STOP;
        ServiceStatus.dwCurrentState= SERVICE_RUNNING;
        ServiceStatus.dwServiceSpecificExitCode= 0;
        ServiceStatus.dwServiceType= SERVICE_WIN32_OWN_PROCESS;
        ServiceStatus.dwWaitHint= 0;
        ServiceStatus.dwWin32ExitCode= NO_ERROR;
        SetServiceStatus(StatusHandle, &ServiceStatus);
        std::vector<std::string> VArgs= ConvertWideArgs(argc, argv);
        std::vector<char*> argv;
        for (std::string &Temp : VArgs) argv.push_back(const_cast<char*>(Temp.c_str()));
        int argc= static_cast<int>(argv.size());
        QCoreApplication app(argc, argv.data());
        pQCMainClass= new QCMainClass();
        app.exec();
    }
}

QtService4Win::QtService4Win(int argc, char *argv[], QString Description) {
    Argc= argc;
    Argv= argv;
    QDir::setCurrent(QCoreApplication::applicationDirPath());
    std::wstring Temp= Description.toStdWString();
    ServiceName= const_cast<LPWSTR>(Temp.c_str());
}

void QtService4Win::run() {
    SERVICE_TABLE_ENTRYW ServiceTable[]= {
        { ServiceName, (LPSERVICE_MAIN_FUNCTIONW)ServiceMain }, { nullptr, nullptr }
    };
    if (!StartServiceCtrlDispatcherW(ServiceTable)) qCritical() << tr("Error starting the service dispatcher.");
}

