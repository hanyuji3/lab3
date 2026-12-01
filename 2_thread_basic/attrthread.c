/* attrthread.c : 쓰레드 속성 (결합 가능 / 분리 상태) */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

void *attr_thread1(void *arg)
{
    printf("[쓰레드 1] 실행 (결합 가능)\n");
    sleep(1);
    return (void *)1;
}

void *attr_thread2(void *arg)
{
    printf("[쓰레드 2] 실행 (분리 상태)\n");
    sleep(1);
    return (void *)2;
}

int main(void)
{
    pthread_attr_t attr;
    pthread_t tid1, tid2;
    void *result1;
    int state;

    pthread_attr_init(&attr);

    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);
    pthread_create(&tid1, &attr, attr_thread1, NULL);

    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&tid2, &attr, attr_thread2, NULL);

    pthread_attr_getdetachstate(&attr, &state);
    printf("[메인] 쓰레드 2 상태: %s\n",
           state == PTHREAD_CREATE_DETACHED ? "분리(DETACHED)" : "결합 가능(JOINABLE)");
    pthread_attr_destroy(&attr);

    pthread_join(tid1, &result1);
    printf("[메인] 쓰레드 1 반환값: %ld\n", (long)result1);
    printf("[메인] 쓰레드 2는 분리 상태라 join 불가 -> 종료 시 자원 자동 해제\n");

    sleep(1);  
    return 0;
}
