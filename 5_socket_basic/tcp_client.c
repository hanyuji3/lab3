/* tcp_client.c : TCP 에코 클라이언트  사용법: ./tcp_client <IP> <메시지> */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 3490

int main(int argc, char *argv[])
{
    int sock, n;
    struct sockaddr_in saddr;
    char buf[256];

    if (argc != 3) {
        fprintf(stderr, "사용법: %s <IP> <메시지>\n", argv[0]);
        exit(1);
    }

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = inet_addr(argv[1]);
    if (connect(sock, (struct sockaddr *)&saddr, sizeof(saddr)) == -1) {
        perror("connect");
        exit(1);
    }

    send(sock, argv[2], strlen(argv[2]), 0);
    printf("[클라이언트] 보낸 메시지: %s\n", argv[2]);

    n = recv(sock, buf, sizeof(buf) - 1, 0);
    if (n > 0) {
        buf[n] = '\0';
        printf("[클라이언트] 돌아온 메시지: %s\n", buf);
    }

    close(sock);
    return 0;
}
