/* webserver.c : GET / POST / CGI 를 지원하는 간단한 웹서버 (요청마다 fork)
   사용법: ./webserver [포트]   (기본 8080) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/wait.h>

#define BUFSZ 8192

void send_error(int sock, int code, char *msg)
{
    char buf[512];
    int n = snprintf(buf, sizeof(buf),
        "HTTP/1.0 %d %s\r\nContent-Type: text/html\r\n\r\n"
        "<html><body><h1>%d %s</h1></body></html>\n", code, msg, code, msg);
    write(sock, buf, n);
}

char *get_type(char *path)
{
    char *ext = strrchr(path, '.');
    if (ext == NULL) return "text/plain";
    if (strcmp(ext, ".html") == 0) return "text/html; charset=utf-8";
    if (strcmp(ext, ".jpg") == 0) return "image/jpeg";
    if (strcmp(ext, ".png") == 0) return "image/png";
    return "text/plain";
}

void send_file(int sock, char *path)
{
    char buf[BUFSZ];
    int fd, n;

    fd = open(path, O_RDONLY);
    if (fd == -1) {
        send_error(sock, 404, "Not Found");
        return;
    }
    n = snprintf(buf, sizeof(buf),
        "HTTP/1.0 200 OK\r\nContent-Type: %s\r\n\r\n", get_type(path));
    write(sock, buf, n);
    while ((n = read(fd, buf, BUFSZ)) > 0)
        write(sock, buf, n);
    close(fd);
}

void run_cgi(int sock, char *method, char *path, char *query, char *body, int blen)
{
    int p[2];
    char len[16];
    pid_t pid;

    if (access(path, X_OK) != 0) {
        send_error(sock, 404, "Not Found");
        return;
    }
    pipe(p);
    pid = fork();
    if (pid == 0) {
        dup2(p[0], 0);
        dup2(sock, 1);
        close(p[1]);
        sprintf(len, "%d", blen);
        setenv("REQUEST_METHOD", method, 1);
        setenv("QUERY_STRING", query ? query : "", 1);
        setenv("CONTENT_LENGTH", len, 1);
        write(1, "HTTP/1.0 200 OK\r\n", 17);  
        execl(path, path, NULL);
        perror("execl");
        exit(1);
    }
    close(p[0]);
    if (blen > 0)
        write(p[1], body, blen);
    close(p[1]);
    waitpid(pid, NULL, 0);
}

void handle(int sock)
{
    char buf[BUFSZ + 1], method[16], url[512], path[600];
    char *query, *body, *cl;
    int n, total = 0, blen = 0, hlen;

    while (total < BUFSZ) {
        n = read(sock, buf + total, BUFSZ - total);
        if (n <= 0) break;
        total += n;
        buf[total] = '\0';
        if (strstr(buf, "\r\n\r\n")) break;
    }
    if (total == 0) return;
    buf[total] = '\0';

    sscanf(buf, "%15s %511s", method, url);
    printf("[요청] %s %s\n", method, url);

    body = strstr(buf, "\r\n\r\n");
    if (body == NULL) {
        send_error(sock, 400, "Bad Request");
        return;
    }
    body += 4;
    hlen = body - buf;

    cl = strcasestr(buf, "Content-Length:");
    if (cl) blen = atoi(cl + 15);
    if (blen > BUFSZ - hlen) blen = BUFSZ - hlen;
    while (total - hlen < blen) {
        n = read(sock, buf + total, blen - (total - hlen));
        if (n <= 0) break;
        total += n;
    }
    buf[total] = '\0';

    query = strchr(url, '?');
    if (query) *query++ = '\0';

    if (strstr(url, "..")) {
        send_error(sock, 403, "Forbidden");
        return;
    }
    if (strcmp(url, "/") == 0)
        strcpy(url, "/index.html");
    snprintf(path, sizeof(path), ".%s", url);

    if (strncmp(url, "/cgi-bin/", 9) == 0)
        run_cgi(sock, method, path, query, body, blen);
    else if (strcmp(method, "GET") == 0)
        send_file(sock, path);
    else
        send_error(sock, 501, "Not Implemented");
}

int main(int argc, char *argv[])
{
    int ssock, csock, port = 8080, opt = 1;
    struct sockaddr_in saddr, caddr;
    socklen_t alen = sizeof(caddr);

    if (argc == 2) port = atoi(argv[1]);
    signal(SIGCHLD, SIG_IGN);     

    ssock = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(ssock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);
    saddr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(ssock, (struct sockaddr *)&saddr, sizeof(saddr)) == -1) {
        perror("bind");
        exit(1);
    }
    listen(ssock, 10);
    setbuf(stdout, NULL);
    printf("[웹서버] http://localhost:%d 에서 실행 중\n", port);

    while (1) {
        csock = accept(ssock, (struct sockaddr *)&caddr, &alen);
        if (csock == -1) continue;
        if (fork() == 0) {         
            close(ssock);
            signal(SIGCHLD, SIG_DFL);
            handle(csock);
            close(csock);
            exit(0);
        }
        close(csock);
    }
    return 0;
}
