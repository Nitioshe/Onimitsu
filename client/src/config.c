#include "../include/config.h"


#include <stdio.h>
#include <string.h>


int config_load(
    ClientConfig *config)
{
    strcpy(config->host,
           DEFAULT_HOST);


    config->port =
        DEFAULT_PORT;



    FILE *file =
        fopen(CONFIG_FILE,
              "r");


    if(!file)
        return -1;



    char line[128];


    while(fgets(line,
                sizeof(line),
                file))
    {

        if(strncmp(line,
                   "host=",
                   5) == 0)
        {
            sscanf(line + 5,
                   "%63s",
                   config->host);
        }


        if(strncmp(line,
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

int config_save(ClientConfig *config)
{
    FILE *file =
        fopen(CONFIG_FILE, "w");

    if(!file)
        return -1;

    fprintf(file,
            "[SERVER]\n\n");

    fprintf(file,
            "host=%s\n",
            config->host);

    fprintf(file,
            "port=%d\n",
            config->port);

    fclose(file);

    return 0;
}