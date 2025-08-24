#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include "packet.h"

#define CLIENT_PORT 9091
#define SERVER_PORT 9090
#define BUFFER_SIZE 1024

int main() {
    int sock_recv = socket(AF_INET, SOCK_DGRAM, 0);
    int sock_send = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in relay_addr, client_addr, server_addr;
    socklen_t addrlen = sizeof(client_addr);

    relay_addr.sin_family = AF_INET;
    relay_addr.sin_addr.s_addr = INADDR_ANY;
    relay_addr.sin_port = htons(CLIENT_PORT);

    bind(sock_recv, (struct sockaddr*)&relay_addr, sizeof(relay_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    printf("Relay running...\n");

    while (1) {
        Packet pkt;
        int n = recvfrom(sock_recv, &pkt, sizeof(pkt), 0, (struct sockaddr*)&client_addr, &addrlen);
        if (n <= 0) break;

        // Simulate packet loss
        if (rand() % 10 < 2) continue;

        sendto(sock_send, &pkt, sizeof(pkt), 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
    }

    close(sock_recv);
    close(sock_send);
    return 0;
}
