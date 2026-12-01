
#define _GNU_SOURCE
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <sched.h>
#include <stdlib.h>
#define N 2

pthread_barrier_t start;

void* posao(void *arg) {
    int id = *(int*)arg;    
    char *buff = (id == 0 ? "A" : "B");

    //ceka dok N niti ne stigne do starta
    pthread_barrier_wait(&start);

    for(int i=0;i<200;i++) {
        write(1, buff, 1);
        if(i % 5 == 0) 
            sched_yield();
    }

    return NULL;
}

int main() {

    cpu_set_t skup;
    CPU_ZERO(&skup);
    CPU_SET(0, &skup);

    sched_setaffinity(0, sizeof(skup), &skup);

    pthread_t nit[N];
    int ids[N];

    pthread_barrier_init(&start, NULL, N);
    
    
    for(int i=0;i<N;i++) {
       ids[i] = i;
        pthread_create(&nit[i], NULL, posao, &ids[i]);
    }

    // pthread_exit(0);

    for(int i=0;i<N;i++) {
        pthread_join(nit[i], NULL);
    }

    return 0;
}