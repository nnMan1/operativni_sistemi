// =====================================================================
// 11_pthread_create_join.c -- pravljenje niti i cekanje na njih
// =====================================================================
// pthread_create pokrece novu nit (tred) unutar ISTOG procesa, a
// pthread_join ceka da nit zavrsi (slicno kao waitpid za procese).
// Svakoj niti saljemo argument - njen redni broj.
//
// Kompajliranje: gcc -Wall -pthread 11_pthread_create_join.c -o 11_pthread_create_join
//   (opcija -pthread je obavezna za programe sa nitima; make je vec dodaje)
// Pokretanje:    ./11_pthread_create_join
//
// Sta posmatrati:
//   - sve niti ispisuju ISTI PID - sve su dio jednog procesa;
//   - koraci niti se mijesaju jer niti rade istovremeno; redoslijed se
//     mijenja od pokretanja do pokretanja;
//   - nit 0 spava najkrace pa prva zavrsi, a nit 3 posljednja.
//
// Probajte: povecati usleep (npr. 1000000 umjesto 100000) da program traje
// duze, pa u drugom terminalu: ps -L -p <PID>
//   -> jedan proces, 5 redova (main + 4 niti); kolona LWP je ID niti
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   pid_t getpid(void)                                              <unistd.h>
//       Vraca PID tekuceg procesa. Uvijek uspijeva.
//
//   int usleep(useconds_t mikrosekunde)                             <unistd.h>
//       Kao sleep, ali u MIKROsekundama (1 s = 1000000 us). Vraca 0 ili -1.
//
//   int pthread_create(pthread_t *nit, const pthread_attr_t *attr,
//                      void *(*funkcija)(void *), void *arg)       <pthread.h>
//       Pravi novu nit koja izvrsava funkcija(arg); ID nove niti upise u *nit.
//       attr = NULL znaci podrazumijevane atribute.
//       Vraca 0 ako je uspio, a kod greske (NE -1) ako nije.
//
//   void perror(const char *s)                                       <stdio.h>
//       Ispise s, dvotacku i opis posljednje greske iz errno, npr.
//       "execve: No such file or directory". Poziva se kad sistemski poziv
//       vrati -1 (on tada u globalnu promjenljivu errno upise kod greske).
//
//   void exit(int kod)                                              <stdlib.h>
//       Zavrsava proces sa izlaznim kodom kod (0 = uspjeh, ostalo = greska).
//       Prije toga isprazni stdio bafere (sve sto je printf zadrzao).
//       return kod; iz main-a radi isto.
//
//   int pthread_join(pthread_t nit, void **rezultat)               <pthread.h>
//       Ceka da nit zavrsi (kao waitpid za procese). Ako rezultat nije NULL, u
//       *rezultat upise vrijednost koju je nit vratila (return ili
//       pthread_exit). Vraca 0, ili kod greske.
// =====================================================================
#include <stdio.h>
#include <stdlib.h>	// exit
#include <unistd.h>	// getpid, usleep
#include <pthread.h>	// pthread_create, pthread_join

#define N 4	// broj niti

// Funkcija koju izvrsava nit. Mora imati oblik void *ime(void *arg):
// prima i vraca "genericki" pokazivac, pa se kroz njega moze proslijediti
// pokazivac na podatak bilo kog tipa.
void *posao(void *arg){
	// arg je void* - kastujemo ga nazad u int* (to smo i poslali) i citamo broj
	int id = *(int*)arg;
	for(int i = 0; i < 3; i++){
		printf("Nit %d (PID=%d) korak %d\n", id, getpid(), i);
		usleep(10000000 * (id + 1));	// usleep prima MIKROsekunde: spava (id+1) x 0.1 s
	}
	return NULL;	// nit ne vraca rezultat (povratna vrijednost - vidi 13)
}

int main(){
	pthread_t niti[N];	// identifikatori niti - upisuje ih pthread_create
	// svaka nit dobija svoj element - NE adresu brojaca petlje!
	// Nit pocne da radi KASNIJE, kad je rasporedjivac izabere. Da joj posaljemo
	// &i, procitala bi vrijednost koju i ima TADA (mozda vec 2 ili 4), a ne
	// vrijednost iz trenutka pravljenja - vise niti bi dobilo isti broj.
	int ids[N];

	for(int i = 0; i < N; i++){
		ids[i] = i;
		// pthread_create(gdje upisati ID niti, atributi (NULL = podrazumijevani),
		//                funkcija koju nit izvrsava, argument te funkcije)
		// Vraca 0 ako je uspio; u slucaju greske ne vraca -1, nego kod greske.
		if(pthread_create(&niti[i], NULL, posao, &ids[i]) != 0){
			perror("pthread_create");
			exit(1);
		}
		// main ne ceka - odmah pravi sljedecu nit, a napravljene vec rade
	}

	printf("main: napravio %d niti, cekam ih...\n", N);

	for(int i = 0; i < N; i++){
		// pthread_join(koja nit, gdje upisati njenu povratnu vrijednost)
		// blokira dok nit ne zavrsi; NULL = povratna vrijednost nas ne zanima.
		// Kad main ne bi cekao, return iz main-a bi ugasio cijeli proces - i sve niti.
		pthread_join(niti[i], NULL);
		printf("main: nit %d zavrsila\n", i);
	}
	return 0;
}
