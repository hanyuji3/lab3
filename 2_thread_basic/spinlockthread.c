/* spinlockthread.c : 스핀락으로 공유 변수 sum 보호 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 3

pthread_spinlock_t spinlock;
int sum;

void *spinlock_thread(void *arg)
{
    pthread_spin_lock(&spinlock);      
    sum += (int)(long)arg;
    pthread_spin_unlock(&spinlock);
    return arg;
}

int main(int argc, char *argv[])
{
    pthread_t tid[NUM_THREADS];
    long arg[NUM_THREADS];
    int i;

    if (argc < 4) {
        fprintf(stderr, "사용법: spinlockthread 숫자1 숫자2 숫자3\n");
        exit(1);
    }
    for (i = 0; i < NUM_THREADS; i++)
        arg[i] = atoi(argv[i + 1]);

    pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE);

    for (i = 0; i < NUM_THREADS; i++)
        pthread_create(&tid[i], NULL, spinlock_thread, (void *)arg[i]);
    for (i = 0; i < NUM_THREADS; i++)
        pthread_join(tid[i], NULL);

    pthread_spin_destroy(&spinlock);
    printf("합계: %d\n", sum);
    return 0;
}
