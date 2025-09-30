#ifndef SERVER_NETWORK_TYPE_H
#define SERVER_NETWORK_TYPE_H

typedef enum client_state {
    CONNECT = 0,
    STATUS,
    LOGIN,
    PLAY
} client_state;

#endif //SERVER_NETWORK_TYPE_H