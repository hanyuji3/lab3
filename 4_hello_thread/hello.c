/* hello.c : 부모/자식 쓰레드가 1초마다 번갈아 출력 (이진 플래그 + 뮤텍스 + 조건변수) */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#define LOOP 5

int flag = 0;  
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *child(void *arg)
{
    int i;
    for (i = 0; i < LOOP; i++) {
        pthread_mutex_lock(&lock);
        while (flag != 0)                 
            pthread_cond_wait(&cond, &lock);
        printf("hello child\n");
        sleep(1);
        flag = 1;                         
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(void)
{
    pthread_t t;
    int i;

    pthread_create(&t, NULL, child, NULL);

    for (i = 0; i < LOOP; i++) {
        pthread_mutex_lock(&lock);
        while (flag != 1)                 
            pthread_cond_wait(&cond, &lock);
        printf("hello parent\n");
        sleep(1);
        flag = 0;                         
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&lock);
    }

    pthread_join(t, NULL);
    return 0;
}
