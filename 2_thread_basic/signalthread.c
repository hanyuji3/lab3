/* signalthread.c : 시그널 전용 쓰레드가 sigwait 로 SIGINT 처리 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
sigset_t sset;     
int completed;

void *signal_thread(void *arg)
{
    int signo;
    int count = 0;

    while (1) {
        sigwait(&sset, &signo);
        if (signo == SIGINT) {
            printf("시그널 스레드: SIGINT %d\n", ++count);
            if (count >= 3) {
                pthread_mutex_lock(&mutex);
                completed = 1;
                pthread_mutex_unlock(&mutex);
                break;
            }
        }
    }
    return arg;
}

int main(int argc, char *argv[])
{
    pthread_t tid;
    int arg, status;

    if (argc < 2) {
        fprintf(stderr, "사용법: signalthread [시간(초)]\n");
        exit(1);
    }
    arg = atoi(argv[1]);

    sigemptyset(&sset);
    sigaddset(&sset, SIGINT);
    status = pthread_sigmask(SIG_BLOCK, &sset, NULL);
    if (status != 0) {
        fprintf(stderr, "시그널 마스크 설정 오류\n");
        exit(1);
    }
    status = pthread_create(&tid, NULL, signal_thread, NULL);
    if (status != 0) {
        fprintf(stderr, "스레드 생성 오류: %d\n", status);
        exit(1);
    }
    while (1) {
        sleep(arg);
        pthread_mutex_lock(&mutex);
        printf("메인 스레드: 뮤텍스 잠금\n");
        if (completed)
            break;
        pthread_mutex_unlock(&mutex);
    }
    pthread_mutex_unlock(&mutex);
    pthread_join(tid, NULL);
    return 0;
}
