
#include "client.h"

#ifndef ONIMITSU_CONFIG_H
#define ONIMITSU_CONFIG_H


#define CONFIG_FILE "client/config/client.conf"


#define DEFAULT_HOST "127.0.0.1"
#define DEFAULT_PORT 4242



typedef struct
{
    char host[64];

    int port;

    char username[MAX_USERNAME_LENGTH];

} ClientConfig;


int config_load(ClientConfig *config, const char *filename);

int config_save(ClientConfig *config, const char *filename);

#endif