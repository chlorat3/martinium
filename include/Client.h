#pragma once

#include <vector>

class Client {
private:
    int fd;                       // Descripteur du socket
    std::vector<char> buffer;     // Données à envoyer
    size_t writeOffset = 0;       // Position actuelle dans le buffer

public:
    Client(int socketFd, const std::vector<char>& data);

    int getFd() const;
    bool hasData() const;
    bool sendData();
    ~Client();
};
