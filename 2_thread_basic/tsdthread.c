/* tsdthread.c : 쓰레드 특정 자료 (TSD) */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 3

pthread_key_t tsd_key;  

typedef struct tsd_data {
    int thread;
    int key_data;
} tsd_data;

void *tsd_thread(void *arg)
{
    tsd_data *data = (tsd_data *)arg;
    tsd_data *result;
    int status;

    status = pthread_setspecific(tsd_key, data);
    if (status != 0) {
        fprintf(stderr, "TSD 저장 오류: %d\n", status);
        exit(1);
    }
    result = (tsd_data *)pthread_getspecific(tsd_key);
    printf("[쓰레드 %d] 키에 저장된 값: %d\n", result->thread, result->key_data);
    return arg;
}

int main(int argc, char *argv[])
{
    pthread_t tid[NUM_THREADS];
    tsd_data data[NUM_THREADS];
    int i, status;

    if (argc < 4) {
        fprintf(stderr, "사용법: tsdthread 숫자1 숫자2 숫자3\n");
        exit(1);
    }
    for (i = 0; i < NUM_THREADS; i++) {
        data[i].thread = i;
        data[i].key_data = atoi(argv[i + 1]);
    }
    status = pthread_key_create(&tsd_key, NULL);
    if (status != 0) {
        fprintf(stderr, "키 생성 오류: %d\n", status);
        exit(1);
    }
    for (i = 0; i < NUM_THREADS; i++)
        pthread_create(&tid[i], NULL, tsd_thread, (void *)&data[i]);
    for (i = 0; i < NUM_THREADS; i++)
        pthread_join(tid[i], NULL);

    pthread_key_delete(tsd_key);
    printf("[메인] 키는 하나지만 쓰레드마다 다른 값을 가짐\n");
    return 0;
}
