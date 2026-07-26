#ifndef ONIMITSU_CLIENT_H
#define ONIMITSU_CLIENT_H


#include "../../shared/include/packet.h"

#include <pthread.h>


#define CLIENT_USERNAME_LENGTH 32


typedef struct
{
    int socket;

    char username[CLIENT_USERNAME_LENGTH];

    pthread_t receive_thread;

    int running;

    pthread_mutex_t terminal_mutex;

} OnimitsuClient;



int client_connect(
    OnimitsuClient *client,
    const char *host,
    int port);



void *client_receive_thread(
    void *arg);



int client_send_message(
    OnimitsuClient *client,
    const char *message);



#endif