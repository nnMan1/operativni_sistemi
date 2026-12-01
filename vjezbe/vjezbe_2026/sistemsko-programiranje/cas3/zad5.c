#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#define N 10

long brojac = 0;
pthread_mutex_t brava = PTHREAD_MUTEX_INITIALIZER;

void* posao(void *arg) {
    for(int i=0;i<1000000;i++)  {
        pthread_mutex_lock(&brava);
        brojac++;
        pthread_mutex_unlock(&brava);
    }

    // int local = 0;

    // for(int i=0;i<1000000;i++)  {
    //     local++;
    // }

    // pthread_mutex_lock(&brava);
    // brojac+=local;
    // pthread_mutex_unlock(&brava);

    // for(int i=0;i<1000000;i++)  {
    //     __sync_fetch_and_add(&brojac, 1);
    // }

    return NULL;
}

int main() {

    struct timespec start_time;
    clock_gettime(CLOCK_MONOTONIC, &start_time);

    pthread_t nit[N];
    int ids[N];
    
    for(int i=0;i<N;i++) {
        ids[i] = i;
        pthread_create(&nit[i], NULL, posao, &ids[i]);
    }

    for(int i=0;i<N;i++)
        pthread_join(nit[i], NULL);

    printf("Brojac = %ld\n", brojac);
    
    struct timespec end_time;
    clock_gettime(CLOCK_MONOTONIC, &end_time);

    printf("Vrijeme izvrsavanja: %lf\n", (end_time.tv_sec - start_time.tv_sec) + (end_time.tv_nsec - start_time.tv_nsec) / 1e9);

    return 0;
}