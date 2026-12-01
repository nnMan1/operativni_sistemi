#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#define N 10


void* posao(void *arg) {
    int id = *(int*)arg;

    for(int i=0;i<10;i++) {
        printf("[Nit: %d]: Pozdrav %d\n", id, i);
        usleep(id*100000);
    }

    return NULL;
}

int main() {
    pthread_t nit[N];
    int ids[N];
    
    for(int i=0;i<N;i++) {
        ids[i] = i;
        pthread_create(&nit[i], NULL, posao, &ids[i]);
    }

    for(int i=0;i<N;i++)
        pthread_join(nit[i], NULL);

    return 0;
}