#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

int buf[5], in = 0, out = 0, n;
sem_t empty, full, mutex;

void *prod(void *arg) {
    for (int i = 1; i <= n; i++) {
        sem_wait(&empty);
        sem_wait(&mutex);
        buf[in] = i;
        printf("produced %d at %d\n", i, in);
        in = (in + 1) % 5;
        sem_post(&mutex);
        sem_post(&full);
    }
    return NULL;
}

void *cons(void *arg) {
    for (int i = 1; i <= n; i++) {
        sem_wait(&full);
        sem_wait(&mutex);
        printf("consumed %d at %d\n", buf[out], out);
        out = (out + 1) % 5;
        sem_post(&mutex);
        sem_post(&empty);
    }
    return NULL;
}

int main() {
    pthread_t p, c;
    printf("items: ");
    scanf("%d", &n);
    sem_init(&empty, 0, 5);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);
    pthread_create(&p, NULL, prod, NULL);
    pthread_create(&c, NULL, cons, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);
}
