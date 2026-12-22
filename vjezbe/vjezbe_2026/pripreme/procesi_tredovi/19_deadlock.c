// =====================================================================
// 19_deadlock.c -- uzajamno blokiranje (deadlock) sa dva mutex-a
// =====================================================================
// Dva racuna, A i B, svaki ima svoj mutex. Prenos novca mijenja OBA
// racuna, pa mora da zakljuca oba. Dvije niti istovremeno prenose:
//   nit 1: sa A na B  -> zakljuca A, pa B
//   nit 2: sa B na A  -> zakljuca B, pa A
// Nit 1 drzi A i ceka B; nit 2 drzi B i ceka A. Nijedna ne moze dalje,
// a nijedna ne pusta ono sto drzi: UZAJAMNO BLOKIRANJE (deadlock).
// Program zauvijek stoji - prekida se sa Ctrl+C.
//
// Rjesenje: sve niti zakljucavaju mutex-e UVIJEK ISTIM REDOSLIJEDOM
// (ovdje: prvo racun sa manjim imenom, A pa B). Tada nit 2 ceka vec na A,
// a ne drzi B, pa ciklus cekanja ne moze da nastane.
//
// Pokretanje:
//   ./19_deadlock              -> zakljucavanje "sa" pa "na": program stane
//   ./19_deadlock redoslijed   -> uvijek A pa B: oba prenosa se zavrse
//
// Probajte, dok program stoji, u drugom terminalu:
//   ps -L -o pid,lwp,stat,cmd -p <PID>   -> sve niti u stanju S (spavaju)
//   top -H -p <PID>                     -> 0% CPU: niti ne rade, samo cekaju
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;                <pthread.h>
//       Pravi mutex sa podrazumijevanim osobinama, otkljucan. Moze i kao
//       polje strukture u inicijalizatoru (kao ovdje kod racuna).
//
//   int pthread_mutex_lock(pthread_mutex_t *m)                     <pthread.h>
//       Zakljuca mutex. Ako ga drzi druga nit, ceka dok se ne otkljuca.
//       Vraca 0, ili kod greske.
//
//   int pthread_mutex_unlock(pthread_mutex_t *m)                   <pthread.h>
//       Otkljuca mutex koji je ova nit zakljucala. Vraca 0, ili kod greske.
//
//   unsigned int sleep(unsigned int sekunde)                        <unistd.h>
//       Uspava proces (ovdje: tekucu nit) na zadati broj sekundi.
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
#include <unistd.h>	// sleep
#include <pthread.h>

struct racun {
	char ime;		// 'A' ili 'B'
	int stanje;
	pthread_mutex_t brava;	// stiti stanje ovog racuna
};

struct racun A = {'A', 1000, PTHREAD_MUTEX_INITIALIZER};
struct racun B = {'B', 1000, PTHREAD_MUTEX_INITIALIZER};

// nalog za prenos - argument niti
struct nalog {
	int nit;		// redni broj niti, za ispis
	struct racun *sa, *na;
	int iznos;
};

int isti_redoslijed = 0;	// 1 ako je program pokrenut sa "redoslijed"

void *prenos(void *arg){
	struct nalog *n = arg;

	// koji racun zakljucati prvi
	struct racun *prvi = n->sa, *drugi = n->na;	// redom "sa" pa "na"
	if(isti_redoslijed && prvi->ime > drugi->ime){	// uvijek A pa B
		prvi = n->na;
		drugi = n->sa;
	}

	pthread_mutex_lock(&prvi->brava);
	printf("nit %d: zakljucala %c, cekam %c\n", n->nit, prvi->ime, drugi->ime);
	sleep(1);	// u medjuvremenu druga nit zakljuca svoj prvi racun
	pthread_mutex_lock(&drugi->brava);

	n->sa->stanje -= n->iznos;	// drzimo oba racuna - prenos je bezbjedan
	n->na->stanje += n->iznos;
	printf("nit %d: prenos %d sa %c na %c gotov\n", n->nit, n->iznos, n->sa->ime, n->na->ime);

	pthread_mutex_unlock(&drugi->brava);
	pthread_mutex_unlock(&prvi->brava);
	return NULL;
}

int main(int argc, char *argv[]){
	isti_redoslijed = (argc > 1 && strcmp(argv[1], "redoslijed") == 0);

	struct nalog n1 = {1, &A, &B, 100};	// nit 1: A -> B
	struct nalog n2 = {2, &B, &A, 50};	// nit 2: B -> A

	pthread_t t1, t2;
	pthread_create(&t1, NULL, prenos, &n1);
	pthread_create(&t2, NULL, prenos, &n2);
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);

	printf("A = %d, B = %d (ukupno %d)\n", A.stanje, B.stanje, A.stanje + B.stanje);
	return 0;
}
