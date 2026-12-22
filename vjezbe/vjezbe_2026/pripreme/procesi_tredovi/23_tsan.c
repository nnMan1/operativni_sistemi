// =====================================================================
// 23_tsan.c -- ThreadSanitizer: greske koje se ne vide u ispisu
// =====================================================================
// Sva tri primjera ispisu TACAN rezultat, ali svaki ima gresku koja moze
// da se pokaze pod drugim rasporedom niti, na drugom procesoru ili sa
// drugim kompajlerom. Testiranjem se takve greske ne nalaze, a
// ThreadSanitizer (TSan) ih nadje pri prvom pokretanju.
//
// Kako TSan radi: uz -fsanitize=thread kompajler doda provjeru uz svako
// citanje i upis u memoriju. TSan pamti koja nit je pristupila kojoj
// adresi i sta se desilo PRIJE cega. Redoslijed izmedju niti uspostavljaju
// samo sinhronizacioni pozivi: pthread_create, pthread_join, mutex,
// semafor, uslovna promjenljiva i atomske operacije. Ako dvije niti
// pristupe istoj promjenljivoj, bar jedna pise, a izmedju njih nema
// takvog redoslijeda - to je trka (data race), iako se u ovom pokretanju
// pristupi mozda nisu ni preklopili.
// Cijena: program je 5-15 puta sporiji i trosi vise memorije, pa se TSan
// koristi za testiranje. Vidi samo kod koji se u tom pokretanju izvrsio.
//
//   sleep       main ceka nit sa sleep(1) umjesto sa pthread_join. Nit je
//               skoro sigurno gotova, ali sleep NIJE sinhronizacija.
//               TSan: data race na 'rezultat' + "As if synchronized via sleep".
//               Ispravno: pthread_join.
//
//   zastavica   nit upise podatak pa postavi volatile zastavicu; main ceka
//               zastavicu pa cita podatak. Na x86 radi, ali volatile ne
//               uspostavlja redoslijed izmedju niti (vidi 18b_volatile.c).
//               TSan: dvije trke - na 'spremno_v' i na 'podatak'.
//               Ispravno: atomska zastavica (atomic_store / atomic_load).
//
//   redoslijed  jedna nit zakljuca a pa b, druga b pa a - kao u
//               19_deadlock.c, ali druga nit krene tek kad prva zavrsi, pa
//               se deadlock NE desi. TSan ipak prijavi da je moguc:
//               lock-order-inversion (potential deadlock), M0 => M1 => M0.
//               Ispravno: obje niti zakljucavaju istim redom.
//
// Kako se cita izvjestaj (stderr; skraceno, za ./23_tsan sleep):
//   WARNING: ThreadSanitizer: data race           <- vrsta greske
//     Read of size 4 ... by main thread:          <- ko je CITAO i gdje:
//       #0 primjer_sleep 23_tsan.c:113            <-   printf("rezultat...
//     Previous write of size 4 ... by thread T1:  <- ko je PISAO i gdje:
//       #0 racunaj 23_tsan.c:101                  <-   rezultat = 42;
//     As if synchronized via sleep:               <- TSan primijeti da se
//       #1 primjer_sleep 23_tsan.c:111            <-   program oslanja na sleep
//     Location is global 'rezultat'               <- koja promjenljiva
//     Thread T1 ... created by main thread at:    <- gdje je nit napravljena
//   SUMMARY: ThreadSanitizer: data race 23_tsan.c:113 in primjer_sleep
// Kad TSan nesto prijavi, program vraca izlazni kod 66 (echo $?).
//
// Kompajliranje (make ovaj fajl sam kompajlira sa TSan-om):
//   gcc -g -pthread -fsanitize=thread 23_tsan.c -o 23_tsan
//   (-g: u izvjestaju su imena funkcija i brojevi linija)
// Pokretanje:
//   ./23_tsan sleep             - greska: TSan ispise WARNING
//   ./23_tsan sleep ispravno    - ispravljeno: TSan cuti
//   isto za zastavica i redoslijed
// Bez TSan-a (gcc -pthread 23_tsan.c -o 23_obicno) pogresna i ispravna
// verzija ispisu potpuno isto.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int pthread_create(pthread_t *nit, const pthread_attr_t *attr,
//                      void *(*funkcija)(void *), void *arg)       <pthread.h>
//       Pravi novu nit koja izvrsava funkcija(arg); ID nove niti upise u *nit.
//       Vraca 0 ako je uspio, a kod greske (NE -1) ako nije.
//
//   int pthread_join(pthread_t nit, void **rezultat)               <pthread.h>
//       Ceka da nit zavrsi. Poslije join-a main sigurno vidi sve sto je
//       nit upisala u memoriju. Vraca 0, ili kod greske.
//
//   pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;                <pthread.h>
//   int pthread_mutex_lock(pthread_mutex_t *m)
//   int pthread_mutex_unlock(pthread_mutex_t *m)
//       Mutex: lock zakljuca (ili ceka dok se ne otkljuca), unlock otkljuca.
//
//   atomic_int x;                                               <stdatomic.h>
//   void atomic_store(atomic_int *x, int v)
//   int atomic_load(atomic_int *x)
//       Atomski upis i citanje (C11). Sve sto je nit upisala PRIJE
//       atomic_store vidi nit koja je atomic_load-om procitala tu vrijednost.
//
//   unsigned int sleep(unsigned int sekunde)                        <unistd.h>
//       Uspava tekucu nit na zadati broj sekundi.
//
//   int strcmp(const char *a, const char *b)                        <string.h>
//       Poredi dva stringa; vraca 0 ako su jednaki.
// =====================================================================
#include <stdio.h>
#include <string.h>	// strcmp
#include <unistd.h>	// sleep
#include <pthread.h>
#include <stdatomic.h>	// atomic_int, atomic_store, atomic_load

