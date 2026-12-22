// =====================================================================
// 18_atomski.c -- atomsko uvecanje brojaca, bez mutex-a
// =====================================================================
// Trka u 16_trka_niti.c nastaje jer je brojac++ niz od tri koraka
// (procitaj, uvecaj, upisi) koji druga nit moze da prekine na pola.
// Procesor ima i instrukcije koje taj niz urade ATOMSKI - kao jedan
// nedjeljiv korak (na x86: lock add). Do njih se u C-u dolazi preko
// ugradjenih funkcija kompajlera:
//
//   __sync_fetch_and_add(&brojac, 1);   // atomski brojac++
//
// Za jedan brojac to je dovoljno i brze je od mutex-a: niko ne spava i
// ne ceka na bravu. Ali atomska je samo TA JEDNA operacija: za vise
// povezanih izmjena (npr. skini sa jednog racuna, dodaj na drugi) i dalje
// treba mutex.
//
// Pokretanje:   ./18_atomski
// Uporedite vrijeme sa ./17_mutex i ./17_mutex lokalno.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   __sync_fetch_and_add(&x, v)                              (ugradjeno u gcc)
//       ATOMSKI vrati staru vrijednost x i uveca x za v - u jednom koraku
//       koji druga nit ne moze da prekine. Bezbjedno kad vise niti mijenja x.
//       Srodne: __sync_add_and_fetch (vrati NOVU vrijednost),
//       __sync_fetch_and_sub, __sync_bool_compare_and_swap.
//       Isto u standardnom C-u (C11): #include <stdatomic.h>,
//       atomic_long x; atomic_fetch_add(&x, v);
//
//   int clock_gettime(clockid_t sat, struct timespec *t)              <time.h>
//       Upise trenutno vrijeme u t (t->tv_sec sekunde + t->tv_nsec
//       nanosekunde). CLOCK_MONOTONIC je sat koji samo raste - pogodan za
//       mjerenje trajanja. Vraca 0, ili -1 kod greske.
//
//   int pthread_create(pthread_t *nit, const pthread_attr_t *attr,
//                      void *(*funkcija)(void *), void *arg)       <pthread.h>
//       Pravi novu nit koja izvrsava funkcija(arg); ID nove niti upise u *nit.
//       attr = NULL znaci podrazumijevane atribute.
//       Vraca 0 ako je uspio, a kod greske (NE -1) ako nije.
//
//   int pthread_join(pthread_t nit, void **rezultat)               <pthread.h>
//       Ceka da nit zavrsi (kao waitpid za procese). Ako rezultat nije NULL, u
//       *rezultat upise vrijednost koju je nit vratila (return ili
//       pthread_exit). Vraca 0, ili kod greske.
// =====================================================================
#include <stdio.h>
#include <time.h>	// clock_gettime
#include <pthread.h>

#define N 1000000	// koliko puta svaka nit uvecava brojac

long brojac = 0;	// ZAJEDNICKI za obje niti

void *uvecaj(void *arg){
	for(int i = 0; i < N; i++){
		__sync_fetch_and_add(&brojac, 1);	// atomski brojac++: nema mutex-a, nema trke
	}
	return NULL;
}

int main(){
	struct timespec t0, t1;
	clock_gettime(CLOCK_MONOTONIC, &t0);

	pthread_t n1, n2;
	pthread_create(&n1, NULL, uvecaj, NULL);
	pthread_create(&n2, NULL, uvecaj, NULL);
	pthread_join(n1, NULL);
	pthread_join(n2, NULL);

	clock_gettime(CLOCK_MONOTONIC, &t1);
	double ms = (t1.tv_sec - t0.tv_sec) * 1000.0 + (t1.tv_nsec - t0.tv_nsec) / 1e6;

	printf("Ocekivano: %d\n", 2 * N);
	printf("Dobijeno:  %ld\n", brojac);
	printf("Vrijeme:   %.1f ms\n", ms);
	return 0;
}
