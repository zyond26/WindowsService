#pragma once 
#define WIN32_LEAN_AND_MEAN
#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#define SERVICE_NAME L"EchoService"

void WINAPI ServiceMain(DWORD argc, LPTSTR* argv);
void WINAPI ServiceCtrlHandler(DWORD ctrl);
void ReportSvcStatus(DWORD currentState, DWORD win32ExitCode, DWORD waitHint);
void StartTcpServer();
DWORD WINAPI ClientHandler(LPVOID lpParam);