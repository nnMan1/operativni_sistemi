// A -> 5e -> B
// B -> 10e -> A

// lock(A) 
//                 lock(B)
// lock(B)

// A = A - 5
// B = B + 5

// unlock(A)
// unlock(B) 


//             lock(A)
//             B = B - 10
//             A = A + 10
//             unlock(A)
//             unlock(B)

#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

typedef struct racun racun;
struct racun {
    char ime; //A ili B
    int stanje;
    pthread_mutex_t brava;
};

struct nalog {
    int nit;
    struct racun *sa, *na;
    int iznos;
};

struct racun A = {'A', 1000, PTHREAD_MUTEX_INITIALIZER};
struct racun B = {'B', 1000, PTHREAD_MUTEX_INITIALIZER};

void* prenos(void* arg) {
    struct nalog *n = arg;

    struct racun *prvi = n->sa;
    struct racun *drugi = n->na;

    if(prvi->ime > drugi->ime) {          

        pthread_mutex_lock(&prvi->brava);
        printf("nit %d: zakljucala %c, cekam %c\n", n->nit, prvi->ime, drugi->ime);

        pthread_mutex_lock(&drugi->brava);
        printf("nit %d: zakljucala %c i %c\n", n->nit, prvi->ime, drugi->ime);

        prvi->stanje -= n->iznos;
        drugi->stanje += n->iznos;

        pthread_mutex_unlock(&drugi->brava);
        pthread_mutex_unlock(&prvi->brava);

    } else {
        pthread_mutex_lock(&drugi->brava);
        printf("nit %d: zakljucala %c, cekam %c\n", n->nit, drugi->ime, prvi->ime);

        pthread_mutex_lock(&prvi->brava);
        printf("nit %d: zakljucala %c i %c\n", n->nit, prvi->ime, drugi->ime);

        prvi->stanje -= n->iznos;
        drugi->stanje += n->iznos;

        pthread_mutex_unlock(&drugi->brava);
        pthread_mutex_unlock(&prvi->brava);

    }

    return NULL;
}

int main() {
    struct nalog n1 = {1, &A, &B, 100};
    struct nalog n2 = {2, &B, &A, 50};

    pthread_t t1, t2;
    pthread_create(&t1, NULL, prenos, &n1);
    pthread_create(&t2, NULL, prenos, &n2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("A = %d, B = %d, Ukupno %d\n", A.stanje, B.stanje, A.stanje + B.stanje);


}

