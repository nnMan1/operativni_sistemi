// =====================================================================
// 15_sched_yield.c -- nit dobrovoljno ustupa procesor
// =====================================================================
// sched_yield() - nit kaze rasporedjivacu: "ne treba mi vise procesor,
// daj ga drugoj spremnoj niti". Nit prelazi iz stanja "izvrsava se" u
// "spremna" i staje na kraj reda.
//
// Zasto "ne radi" na obicnom racunaru: niti se izvrsavaju PARALELNO na vise
// jezgara, pa nema kome da se ustupi procesor. Efekat se vidi tek kad se
// sve niti nadju na JEDNOM jezgru - zato proces vezujemo za CPU 0.
// (Isto se postize i spolja: taskset -c 0 ./program)
//
// Dvije niti, A i B, upisuju svoje slovo u zajednicki niz trag, korak po
// korak. Iz traga se vidi kojim su redom niti dobijale procesor.
//
//   ./15_sched_yield         -> bez yield: AAAAAA...BBBBBB... (dugi nizovi, smjena na kraju kvantuma)
//   ./15_sched_yield yield   -> sa yield:  ABABABAB...         (smjena poslije svakog koraka)
// Na kraju se ispise broj smjena: bez yield-a ih je malo, a sa yield-om
// smjena je skoro na svakom koraku (npr. 7 naspram 3998 od 4000).
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int pthread_barrier_init(pthread_barrier_t *b,
//            const pthread_barrierattr_t *attr, unsigned n);
//   int pthread_barrier_wait(pthread_barrier_t *b)                 <pthread.h>
//       Barijera za n niti: nit koja pozove pthread_barrier_wait ceka dok do
//       barijere ne stigne n niti, a onda sve nastavljaju zajedno.
//       pthread_barrier_init pravi barijeru (attr = NULL - podrazumijevano).
//
//   __sync_fetch_and_add(&x, v)                              (ugradjeno u gcc)
//       ATOMSKI vrati staru vrijednost x i uveca x za v - u jednom koraku
//       koji druga nit ne moze da prekine. Bezbjedno kad vise niti mijenja x.
//
//   int sched_yield(void)                                            <sched.h>
//       Nit dobrovoljno ustupa procesor: iz stanja "izvrsava se" prelazi u
//       "spremna" i staje na kraj reda. Ako na tom jezgru nema druge spremne
//       niti, odmah nastavlja. Vraca 0.
//
//   int strcmp(const char *a, const char *b)                        <string.h>
//       Poredi dva stringa; vraca 0 ako su jednaki.
//
//   CPU_ZERO(&skup);  CPU_SET(n, &skup)                              <sched.h>
//       Makroi za rad sa skupom jezgara (cpu_set_t): CPU_ZERO isprazni skup,
//       CPU_SET doda jezgro broj n u skup.
//
//   int sched_setaffinity(pid_t pid, size_t velicina,
//                         const cpu_set_t *skup)                     <sched.h>
//       Odredjuje na kojim jezgrima smije da se izvrsava nit pid (0 = tekuca).
//       Niti napravljene poslije toga nasljeduju ovo podesavanje.
//       Vraca 0, ili -1 kod greske.
//
//   void perror(const char *s)                                       <stdio.h>
//       Ispise s, dvotacku i opis posljednje greske iz errno, npr.
//       "execve: No such file or directory". Poziva se kad sistemski poziv
//       vrati -1 (on tada u globalnu promjenljivu errno upise kod greske).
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
#define _GNU_SOURCE	// mora prije #include-ova: ukljucuje sched_setaffinity i CPU_* makroe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>	// strcmp
#include <sched.h>	// sched_yield, sched_setaffinity, cpu_set_t
#include <pthread.h>

#define KORACI 2000	// koliko koraka radi svaka nit

char trag[2 * KORACI + 1];	// redoslijed koraka, npr. "AABAB..."; +1 za '\0'
int pozicija = 0;	// sljedece slobodno mjesto u trag. Na jednom jezgru nema stvarne paralelnosti, ali svejedno koristimo atomski inkrement
int koristi_yield = 0;		// 1 ako je program pokrenut sa argumentom "yield"
pthread_barrier_t start;	// barijera: niti cekaju jedna drugu da bi krenule zajedno

void *posao(void *arg){
	char slovo = *(char*)arg;	// 'A' ili 'B' - argument je pokazivac na char
	// Nit ceka dok i druga nit ne dodje do barijere, pa obje krecu zajedno.
	// Bez ovoga bi nit A mogla zavrsiti sve korake prije nego sto B uopste nastane.
	pthread_barrier_wait(&start);	// obje niti krecu zajedno

	for(int i = 0; i < KORACI; i++){
		// __sync_fetch_and_add vraca staru vrijednost i uveca je za 1 - kao
		// pozicija++, ali ATOMSKI: ne moze se prekinuti na pola (vidi 16)
		trag[__sync_fetch_and_add(&pozicija, 1)] = slovo;
		for(volatile int j = 0; j < 20000; j++);	// malo "posla"; volatile - kompajler ne smije izbaciti praznu petlju
		if(koristi_yield) sched_yield();	// ustupi procesor drugoj niti
	}
	return NULL;
}

int main(int argc, char *argv[]){
	koristi_yield = (argc > 1 && strcmp(argv[1], "yield") == 0);

	// vezi cijeli proces (i niti koje ce nastati) za CPU 0
	// cpu_set_t je skup jezgara: CPU_ZERO ga isprazni, CPU_SET doda jezgro 0.
	// sched_setaffinity(0 = tekuca nit, ...); niti napravljene poslije
	// nasljeduju ovo podesavanje, pa ce i A i B raditi samo na jezgru 0.
	cpu_set_t skup;
	CPU_ZERO(&skup);
	CPU_SET(0, &skup);
	if(sched_setaffinity(0, sizeof(skup), &skup) != 0){
		perror("sched_setaffinity");
	}

	pthread_barrier_init(&start, NULL, 2);	// barijera se otvara kad do nje stignu 2 niti

	// niti dobijaju adrese slova; a i b postoje do kraja main-a, pa je to bezbjedno
	char a = 'A', b = 'B';
	pthread_t n1, n2;
	pthread_create(&n1, NULL, posao, &a);
	pthread_create(&n2, NULL, posao, &b);
	pthread_join(n1, NULL);
	pthread_join(n2, NULL);

	trag[pozicija] = '\0';	// zavrsi string
	printf("Prvih 200 koraka:\n%.200s\n", trag);	// %.200s - ispisi najvise 200 znakova

	// smjena = mjesto na kom se slovo promijenilo (A->B ili B->A)
	int smjene = 0;
	for(int i = 1; i < pozicija; i++){
		if(trag[i] != trag[i - 1]) smjene++;
	}
	printf("Ukupno smjena niti: %d (od %d koraka), yield=%s\n", smjene, pozicija, koristi_yield ? "DA" : "NE");
	return 0;
}
