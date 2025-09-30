#include "../include/Client.h"
#include <iostream>
#include <cstring> // strerror

Client::Client(int socketFd, const std::vector<char>& data)
    : fd(socketFd), buffer(data) {}

int Client::getFd() const {
    return fd;
}

bool Client::hasData() const {
    return writeOffset < buffer.size();
}

bool Client::sendData() {
    // Si le buffer est vide mais qu'il y a une file d'attente, on la swap
    if (buffer.empty() && !sendQueue.empty()) {
        buffer.swap(sendQueue);
        writeOffset = 0;
    }

    while (hasData()) {
        ssize_t sent = send(fd,
                            buffer.data() + writeOffset,
                            static_cast<int>(buffer.size() - writeOffset),
                            0);

        if (sent > 0) {
            writeOffset += sent;
        }
#ifdef _WIN32
        else if (sent == SOCKET_ERROR && (WSAGetLastError() == WSAEWOULDBLOCK)) {
            return true; // réessayer plus tard
        }
#else
        else if (sent < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            return true; // réessayer plus tard
        }
#endif
        else {
#ifdef _WIN32
            std::cerr << "Erreur send() fd=" << fd
                      << ": " << WSAGetLastError() << "\n";
#else
            std::cerr << "Erreur send() fd=" << fd
                      << ": " << strerror(errno) << "\n";
#endif
            return false;
        }
    }

    // Tout a été envoyé, on réinitialise
    if (writeOffset == buffer.size()) {
        buffer.clear();
        writeOffset = 0;
    }

    return true;
}

void Client::queueData(const std::vector<char>& data) {
    sendQueue.insert(sendQueue.end(), data.begin(), data.end());
}

Client::~Client() {
    CLOSESOCKET(fd);
}
