#include "SocketBase.h"

SocketBase::SocketBase()
{
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0)
    {
        cout << "Winsock start error\n";
        exit(1);
    }

    currentSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (currentSocket == INVALID_SOCKET)
    {
        cout << "Socket creation failed\n";
        WSACleanup();
        exit(2);
    }
}

SocketBase::~SocketBase()
{
    WSACleanup();
}

bool SocketBase::sendMessage(char* text)
{
    send(currentSocket, text, strlen(text), 0);
    return true;
}

bool SocketBase::receiveMessage(char* buffer, int size)
{
    int result = recv(currentSocket, buffer, size, 0);

    if (result <= 0)
    {
        return false;
    }

    buffer[result] = '\0';

    return true;
}

void SocketBase::disconnect()
{
    closesocket(currentSocket);
}

void ServerSide::createServer(int port)
{
    address.sin_family = AF_INET;
    address.sin_port = htons(port);

    inet_pton(AF_INET, "0.0.0.0", &address.sin_addr);

    if (bind(currentSocket,
        (SOCKADDR*)&address,
        sizeof(address)) == SOCKET_ERROR)
    {
        cout << "Bind error\n";
        exit(3);
    }

    listen(currentSocket, 1);

    cout << "Waiting for client...\n";

    SOCKET clientSocket =
        accept(currentSocket, NULL, NULL);

    currentSocket = clientSocket;
}

void ServerSide::waitClient()
{
    cout << "Client connected\n";
}

void ClientSide::connectServer(const char* ip, int port)
{
    address.sin_family = AF_INET;
    address.sin_port = htons(port);

    inet_pton(AF_INET, ip, &address.sin_addr);

    if (connect(currentSocket,
        (SOCKADDR*)&address,
        sizeof(address)) == SOCKET_ERROR)
    {
        cout << "Connection failed\n";
        exit(4);
    }
}