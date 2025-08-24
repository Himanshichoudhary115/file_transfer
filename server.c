#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include "packet.h"

#define PORT 9090
#define MAX_PACKETS 1000

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in server_addr, client_addr;
    socklen_t addrlen = sizeof(client_addr);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
    printf("Selective Repeat UDP Server listening on port %d...\n", PORT);

    FILE *fp = fopen("output.txt", "wb");
    if (!fp) { perror("File open error"); exit(1); }

    int received[MAX_PACKETS] = {0};

    while (1) {
        Packet pkt;
        int n = recvfrom(sock, &pkt, sizeof(pkt), 0, (struct sockaddr*)&client_addr, &addrlen);
        if (n <= 0) break;

        if (!received[pkt.seq]) {
            fwrite(pkt.data, 1, pkt.size, fp);
            received[pkt.seq] = 1;
        }

        sendto(sock, &pkt.seq, sizeof(pkt.seq), 0, (struct sockaddr*)&client_addr, addrlen);

        if (pkt.size < BUFFER_SIZE) break; // Last packet
    }

    printf("File received successfully via SR.\n");
    fclose(fp);
    close(sock);
    return 0;
}
