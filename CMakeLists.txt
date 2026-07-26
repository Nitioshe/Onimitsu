cmake_minimum_required(VERSION 3.16)

project(ONIMITSU C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

#
# Includes communs
#

include_directories(

    shared/include
    server/include
    client/include
)



#
# ONIMITSU SERVER
#

add_executable(
    onimitsu_server


    server/src/main.c
    server/src/server.c
    server/src/client.c
    server/src/client_manager.c
    server/src/dispatcher.c
    server/src/handlers.c
    server/src/server_config.c
    server/src/boot.c


    shared/src/network.c
    shared/src/packet.c
    shared/src/protocol.c
)



target_link_libraries(
    onimitsu_server

    pthread
)



#
# ONIMITSU CLIENT
#

add_executable(
    onimitsu_client


    client/src/main.c
    client/src/client.c
    client/src/ui.c
    client/src/terminal.c
    client/src/config.c


    shared/src/network.c
    shared/src/packet.c
    shared/src/protocol.c
)



target_link_libraries(
    onimitsu_client

    pthread
)

#
# Configuration files
#

file(COPY

    client/config

    DESTINATION ${CMAKE_BINARY_DIR}/client

)


file(COPY

    server/config

    DESTINATION ${CMAKE_BINARY_DIR}/server

)

# Installation des binaires

install(
    TARGETS
        onimitsu_client
        onimitsu_server

    RUNTIME DESTINATION bin
)


# Installation configuration

install(
    DIRECTORY
        client/config/

    DESTINATION
        /etc/onimitsu

)


install(
    DIRECTORY
        server/config/

    DESTINATION
        /etc/onimitsu

)