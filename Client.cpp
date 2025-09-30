#include "Client.h"
#include <sys/socket.h>
#include <unistd.h>
#include <cerrno>

Client::Client(int socketFd, const std::vector<char>& data)
    : fd(socketFd), buffer(data) {}

int Client::getFd() const {
    return fd;
}

bool Client::hasData() const {
    return writeOffset < buffer.size();
}

bool Client::sendData() {
    while (hasData()) {
        ssize_t sent = send(fd,
                            buffer.data() + writeOffset,
                            buffer.size() - writeOffset,
                            0);

        if (sent > 0) {
            writeOffset += sent; // On avance dans le buffer
        } 
        else if (sent < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            return true;
        } 
        else {
            return false;
        }
    }

    if (writeOffset == buffer.size()) {
        buffer.clear();
        writeOffset = 0;
    }

    return true;
}

Client::~Client() {
    close(fd);
}
