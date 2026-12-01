/* tcp_server.c : TCP 에코 서버 (받은 문자열을 그대로 돌려줌) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 3490

int main(void)
{
    int ssock, csock, n, opt = 1;
    struct sockaddr_in saddr, caddr;
    socklen_t len = sizeof(caddr);
    char buf[256];

    if ((ssock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }
    setsockopt(ssock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = INADDR_ANY;
    if (bind(ssock, (struct sockaddr *)&saddr, sizeof(saddr)) == -1) {
        perror("bind");
        exit(1);
    }

    listen(ssock, 5);
    printf("[서버] %d번 포트에서 대기 중\n", PORT);

    while (1) {
        csock = accept(ssock, (struct sockaddr *)&caddr, &len);
        if (csock == -1) {
            perror("accept");
            continue;
        }
        printf("[서버] 연결됨: %s\n", inet_ntoa(caddr.sin_addr));

        n = recv(csock, buf, sizeof(buf) - 1, 0);
        if (n > 0) {
            buf[n] = '\0';
            printf("[서버] 받은 메시지: %s\n", buf);
            send(csock, buf, n, 0);
        }
        close(csock);
        printf("[서버] 연결 종료\n");
    }
    close(ssock);
    return 0;
}
