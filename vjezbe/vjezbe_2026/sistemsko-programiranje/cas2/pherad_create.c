#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* posao(void *arg) {
    for(int i=0;i<100;i++) {
        printf("%d\n", i);
    }
}

int main() {

    pthread_t nit[5];

    for(int i=0;i<5;i++) 
        if(pthread_create(&nit[i], NULL, posao, NULL) != 0) {
            perror("Greska pri kreiranju");
            exit(1);
        }

    for(int i=0;i<5;i++)
        pthread_join(nit[i], NULL);

    return 0;
}