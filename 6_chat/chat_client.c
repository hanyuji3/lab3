/* chat_client.c : select 로 키보드와 소켓을 동시에 감시하는 채팅 클라이언트
   사용법: ./chat_client <IP> <이름> */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 5050
#define BUFSZ 512

int main(int argc, char *argv[])
{
    int sock, n;
    struct sockaddr_in saddr;
    fd_set fds;
    char buf[BUFSZ], msg[BUFSZ + 64];

    if (argc != 3) {
        fprintf(stderr, "사용법: %s <IP> <이름>\n", argv[0]);
        exit(1);
    }
    sock = socket(AF_INET, SOCK_STREAM, 0);
    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = inet_addr(argv[1]);
    if (connect(sock, (struct sockaddr *)&saddr, sizeof(saddr)) == -1) {
        perror("connect");
        exit(1);
    }
    printf("[%s] 채팅방 입장 (종료: /q)\n", argv[2]);

    while (1) {
        FD_ZERO(&fds);
        FD_SET(0, &fds);        /* 키보드 */
        FD_SET(sock, &fds);     /* 소켓 */
        if (select(sock + 1, &fds, NULL, NULL, NULL) < 0) {
            perror("select");
            break;
        }
        if (FD_ISSET(0, &fds)) {               /* 내가 입력 */
            if (fgets(buf, BUFSZ, stdin) == NULL)
                break;
            if (strncmp(buf, "/q", 2) == 0)
                break;
            n = snprintf(msg, sizeof(msg), "[%s] %s", argv[2], buf);
            send(sock, msg, n, 0);
        }
        if (FD_ISSET(sock, &fds)) {            /* 다른 사람 메시지 */
            n = recv(sock, buf, BUFSZ - 1, 0);
            if (n <= 0) {
                printf("서버 연결 끊김\n");
                break;
            }
            buf[n] = '\0';
            printf("%s", buf);
            fflush(stdout);
        }
    }
    close(sock);
    printf("[%s] 채팅방 퇴장\n", argv[2]);
    return 0;
}
