#include "../include/server.h"
#include "../../shared/include/config.h"

int main(void)
{
    return server_start(ONIMITSU_PORT);
}