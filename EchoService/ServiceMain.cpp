#include "Service.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#pragma comment(lib, "Ws2_32.lib")

SERVICE_STATUS g_ServiceStatus = {};
SERVICE_STATUS_HANDLE g_StatusHandle = NULL;
BOOL g_Running = TRUE;

void StartTcpServer();

// =====================================================
int wmain()
{
    SERVICE_TABLE_ENTRY ServiceTable[] = {
        { (LPWSTR)SERVICE_NAME, (LPSERVICE_MAIN_FUNCTION)ServiceMain },
        { NULL, NULL }
    };

    StartServiceCtrlDispatcher(ServiceTable);
    return 0;
}

// =====================================================
void WINAPI ServiceMain(DWORD argc, LPTSTR* argv)
{
    g_StatusHandle = RegisterServiceCtrlHandler(SERVICE_NAME, ServiceCtrlHandler);

    g_ServiceStatus.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    g_ServiceStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP;

    ReportSvcStatus(SERVICE_START_PENDING, NO_ERROR, 3000);

    ReportSvcStatus(SERVICE_RUNNING, NO_ERROR, 0);

    OutputDebugString(L"[SERVICE] Running...\n");

    StartTcpServer();

    ReportSvcStatus(SERVICE_STOPPED, NO_ERROR, 0);
}

// =====================================================
void WINAPI ServiceCtrlHandler(DWORD ctrl)
{
    switch (ctrl)
    {
    case SERVICE_CONTROL_STOP:
        g_Running = FALSE;
        ReportSvcStatus(SERVICE_STOP_PENDING, NO_ERROR, 0);
        break;
    }
}

// =====================================================
void ReportSvcStatus(DWORD currentState, DWORD win32ExitCode, DWORD waitHint)
{
    g_ServiceStatus.dwCurrentState = currentState;
    g_ServiceStatus.dwWin32ExitCode = win32ExitCode;
    g_ServiceStatus.dwWaitHint = waitHint;

    SetServiceStatus(g_StatusHandle, &g_ServiceStatus);
}
