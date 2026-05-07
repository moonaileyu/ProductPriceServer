#include <iostream>
#include <fstream>
#include <string>
#include "SocketBase.h"

using namespace std;

int calculateProducts(string fileName)
{
    ifstream file(fileName);

    if (!file.is_open())
    {
        cout << "Cannot open file\n";
        return -1;
    }

    string product;
    int price;

    int total = 0;

    while (file >> product >> price)
    {
        total += price;
    }

    file.close();

    return total;
}

int main()
{
    const int PORT = 30303;

    int mode;

    cout << "1 - Server\n";
    cout << "2 - Client\n";
    cin >> mode;

    char buffer[BUFFER_SIZE];

    if (mode == 1)
    {
        ServerSide server;

        server.createServer(PORT);
        server.waitClient();

        while (true)
        {
            if (!server.receiveMessage(buffer, BUFFER_SIZE))
            {
                break;
            }

            string command = buffer;

            if (command == "price")
            {
                int result =
                    calculateProducts("products.txt");

                string response =
                    "Total products price = "
                    + to_string(result);

                char sendBuffer[BUFFER_SIZE];

                strcpy_s(sendBuffer, response.c_str());

                server.sendMessage(sendBuffer);
            }

            if (command == "stop")
            {
                break;
            }
        }

        server.disconnect();
    }
    else
    {
        string ip;

        cout << "Input server ip: ";
        cin >> ip;

        ClientSide client;

        client.connectServer(ip.c_str(), PORT);

        while (true)
        {
            int choice;

            cout << "\n1 - Get total price\n";
            cout << "2 - Exit\n";

            cin >> choice;

            if (choice == 1)
            {
                char command[] = "price";

                client.sendMessage(command);

                client.receiveMessage(buffer, BUFFER_SIZE);

                cout << "\nServer answer:\n";
                cout << buffer << endl;
            }
            else
            {
                char command[] = "stop";

                client.sendMessage(command);

                break;
            }
        }

        client.disconnect();
    }

    return 0;
}