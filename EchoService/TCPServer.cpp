//#define WIN32_LEAN_AND_MEAN
//#include <winsock2.h>
//#include <ws2tcpip.h>
//#include <windows.h>
//
//#pragma comment(lib, "Ws2_32.lib")
//
//extern BOOL g_Running;
//
//DWORD WINAPI ClientHandler(LPVOID lpParam);
//
//void StartTcpServer()
//{
//    WSADATA wsa;
//    WSAStartup(MAKEWORD(2, 2), &wsa);
//
//    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
//    BOOL opt = TRUE;
//    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));
//
//    sockaddr_in addr = {};
//    addr.sin_family = AF_INET;
//    addr.sin_port = htons(9999);
//    addr.sin_addr.s_addr = INADDR_ANY;
//
//    if (bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
//    {
//        OutputDebugStringA("[SERVICE] bind failed!\n");
//        closesocket(server);
//        WSACleanup();
//        return;
//    }
//
//    listen(server, SOMAXCONN);
//    OutputDebugStringA("[SERVICE] Listening on TCP 9999\n");
//
//    while (g_Running)
//    {
//        SOCKET client = accept(server, NULL, NULL);
//        if (client == INVALID_SOCKET)
//        {
//            Sleep(100);
//            continue;
//        }
//
//        OutputDebugStringA("[SERVICE] Client accepted\n");
//
//        // each client handled by thread
//        HANDLE h = CreateThread(NULL, 0, ClientHandler, (LPVOID)client, 0, NULL);
//        CloseHandle(h);
//    }
//
//    closesocket(server);
//    WSACleanup();
//}
//
//DWORD WINAPI ClientHandler(LPVOID lpParam)
//{
//    SOCKET client = (SOCKET)lpParam;
//    char buffer[1024];
//
//    while (true)
//    {
//        int bytes = recv(client, buffer, sizeof(buffer), 0);
//        if (bytes <= 0)
//            break;
//
//        send(client, buffer, bytes, 0);
//
//        OutputDebugStringA("[SERVICE] Echoed data\n");
//    }
//
//    closesocket(client);
//    OutputDebugStringA("[SERVICE] Client closed\n");
//    return 0;
//}



#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <stdio.h>

#pragma comment(lib, "Ws2_32.lib")

// Được khai báo bên ServiceMain.cpp
extern BOOL g_Running;

DWORD WINAPI ClientHandler(LPVOID lpParam);

void StartTcpServer()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        OutputDebugStringA("[SERVICE] WSAStartup failed!\n");
        return;
    }

    SOCKET server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server == INVALID_SOCKET)
    {
        OutputDebugStringA("[SERVICE] socket() failed!\n");
        WSACleanup();
        return;
    }

    BOOL opt = TRUE;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9999);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        OutputDebugStringA("[SERVICE] bind() failed!\n");
        closesocket(server);
        WSACleanup();
        return;
    }

    if (listen(server, SOMAXCONN) == SOCKET_ERROR)
    {
        OutputDebugStringA("[SERVICE] listen() failed!\n");
        closesocket(server);
        WSACleanup();
        return;
    }

    OutputDebugStringA("[SERVICE] Listening on TCP 9999\n");

    while (g_Running)
    {
        sockaddr_in caddr;
        int clen = sizeof(caddr);

        SOCKET client = accept(server, (sockaddr*)&caddr, &clen);
        if (client == INVALID_SOCKET)
        {
            Sleep(100);
            continue;
        }

        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(caddr.sin_addr), ip, INET_ADDRSTRLEN);

        char msg[256];
        DWORD tid = GetCurrentThreadId();

        sprintf_s(msg,
            "[SERVICE] Client accepted from %s:%d (main thread %lu)\n",
            ip, ntohs(caddr.sin_port), tid);

        OutputDebugStringA(msg);

        // tạo 1 thread riêng xử lý client
        CreateThread(NULL, 0, ClientHandler, (LPVOID)client, 0, NULL);
    }

    closesocket(server);
    WSACleanup();
    OutputDebugStringA("[SERVICE] Server shutdown.\n");
}

// ===========================================================================
// CLIENT HANDLER THREAD
// ===========================================================================

DWORD WINAPI ClientHandler(LPVOID lpParam)
{
    SOCKET client = (SOCKET)lpParam;
    char buffer[1024];

    DWORD tid = GetCurrentThreadId();
    char msg[128];
    sprintf_s(msg, "[SERVICE] Handler START (thread %lu)\n", tid);
    OutputDebugStringA(msg);

    while (true)
    {
        int bytes = recv(client, buffer, sizeof(buffer), 0);
        if (bytes <= 0)
            break;

        // echo lại
        send(client, buffer, bytes, 0);

        sprintf_s(msg, "[SERVICE] Thread %lu echoed %d bytes\n", tid, bytes);
        OutputDebugStringA(msg);
    }

    shutdown(client, SD_BOTH);
    closesocket(client);

    sprintf_s(msg, "[SERVICE] Handler END (thread %lu)\n", tid);
    OutputDebugStringA(msg);

    return 0;
}

