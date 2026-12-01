#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define VELICINA 4
#define UKUPNO 10

sem_t slobodna;
sem_t zauzeta;

int buffer[VELICINA];
int iz=0;
int broj = 0;
pthread_mutex_t brava = PTHREAD_MUTEX_INITIALIZER;

void* proizvodjac(void *arg) {
    for(int i=0;i<UKUPNO;i++) {
        sem_wait(&slobodna);
        pthread_mutex_lock(&brava);
        int u = i % VELICINA;
        buffer[u] = i;
        broj++;
        printf("proizvodjac: stavio %d u baferu na %d, broj %d\n", i, u, broj);
        pthread_mutex_unlock(&brava);
        sem_post(&zauzeta);
    }

    return NULL;
}

void* potrosac(void *arg) {
    for(int i=0;i<UKUPNO;i++) {
        sem_wait(&zauzeta);
        pthread_mutex_lock(&brava);
        int x = buffer[iz % VELICINA];
        iz++;
        broj--;
        printf("potrosac: potrosio %d sa %d u baferu, broj %d\n", x, i % VELICINA, broj);
        pthread_mutex_unlock(&brava);
        sem_post(&slobodna);
    }

    return NULL;
}

int main() {
    sem_init(&slobodna, 0, VELICINA);
    sem_init(&zauzeta, 0, 0);

    pthread_t p, k;
    pthread_create(&p, NULL, proizvodjac, NULL);
    pthread_create(&k, NULL, potrosac, NULL);

    pthread_join(p, NULL);
    pthread_join(k, NULL);

    sem_destroy(&slobodna);
    sem_destroy(&zauzeta);

    return 0;
}