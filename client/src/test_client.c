#include "../../shared/include/network.h"
#include "../../shared/include/packet.h"

#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>


int main()
{
    int sock = socket(AF_INET,
                      SOCK_STREAM,
                      0);


    struct sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(4242);

    inet_pton(AF_INET,
              "127.0.0.1",
              &server.sin_addr);


    if(connect(sock,
              (struct sockaddr *)&server,
              sizeof(server)) < 0)
    {
        perror("connect");
        return 1;
    }

    Packet packet;


    packet_make_login(&packet, "Julith");


    send_packet(sock, &packet);


    printf("Connected to Onimitsu.\n");
    printf("Press ENTER to disconnect.\n");


    getchar();

    Packet disconnect;

    packet_make_disconnect(&disconnect, "Julith");


    send_packet(sock, &disconnect);

    close(sock);

    return 0;
}