#ifndef CONFIG_H
#define CONFIG_H

#define ONIMITSU_VERSION "0.1.1"

/*
 * Config chemin
 */
#define ONIMITSU_CONFIG_PATH "/etc/onimitsu/"
#define SERVER_CONFIG_FILE ONIMITSU_CONFIG_PATH "server.conf"

#define CLIENT_CONFIG_FILE ONIMITSU_CONFIG_PATH "client.conf"

/*
 * Protocol configuration
 */

#define PROTOCOL_VERSION       1

/*
 * Network limits
 */

#define MAX_USERNAME_LENGTH    32
#define MAX_ROOM_LENGTH        32
#define MAX_PAYLOAD_LENGTH     1024

/*
 * Default network values
 */

#define ONIMITSU_PORT          4242

/*
 * Server limits
 */

#define MAX_CLIENTS            64

#define PROTOCOL_VERSION 1

#endif