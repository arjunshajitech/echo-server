#include <cstring>
#include <iostream>
#include <arpa/inet.h>

using namespace std;

int main(int arg, char **args) {
    if (arg < 2) {
        cerr << "Usage: " << args[0] << " <port>" << std::endl;
        return 1;
    }

    int port = atoi(args[1]);

    //1. socket
    //2. bind
    //3. listen
    //4. accept
    //5. recv
    //6. send
    //7. goto 5
    //8. close

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        cerr << "Socket creation failed." << std::endl;
        return 1;
    }

    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(port);

    int bind_value = bind(sock, (struct sockaddr *) &address, sizeof(address));
    if (bind_value < 0) {
        cerr << "Bind failed." << std::endl;
        return 1;
    }

    int listen_value = listen(sock, 1);
    if (listen_value < 0) {
        cerr << "Listen failed." << std::endl;
        return 1;
    }

    struct sockaddr_in remote_address;
    memset(&remote_address, 0, sizeof(remote_address));
    socklen_t remote_addrlen = sizeof(remote_address);

    cout << "Waiting for connection" << endl;
    int client_socket = accept(sock, (struct sockaddr *) &remote_address, &remote_addrlen);

    string client_ip = inet_ntoa(remote_address.sin_addr);
    int remote_port = ntohs(remote_address.sin_port);

    cout << "Accepted connection @ " << client_ip << ":" << remote_port << endl;

    int BUFFERLEN = 1024;
    char buffer[BUFFERLEN];

    while (true) {
        memset(buffer, 0, BUFFERLEN);

        int byte_received = recv(client_socket, buffer, BUFFERLEN - 1, 0);
        if (byte_received < 0) {
            return 1;
        }
        if (byte_received == 0) {
            cout << "Client @ " << client_ip << ":" << remote_port << " has disconnected" << endl;
            break;
        }

        if (buffer[byte_received - 1] == '\n') {
            buffer[byte_received - 1] = 0;
        }

        cout << "Client sent: " << buffer << endl;

        string sent_message = "Server response: " + string(buffer) + "\n";
        int bytes_sent = send(client_socket, sent_message.c_str(), sent_message.length(), 0);
        if (bytes_sent < 0) {
            return 1;
        }
    }

    cout << "Shutting down..." << endl;
    shutdown(client_socket, SHUT_RDWR);
}
