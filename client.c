#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include "packet.h"

#define PORT 9090

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in server_addr;
    socklen_t addrlen = sizeof(server_addr);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    FILE *fp = fopen("input.txt", "rb");
    if (!fp) { perror("File open error"); exit(1); }

    Packet pkt;
    int seq = 0;

    while (!feof(fp)) {
        pkt.seq = seq++;
        pkt.size = fread(pkt.data, 1, BUFFER_SIZE, fp);
        sendto(sock, &pkt, sizeof(pkt), 0, (struct sockaddr*)&server_addr, addrlen);

        int ack;
        recvfrom(sock, &ack, sizeof(ack), 0, NULL, NULL);
        // printf("ACK received for packet %d\n", ack);

        if (pkt.size < BUFFER_SIZE) break;
    }

    printf("File sent successfully via SR.\n");
    fclose(fp);
    close(sock);
    return 0;
}
