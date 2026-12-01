/* jointhread.c : pthread_join 으로 쓰레드 반환값 받기 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *join_thread(void *arg)
{
    pthread_exit(arg);    
}

int main(int argc, char *argv[])
{
    pthread_t tid;
    long arg;
    int status;
    void *result;

    if (argc < 2) {
        fprintf(stderr, "사용법: jointhread [숫자]\n");
        exit(1);
    }
    arg = atoi(argv[1]);

    status = pthread_create(&tid, NULL, join_thread, (void *)arg);
    if (status != 0) {
        fprintf(stderr, "Create thread: %d\n", status);
        exit(1);
    }
    status = pthread_join(tid, &result);
    if (status != 0) {
        fprintf(stderr, "Join thread: %d\n", status);
        exit(1);
    }
    return (int)(long)result;   
}
