#pragma once

#include <vector>
#include <cstddef> // pour size_t
#include <cerrno>

#ifdef _WIN32
    #include <winsock2.h>   // send(), closesocket()
    #pragma comment(lib, "ws2_32.lib")
    #define CLOSESOCKET closesocket
#else
    #include <unistd.h>     // close()
    #include <sys/socket.h> // send()
    #define CLOSESOCKET close
#endif

class Client {
private:
    int fd;                        // Descripteur du socket
    std::vector<char> buffer;      // Données à envoyer
    size_t writeOffset = 0;        // Position actuelle dans le buffer
    std::vector<char> sendQueue;   // File d'attente des futurs envois

public:
    Client(int socketFd, const std::vector<char>& data);

    int getFd() const;
    bool hasData() const;
    bool sendData();
    void queueData(const std::vector<char>& data);

    ~Client();
};