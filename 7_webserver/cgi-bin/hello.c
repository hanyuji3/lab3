/* cgi-bin/hello.c : CGI 프로그램 (GET 은 QUERY_STRING, POST 는 표준입력으로 데이터 받음) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char *method = getenv("REQUEST_METHOD");
    char *query = getenv("QUERY_STRING");
    char *len = getenv("CONTENT_LENGTH");
    char data[1024] = "";
    int n = 0;

    if (method && strcmp(method, "POST") == 0 && len) {
        n = atoi(len);
        if (n > 1023) n = 1023;
        n = fread(data, 1, n, stdin);
        data[n] = '\0';
    } else if (query) {
        strncpy(data, query, 1023);
    }

    printf("Content-Type: text/html; charset=utf-8\r\n\r\n");
    printf("<html><body>\n");
    printf("<h2>CGI 실행 결과</h2>\n");
    printf("<p>요청 방식: %s</p>\n", method ? method : "");
    printf("<p>받은 데이터: %s</p>\n", data);
    printf("<a href=\"/\">처음으로</a>\n");
    printf("</body></html>\n");
    return 0;
}
