#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#define N 10

long brojac = 0;
pthread_mutex_t brava = PTHREAD_MUTEX_INITIALIZER;

void* posao(void *arg) {
    int id = *(int*)arg;

    for(int i=0;i<1000000;i++)  {
        pthread_mutex_lock(&brava);
        brojac++;
        pthread_mutex_unlock(&brava);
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

    printf("Brojac = %d\n", brojac);

    return 0;
}