// ---------------------------------------------------------------------
// 1. sleep umjesto pthread_join
// ---------------------------------------------------------------------
int rezultat = 0;

void *racunaj(void *arg){
	rezultat = 42;
	return NULL;
}

void primjer_sleep(int ispravno){
	pthread_t n;
	pthread_create(&n, NULL, racunaj, NULL);
	if(ispravno){
		pthread_join(n, NULL);	// main ceka nit i sigurno vidi njene upise
	} else {
		sleep(1);		// nit je skoro sigurno gotova - ali to nije garancija
	}
	printf("rezultat = %d\n", rezultat);
	if(!ispravno) pthread_join(n, NULL);	// pospremanje niti
}

// ---------------------------------------------------------------------
// 2. volatile zastavica izmedju niti
// ---------------------------------------------------------------------
int podatak = 0;
volatile int spremno_v = 0;	// POGRESNO za niti: volatile nije sinhronizacija
atomic_int spremno_a = 0;	// ispravno: atomska zastavica

void *posalji_volatile(void *arg){
	podatak = 42;
	spremno_v = 1;			// "podatak je spreman"
	return NULL;
}

void *posalji_atomski(void *arg){
	podatak = 42;
	atomic_store(&spremno_a, 1);	// podatak je sigurno upisan prije zastavice
	return NULL;
}

void primjer_zastavica(int ispravno){
	pthread_t n;
	if(ispravno){
		pthread_create(&n, NULL, posalji_atomski, NULL);
		while(!atomic_load(&spremno_a)) ;	// cekaj zastavicu
	} else {
		pthread_create(&n, NULL, posalji_volatile, NULL);
		while(!spremno_v) ;			// cekaj zastavicu
	}
	printf("podatak = %d\n", podatak);
	pthread_join(n, NULL);
}

// ---------------------------------------------------------------------
// 3. dva mutex-a, suprotan redoslijed zakljucavanja
// ---------------------------------------------------------------------
pthread_mutex_t a = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t b = PTHREAD_MUTEX_INITIALIZER;

void *a_pa_b(void *arg){
	pthread_mutex_lock(&a);
	pthread_mutex_lock(&b);
	pthread_mutex_unlock(&b);
	pthread_mutex_unlock(&a);
	return NULL;
}

void *b_pa_a(void *arg){
	pthread_mutex_lock(&b);
	pthread_mutex_lock(&a);
	pthread_mutex_unlock(&a);
	pthread_mutex_unlock(&b);
	return NULL;
}

void primjer_redoslijed(int ispravno){
	pthread_t n1, n2;
	pthread_create(&n1, NULL, a_pa_b, NULL);
	pthread_join(n1, NULL);		// druga nit krece tek kad prva zavrsi - nema deadlock-a
	pthread_create(&n2, NULL, ispravno ? a_pa_b : b_pa_a, NULL);
	pthread_join(n2, NULL);
	printf("obje niti su zavrsile\n");
}

int main(int argc, char *argv[]){
	if(argc < 2){
		fprintf(stderr, "Upotreba: %s sleep|zastavica|redoslijed [ispravno]\n", argv[0]);
		return 1;
	}
	int ispravno = (argc > 2 && strcmp(argv[2], "ispravno") == 0);

	if(strcmp(argv[1], "sleep") == 0) primjer_sleep(ispravno);
	else if(strcmp(argv[1], "zastavica") == 0) primjer_zastavica(ispravno);
	else if(strcmp(argv[1], "redoslijed") == 0) primjer_redoslijed(ispravno);
	else {
		fprintf(stderr, "Nepoznat primjer: %s\n", argv[1]);
		return 1;
	}
	return 0;
}
