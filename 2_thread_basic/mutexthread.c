/* mutexthread.c : 뮤텍스로 공유 변수 sum 보호 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 3

pthread_mutex_t mutex;
int sum;

void *mutex_thread(void *arg)
{
    pthread_mutex_lock(&mutex);
    sum += (int)(long)arg;
    pthread_mutex_unlock(&mutex);
    return arg;
}

int main(int argc, char *argv[])
{
    pthread_t tid[NUM_THREADS];
    long arg[NUM_THREADS];
    int i, status;
    void *result;

    if (argc < 4) {
        fprintf(stderr, "사용법: mutexthread [숫자1] [숫자2] [숫자3]\n");
        exit(1);
    }
    for (i = 0; i < NUM_THREADS; i++)
        arg[i] = atoi(argv[i + 1]);

    pthread_mutex_init(&mutex, NULL);

    for (i = 0; i < NUM_THREADS; i++) {
        status = pthread_create(&tid[i], NULL, mutex_thread, (void *)arg[i]);
        if (status != 0) {
            fprintf(stderr, "Create thread %d: %d\n", i, status);
            exit(1);
        }
    }
    for (i = 0; i < NUM_THREADS; i++) {
        status = pthread_join(tid[i], &result);
        if (status != 0) {
            fprintf(stderr, "Join thread %d: %d\n", i, status);
            exit(1);
        }
    }
    status = pthread_mutex_destroy(&mutex);
    if (status != 0)
        perror("Destroy mutex");

    printf("sum is %d\n", sum);
    pthread_exit(NULL);
}
