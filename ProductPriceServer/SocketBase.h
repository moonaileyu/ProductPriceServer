#pragma once

#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "Ws2_32.lib")

using namespace std;

const int BUFFER_SIZE = 512;

class SocketBase
{
protected:
    WSADATA data;
    SOCKET currentSocket;
    sockaddr_in address;

public:
    SocketBase();
    ~SocketBase();

    bool sendMessage(char* text);
    bool receiveMessage(char* buffer, int size);

    void disconnect();
};

class ServerSide : public SocketBase
{
public:
    void createServer(int port);
    void waitClient();
};

class ClientSide : public SocketBase
{
public:
    void connectServer(const char* ip, int port);
};