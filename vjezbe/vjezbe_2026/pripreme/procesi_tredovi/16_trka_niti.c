// =====================================================================
// 16_trka_niti.c -- trka za podacima (uvod u mutex i semafore)
// =====================================================================
// Dvije niti po N puta povecavaju isti brojac, bez zastite. Ocekujemo 2*N,
// a dobijamo manje - i svaki put drugi broj.
//
// Razlog: brojac++ nije jedna operacija, nego tri:
//   1. procitaj brojac iz memorije u registar
//   2. uvecaj registar
//   3. upisi registar nazad u memoriju
// Ako se koraci dvije niti ispreplicu, jedno uvecanje se izgubi:
//   nit 1: procita 41
//   nit 2: procita 41
//   nit 1: uveca na 42 i upise 42
//   nit 2: uveca na 42 i upise 42   -> brojac je 42, a trebalo bi 43
//
// Ovo je TRKA ZA PODACIMA (race condition), a dio koda koji pristupa
// zajednickom podatku (brojac++) je KRITICNA SEKCIJA. Rjesenja: mutex
// (17_mutex.c) i atomsko uvecanje (18_atomski.c).
//
// Pokretanje:   ./16_trka_niti   (pokrenuti vise puta - rezultat se mijenja)
//
// Probajte:
//   - taskset -c 0 ./16_trka_niti -> obicno tacno 2000000: na jednom jezgru
//     niti se ne izvrsavaju istovremeno, a svaka zavrsi petlju za manje od
//     jednog kvantuma. Greska nije nestala - samo se rjedje vidi.
//   - kompajliranje sa -O2 -> takodje obicno 2000000: kompajler drzi brojac
//     u registru i upise ga u memoriju tek na kraju, pa se niti skoro nikad
//     ne sudare. Zato Makefile koristi samo -Wall, bez optimizacije.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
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
#include <pthread.h>

#define N 1000000	// koliko puta svaka nit uvecava brojac

long brojac = 0;	// ZAJEDNICKI za obje niti - globalna promjenljiva

void *uvecaj(void *arg){
	for(int i = 0; i < N; i++){
		brojac++;	// NIJE atomsko: procitaj -> uvecaj -> upisi
	}
	return NULL;
}

int main(){
	pthread_t n1, n2;
	// obje niti izvrsavaju istu funkciju nad istom promjenljivom
	pthread_create(&n1, NULL, uvecaj, NULL);
	pthread_create(&n2, NULL, uvecaj, NULL);
	pthread_join(n1, NULL);
	pthread_join(n2, NULL);

	printf("Ocekivano: %d\n", 2 * N);
	printf("Dobijeno:  %ld\n", brojac);
	return 0;
}
