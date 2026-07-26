#ifndef ONIMITSU_CONFIG_H
#define ONIMITSU_CONFIG_H


#define CONFIG_FILE "client/config/client.conf"


#define DEFAULT_HOST "127.0.0.1"
#define DEFAULT_PORT 4242


typedef struct
{
    char host[64];

    int port;

} ClientConfig;


int config_load(ClientConfig *config);

int config_save(ClientConfig *config);

#endif