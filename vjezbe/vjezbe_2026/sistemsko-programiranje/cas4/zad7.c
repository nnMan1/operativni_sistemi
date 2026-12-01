#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MJESTA 2
#define AUTA 5

sem_t parking;
int unutra = 0;
pthread_mutex_t brava = PTHREAD_MUTEX_INITIALIZER;

void* auto_nit(void *arg) {
    int id = *(int*)arg;

    sem_wait(&parking); 

    int t=  rand() % 5;
    pthread_mutex_lock(&brava);
    unutra++;
    printf("Automobil %d ulazi na parking i bice tu %ds\n", id, t);
    printf("Na parkingu je %d automobila\n", unutra);
    pthread_mutex_unlock(&brava);

    sleep(t);

    pthread_mutex_lock(&brava);
    unutra--;
    printf("Automobil %d izlazi sa parkinga\n", id);
    printf("Na parkingu je %d automobila\n", unutra);
    pthread_mutex_unlock(&brava);

    sem_post(&parking);

    return NULL;
}

int main() {
    if(sem_init(&parking, 0, MJESTA) == -1) {
        perror("sem_init");
        exit(1);
    }

    pthread_t niti[AUTA];
    int ids[AUTA];

    for(int i=0;i<AUTA;i++) {
        ids[i] = i+1;
        pthread_create(&niti[i], NULL, auto_nit, &ids[i]);
    }

    for(int i=0;i<AUTA;i++)
        pthread_join(niti[i], NULL);

    sem_destroy(&parking);
}