/* bbuf.c : 제한 버퍼를 이용한 생산자-소비자 (생산자 P개, 소비자 C개) */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define N 5       
#define ITEMS 10  

int buf[N];
int in = 0, out = 0, cnt = 0;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;

void put(int x)
{
    pthread_mutex_lock(&lock);
    while (cnt == N)                      
        pthread_cond_wait(&not_full, &lock);
    buf[in] = x;
    in = (in + 1) % N;
    cnt++;
    pthread_cond_signal(&not_empty);      
    pthread_mutex_unlock(&lock);
}

int get(void)
{
    int x;
    pthread_mutex_lock(&lock);
    while (cnt == 0)                      
        pthread_cond_wait(&not_empty, &lock);
    x = buf[out];
    out = (out + 1) % N;
    cnt--;
    pthread_cond_signal(&not_full);       
    pthread_mutex_unlock(&lock);
    return x;
}

void *producer(void *arg)
{
    int id = *(int *)arg;
    int i, x;
    for (i = 0; i < ITEMS; i++) {
        x = id * 100 + i;
        put(x);
        printf("[생산자 %d] 넣음: %d\n", id, x);
        usleep(rand() % 100000);
    }
    return NULL;
}

void *consumer(void *arg)
{
    int id = *(int *)arg;
    int x;
    while (1) {
        x = get();
        if (x == -1)       
            break;
        printf("[소비자 %d] 꺼냄: %d\n", id, x);
        usleep(rand() % 150000);
    }
    printf("[소비자 %d] 종료\n", id);
    return NULL;
}

int main(int argc, char *argv[])
{
    int p = 2, c = 2, i;
    pthread_t *pt, *ct;
    int *pid, *cid;

    if (argc == 3) {
        p = atoi(argv[1]);
        c = atoi(argv[2]);
    }
    printf("생산자 %d개, 소비자 %d개, 버퍼 크기 %d\n", p, c, N);

    pt = malloc(sizeof(pthread_t) * p);
    ct = malloc(sizeof(pthread_t) * c);
    pid = malloc(sizeof(int) * p);
    cid = malloc(sizeof(int) * c);

    for (i = 0; i < p; i++) {
        pid[i] = i + 1;
        pthread_create(&pt[i], NULL, producer, &pid[i]);
    }
    for (i = 0; i < c; i++) {
        cid[i] = i + 1;
        pthread_create(&ct[i], NULL, consumer, &cid[i]);
    }

    for (i = 0; i < p; i++)
        pthread_join(pt[i], NULL);
    for (i = 0; i < c; i++)  
        put(-1);
    for (i = 0; i < c; i++)
        pthread_join(ct[i], NULL);

    printf("총 %d개 처리 완료\n", p * ITEMS);
    free(pt); free(ct); free(pid); free(cid);
    return 0;
}
