#ifndef CLIENT_H
#define CLIENT_H

#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define USERNAME_LENGTH 32


typedef struct Server Server;

typedef struct Client
{
    int socket;
    struct sockaddr_in address;

    pthread_t thread;

    char username[USERNAME_LENGTH];
    int authenticated;

    time_t connected_time;
    time_t last_activity;

    Server *server;

} Client;

void *client_thread(void *arg);

#endif