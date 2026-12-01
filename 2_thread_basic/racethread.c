/* racethread.c : 동기화 없이 공유 변수 증가 (데이터 경합) */
#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 10
#define INCREMENTS_PER_THREAD 1000000

int counter;

void *sync_thread(void *arg)
{
    int i;
    for (i = 0; i < INCREMENTS_PER_THREAD; i++)
        counter += 1;
    return NULL;
}

int main(void)
{
    pthread_t tid[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++)
        pthread_create(&tid[i], NULL, sync_thread, NULL);
    for (i = 0; i < NUM_THREADS; i++)
        pthread_join(tid[i], NULL);

    printf("counter is %d (expected %d)\n", counter,
           NUM_THREADS * INCREMENTS_PER_THREAD);
    return 0;
}
