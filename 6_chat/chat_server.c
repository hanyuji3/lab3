/* chat_server.c : select 를 이용한 다중 클라이언트 채팅 서버 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

#define PORT 5050
#define BUFSZ 512

int main(void)
{
    int ssock, csock, maxfd, fd, i, len, opt = 1;
    struct sockaddr_in saddr, caddr;
    socklen_t alen = sizeof(caddr);
    fd_set allfds, readfds;
    char buf[BUFSZ];

    ssock = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(ssock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(ssock, (struct sockaddr *)&saddr, sizeof(saddr)) == -1) {
        perror("bind");
        exit(1);
    }
    listen(ssock, 5);

    FD_ZERO(&allfds);
    FD_SET(ssock, &allfds);
    maxfd = ssock;
    setbuf(stdout, NULL);
    printf("[서버] 채팅 서버 시작 (포트 %d)\n", PORT);

    while (1) {
        readfds = allfds;
        if (select(maxfd + 1, &readfds, NULL, NULL, NULL) < 0) {
            perror("select");
            exit(1);
        }
        for (fd = 0; fd <= maxfd; fd++) {
            if (!FD_ISSET(fd, &readfds))
                continue;
            if (fd == ssock) {             
                csock = accept(ssock, (struct sockaddr *)&caddr, &alen);
                FD_SET(csock, &allfds);
                if (csock > maxfd)
                    maxfd = csock;
                printf("[서버] 접속: fd=%d (%s)\n", csock, inet_ntoa(caddr.sin_addr));
            } else {                        
                len = recv(fd, buf, BUFSZ - 1, 0);
                if (len <= 0) {
                    printf("[서버] 퇴장: fd=%d\n", fd);
                    close(fd);
                    FD_CLR(fd, &allfds);
                } else {
                    buf[len] = '\0';
                    printf("[서버] 전달: %s", buf);
                    for (i = 0; i <= maxfd; i++)   
                        if (FD_ISSET(i, &allfds) && i != ssock && i != fd)
                            send(i, buf, len, 0);
                }
            }
        }
    }
    close(ssock);
    return 0;
}
