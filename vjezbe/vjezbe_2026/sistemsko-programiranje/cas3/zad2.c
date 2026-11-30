#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#define N 10

struct Data {
    int id;
    int *dinamicka;
};

int globalna=0;

void* posao(void *arg) {
    int lokalna;
    struct Data podaci = *(struct Data*)arg;
    int id = podaci.id;
    int *dinamicka = podaci.dinamicka;

    globalna += 10;
    *dinamicka += 5;

    printf("[NIT: %d]: Globablna: %p, Dinamicka: %p, Lokalna %p\n", id, &globalna, dinamicka, &lokalna);
    int *rezultat = malloc(sizeof(int));
    *rezultat = id * 10;

    // return rezultat;
    pthread_exit(rezultat);
}

int main() {
    pthread_t nit[N];
    struct Data data[N];
    int *dinamicka = malloc(sizeof(int));
    *dinamicka = 0;
    
    for(int i=0;i<N;i++) {
        data[i].id = i;
        data[i].dinamicka = dinamicka;
        pthread_create(&nit[i], NULL, posao, &data[i]);
    }

    
    // pthread_exit(0);

    for(int i=0;i<N;i++) {
        int *rezultat;
        pthread_join(nit[i], (void**)&rezultat);
        printf("Nit %d -> rezultat %d\n", i, *rezultat);
        free(rezultat);
    }

    printf("globalna = %d\n", globalna);
    printf("dinamicka = %d\n", *dinamicka);

    free(dinamicka);
    return 0;
}