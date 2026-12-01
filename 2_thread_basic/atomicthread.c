/* atomicthread.c : 원자형 변수로 공유 변수 증가 */
#include <stdio.h>
#include <pthread.h>
#include <stdatomic.h>

#define NUM_THREADS 10
#define INCREMENTS_PER_THREAD 1000000

atomic_int counter = 0;

void *worker(void *arg)
{
    int i;
    for (i = 0; i < INCREMENTS_PER_THREAD; i++)
        atomic_fetch_add(&counter, 1);
    return NULL;
}

int main(void)
{
    pthread_t tid[NUM_THREADS];
    int i;

    for (i = 0; i < NUM_THREADS; i++)
        pthread_create(&tid[i], NULL, worker, NULL);
    for (i = 0; i < NUM_THREADS; i++)
        pthread_join(tid[i], NULL);

    printf("expected: %d\n", NUM_THREADS * INCREMENTS_PER_THREAD);
    printf("result  : %d\n", atomic_load(&counter));
    return 0;
}
