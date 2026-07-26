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