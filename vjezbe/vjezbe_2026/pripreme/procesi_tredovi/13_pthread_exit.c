// =====================================================================
// 13_pthread_exit.c -- nit vraca rezultat: pthread_exit + pthread_join
// =====================================================================
// pthread_exit zavrsava nit i ostavlja povratnu vrijednost koju preuzima
// pthread_join. Slicno je kao exit(kod) + waitpid kod procesa, ali nit
// moze vratiti bilo kakav podatak (pokazivac), a ne samo broj 0..255.
// Ovdje dvije niti racunaju zbir brojeva od 1 do n i vracaju rezultat.
//
// Povratna vrijednost mora biti na hipu (malloc) ili globalna - NE adresa
// lokalne promjenljive, jer stek niti nestaje kad nit zavrsi.
//
// Pokretanje:   ./13_pthread_exit
// Ocekivano:    Zbir 1..100 = 5050, Zbir 1..1000 = 500500
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   void *malloc(size_t n);  void free(void *p)                     <stdlib.h>
//       malloc zauzme n bajtova na hipu i vrati adresu (NULL ako ne uspije);
//       free oslobodi memoriju koju je vratio malloc.
//
//   void pthread_exit(void *rezultat)                              <pthread.h>
//       Zavrsava TEKUCU nit; rezultat preuzima pthread_join. Pozvan u main-u
//       zavrsava samo glavnu nit - proces zivi dok rade ostale niti.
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
#include <stdlib.h>	// malloc, free
#include <pthread.h>

void *zbir(void *arg){
	// Trik: n nije poslat kao pokazivac na broj, nego je SAM BROJ upisan
	// u void* (vidi pthread_create u main-u). Kastovanjem nazad u long
	// dobijamo broj. Radi jer je na Linuxu long iste velicine kao pokazivac.
	long n = (long)arg;

	// rezultat je na hipu, pa ostaje i poslije kraja niti
	long *rezultat = malloc(sizeof(long));
	*rezultat = 0;
	for(long i = 1; i <= n; i++) *rezultat += i;

	// GRESKA bi bila:   long r = ...;  pthread_exit(&r);
	// r je na steku niti, koji nestaje - main bi citao memoriju koja vise ne vazi.

	pthread_exit(rezultat);	// isto kao: return rezultat;
}

int main(){
	pthread_t n1, n2;

	// argument je broj "zapakovan" u void*; 100L je konstanta tipa long
	pthread_create(&n1, NULL, zbir, (void*)100L);
	pthread_create(&n2, NULL, zbir, (void*)1000L);

	long *r1, *r2;
	// pthread_join upisuje povratnu vrijednost niti (tipa void*) na adresu
	// koju mu damo - zato saljemo &r1 (adresu pokazivaca), kastovanu u void**
	pthread_join(n1, (void**)&r1);
	pthread_join(n2, (void**)&r2);

	printf("Zbir 1..100  = %ld\n", *r1);
	printf("Zbir 1..1000 = %ld\n", *r2);

	// memoriju je zauzela nit, ali hip je zajednicki - oslobadja je main
	free(r1);
	free(r2);
	return 0;
}
