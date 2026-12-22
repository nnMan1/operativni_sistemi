// =====================================================================
// 17_mutex.c -- medjusobno iskljucivanje pomocu mutex-a
// =====================================================================
// Isti posao kao u 16_trka_niti.c: dvije niti po N puta uvecavaju
// zajednicki brojac. Sada je brojac++ zasticen MUTEX-om, pa je rezultat
// uvijek tacan.
//
// Mutex (MUTual EXclusion - medjusobno iskljucivanje) je "brava" sa dva
// stanja, otkljucan i zakljucan:
//   pthread_mutex_lock   - zakljucaj; ako je vec zakljucan, nit CEKA (spava)
//                          dok ga nit koja ga drzi ne otkljuca
//   pthread_mutex_unlock - otkljucaj; jedna od niti koje cekaju ulazi
// Izmedju lock i unlock moze biti samo JEDNA nit: to je kriticna sekcija.
// Otkljucava ista nit koja je zakljucala.
//
// Pokretanje:
//   ./17_mutex          -> lock/unlock oko SVAKOG brojac++ (2 * N puta)
//   ./17_mutex lokalno  -> svaka nit broji u svojoj lokalnoj promjenljivoj,
//                          a zajednicki brojac zakljuca samo JEDNOM, na kraju
// Oba nacina daju tacan rezultat, ali drugi je mnogo brzi: zakljucavanje
// kosta, a niti se u prvom nacinu stalno otimaju o istu bravu.
// Pravilo: kriticna sekcija treba da bude sto KRACA i da se ulazi u nju
// sto RJEDJE.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;                <pthread.h>
//       Pravi mutex sa podrazumijevanim osobinama, otkljucan. Ovako se
//       inicijalizuje globalni (ili static) mutex. Za mutex na hipu ili u
//       strukturi: pthread_mutex_init(&m, NULL), a na kraju
//       pthread_mutex_destroy(&m).
//
//   int pthread_mutex_lock(pthread_mutex_t *m)                     <pthread.h>
//       Zakljuca mutex. Ako ga drzi druga nit, ceka dok se ne otkljuca.
//       Vraca 0, ili kod greske.
//
//   int pthread_mutex_unlock(pthread_mutex_t *m)                   <pthread.h>
//       Otkljuca mutex koji je ova nit zakljucala. Vraca 0, ili kod greske.
//
//   int clock_gettime(clockid_t sat, struct timespec *t)              <time.h>
//       Upise trenutno vrijeme u t (t->tv_sec sekunde + t->tv_nsec
//       nanosekunde). CLOCK_MONOTONIC je sat koji samo raste - pogodan za
//       mjerenje trajanja. Vraca 0, ili -1 kod greske.
//
//   int strcmp(const char *a, const char *b)                        <string.h>
//       Poredi dva stringa; vraca 0 ako su jednaki.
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
#include <string.h>	// strcmp
#include <time.h>	// clock_gettime
#include <pthread.h>

#define N 1000000	// koliko puta svaka nit uvecava brojac

long brojac = 0;	// ZAJEDNICKI za obje niti
pthread_mutex_t brava = PTHREAD_MUTEX_INITIALIZER;	// stiti brojac

// Nacin 1: zakljucaj oko svakog uvecanja
void *uvecaj(void *arg){
	for(int i = 0; i < N; i++){
		pthread_mutex_lock(&brava);	// ulaz u kriticnu sekciju
		brojac++;			// sada samo jedna nit u isto vrijeme
		pthread_mutex_unlock(&brava);	// izlaz iz kriticne sekcije
	}
	return NULL;
}

// Nacin 2: broji lokalno (na svom steku - druga nit to ne dira),
// a zajednicki brojac zakljucaj samo jednom
void *uvecaj_lokalno(void *arg){
	long moj = 0;
	for(int i = 0; i < N; i++){
		moj++;				// lokalna promjenljiva - nema trke
	}
	pthread_mutex_lock(&brava);
	brojac += moj;			// jedan ulaz u kriticnu sekciju umjesto N
	pthread_mutex_unlock(&brava);
	return NULL;
}

int main(int argc, char *argv[]){
	int lokalno = (argc > 1 && strcmp(argv[1], "lokalno") == 0);
	void *(*posao)(void *) = lokalno ? uvecaj_lokalno : uvecaj;	// pokazivac na funkciju niti

	struct timespec t0, t1;
	clock_gettime(CLOCK_MONOTONIC, &t0);

	pthread_t n1, n2;
	pthread_create(&n1, NULL, posao, NULL);
	pthread_create(&n2, NULL, posao, NULL);
	pthread_join(n1, NULL);
	pthread_join(n2, NULL);

	clock_gettime(CLOCK_MONOTONIC, &t1);
	double ms = (t1.tv_sec - t0.tv_sec) * 1000.0 + (t1.tv_nsec - t0.tv_nsec) / 1e6;

	printf("Ocekivano: %d\n", 2 * N);
	printf("Dobijeno:  %ld\n", brojac);
	printf("Vrijeme:   %.1f ms\n", ms);
	return 0;
}
