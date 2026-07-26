#include "../include/server_config.h"

#include <stdio.h>
#include <string.h>


int server_config_load(
    ServerConfig *config)
{
    if(config == NULL)
        return -1;


    /*
     * Valeurs par défaut
     */
    strncpy(config->host,
            DEFAULT_SERVER_HOST,
            sizeof(config->host) - 1);


    config->host[
        sizeof(config->host) - 1
    ] = '\0';


    config->port =
        DEFAULT_SERVER_PORT;



    FILE *file =
        fopen(SERVER_CONFIG_FILE,
              "r");


    /*
     * Si le fichier n'existe pas,
     * on garde les valeurs par défaut
     */
    if(file == NULL)
    {
        return 0;
    }



    char line[128];


    while(fgets(line,
                sizeof(line),
                file))
    {

        /*
         * Ignore commentaires
         */
        if(line[0] == '#')
            continue;



        /*
         * Lecture host
         */
        if(strncmp(line,
                   "host=",
                   5) == 0)
        {
            sscanf(line + 5,
                   "%63s",
                   config->host);
        }



        /*
         * Lecture port
         */
        else if(strncmp(line,
                        "port=",
                        5) == 0)
        {
            sscanf(line + 5,
                   "%d",
                   &config->port);
        }
    }



    fclose(file);


    return 0;
}