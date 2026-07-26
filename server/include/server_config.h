#ifndef SERVER_CONFIG_H
#define SERVER_CONFIG_H


#include "../../shared/include/config.h"

#define DEFAULT_SERVER_HOST "0.0.0.0"

#define DEFAULT_SERVER_PORT ONIMITSU_PORT

typedef struct
{
    char host[64];
    int port;

} ServerConfig;

int server_config_load(ServerConfig *config);

#endif