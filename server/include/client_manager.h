#ifndef CLIENT_MANAGER_H
#define CLIENT_MANAGER_H

#include <pthread.h>

#include "client.h"
#include "../../shared/include/packet.h"
#include "../../shared/include/config.h"



typedef struct
{
    Client *clients[MAX_CLIENTS];

    int count;

    pthread_mutex_t mutex;

} ClientManager;


/*
 * Initialisation
 */
void client_manager_init(ClientManager *manager);


/*
 * Ajouter un client
 */
int client_manager_add(
    ClientManager *manager,
    Client *client);


/*
 * Retirer un client
 */
void client_manager_remove(
    ClientManager *manager,
    Client *client);


/*
 * Chercher un utilisateur
 */
Client *client_manager_find(
    ClientManager *manager,
    const char *username);


/*
 * Envoyer à tout le monde
 */
void client_manager_broadcast(
    ClientManager *manager,
    const Packet *packet);


#endif