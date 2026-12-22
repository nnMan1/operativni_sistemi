// =====================================================================
// 20_semafor.c -- semafor sa brojacem: parking sa ogranicenim brojem mjesta
// =====================================================================
// Semafor je brojac koji ne moze pasti ispod nule, sa dvije operacije:
//   sem_wait - ako je brojac > 0, umanji ga i nastavi; ako je 0, CEKAJ
//              dok neko ne uradi sem_post
//   sem_post - uvecaj brojac; ako neko ceka, jedna nit nastavlja
// Pocetna vrijednost je broj "dozvola". Ovdje: parking sa MJESTA mjesta i
// AUTA automobila (niti). Na parkingu nikad nije vise od MJESTA auta;
// ostala cekaju u sem_wait dok neko ne izadje.
//
// Mutex pusta u kriticnu sekciju jednu nit; semafor sa pocetnom vrijednoscu
// n pusta njih n. Semafor sa pocetnom vrijednoscu 1 radi kao mutex.
//
// Broj auta na parkingu (unutra) mijenjaju sve niti, pa ga stiti mutex.
// Promjena i ispis su u ISTOJ kriticnoj sekciji (funkcija javi): da nisu,
// nit bi mogla da ispise broj koji je druga nit u medjuvremenu promijenila,
// pa bi ispis bio izmijesan.
//
// Pokretanje:   ./20_semafor
// Sta posmatrati: auta ulaze u talasima po MJESTA; broj "na parkingu"
// nikad ne predje MJESTA.
// Probajte: MJESTA 1, pa MJESTA 5 (= AUTA) - sva auta udju odmah.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int sem_init(sem_t *s, int dijeljen, unsigned vrijednost)    <semaphore.h>
//       Pravi semafor sa pocetnom vrijednoscu vrijednost. dijeljen = 0:
//       semafor koriste niti jednog procesa (!= 0: vise procesa, preko
//       dijeljene memorije). Vraca 0, ili -1 i postavi errno (KAO sistemski
//       pozivi, a ne kao pthread_* funkcije).
//
//   int sem_wait(sem_t *s)                                       <semaphore.h>
//       Ako je vrijednost > 0, umanji je za 1 i odmah se vrati; ako je 0,
//       ceka dok je neko ne poveca. Vraca 0, ili -1.
//
//   int sem_post(sem_t *s)                                       <semaphore.h>
//       Uveca vrijednost za 1 i probudi jednu nit koja ceka, ako je ima.
//       Vraca 0, ili -1.
//
//   int sem_destroy(sem_t *s)                                    <semaphore.h>
//       Unisti semafor kad vise nije potreban. Vraca 0, ili -1.
//
//   pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;                <pthread.h>
//   int pthread_mutex_lock(pthread_mutex_t *m)
//   int pthread_mutex_unlock(pthread_mutex_t *m)
//       Mutex: lock zakljuca (ili ceka dok se ne otkljuca), unlock otkljuca.
//
//   time_t time(time_t *t)                                            <time.h>
//       Trenutno vrijeme u sekundama (od 1.1.1970). Ovdje samo za racunanje
//       koliko je sekundi proslo od pocetka programa.
//
//   unsigned int sleep(unsigned int sekunde)                        <unistd.h>
//       Uspava proces (ovdje: tekucu nit) na zadati broj sekundi.
//
//   void perror(const char *s)                                       <stdio.h>
//       Ispise s, dvotacku i opis posljednje greske iz errno.
//
//   int pthread_create(pthread_t *nit, const pthread_attr_t *attr,
//                      void *(*funkcija)(void *), void *arg)       <pthread.h>
//       Pravi novu nit koja izvrsava funkcija(arg); ID nove niti upise u *nit.
//       Vraca 0 ako je uspio, a kod greske (NE -1) ako nije.
//
//   int pthread_join(pthread_t nit, void **rezultat)               <pthread.h>
//       Ceka da nit zavrsi (kao waitpid za procese). Vraca 0, ili kod greske.
// =====================================================================
#include <stdio.h>
#include <stdlib.h>	// exit
#include <time.h>	// time
#include <unistd.h>	// sleep
#include <pthread.h>
#include <semaphore.h>	// sem_t, sem_init, sem_wait, sem_post, sem_destroy

#define MJESTA 2	// broj mjesta na parkingu = pocetna vrijednost semafora
#define AUTA 5		// broj niti

sem_t parking;		// broji slobodna mjesta
int unutra = 0;		// koliko je auta trenutno na parkingu (samo za ispis)
pthread_mutex_t brava = PTHREAD_MUTEX_INITIALIZER;	// stiti unutra i ispis
time_t pocetak;		// vrijeme pocetka programa

// promijeni broj auta na parkingu i ispisi ga - u jednoj kriticnoj sekciji
void javi(int id, const char *sta, int promjena){
	pthread_mutex_lock(&brava);
	unutra += promjena;
	printf("[t=%lds] auto %d %s (na parkingu: %d)\n", time(NULL) - pocetak, id, sta, unutra);
	pthread_mutex_unlock(&brava);
}

void *auto_nit(void *arg){
	int id = *(int *)arg;

	sem_wait(&parking);		// cekaj slobodno mjesto
	javi(id, "ulazi ", +1);
	sleep(1);			// auto je parkirano
	javi(id, "izlazi", -1);
	sem_post(&parking);		// oslobodi mjesto
	return NULL;
}

int main(){
	if(sem_init(&parking, 0, MJESTA) == -1){	// 0 = semafor za niti jednog procesa
		perror("sem_init");
		exit(1);
	}
	pocetak = time(NULL);

	pthread_t niti[AUTA];
	int ids[AUTA];			// svaka nit dobija svoj element
	for(int i = 0; i < AUTA; i++){
		ids[i] = i + 1;
		pthread_create(&niti[i], NULL, auto_nit, &ids[i]);
	}
	for(int i = 0; i < AUTA; i++){
		pthread_join(niti[i], NULL);
	}

	sem_destroy(&parking);
	return 0;
}
