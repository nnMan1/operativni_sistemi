// =====================================================================
// 14_exit_vs_pthread_exit.c -- return iz main-a ili pthread_exit u main-u
// =====================================================================
// return iz main-a (isto kao exit) zavrsava CIJELI proces - sa svim
// nitima, bez obzira na to da li su zavrsile posao. pthread_exit u main-u
// zavrsava samo glavnu nit; proces zivi dok ne zavrsi i posljednja nit.
//
// Pokretanje:
//   ./14_exit_vs_pthread_exit        -> main radi return: CIJELI proces se gasi, nit se prekida
//                                       (nit stigne do 2/5 ili 3/5, a "Nit je zavrsila..." se ne ispise)
//   ./14_exit_vs_pthread_exit niti   -> main radi pthread_exit: gasi se samo main nit, ostale rade dalje
//                                       (nit odbroji do 5/5 i ispise "Nit je zavrsila svoj posao.")
//
// Pouka: main treba da saceka svoje niti (pthread_join) prije return-a.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   unsigned sleep(unsigned sekunde)                                <unistd.h>
//       Uspava proces (nit) na zadati broj sekundi - proces je blokiran i ne
//       trosi procesor. Vraca 0, ili broj preostalih sekundi ako ga je
//       prekinuo signal.
//
//   int pthread_create(pthread_t *nit, const pthread_attr_t *attr,
//                      void *(*funkcija)(void *), void *arg)       <pthread.h>
//       Pravi novu nit koja izvrsava funkcija(arg); ID nove niti upise u *nit.
//       attr = NULL znaci podrazumijevane atribute.
//       Vraca 0 ako je uspio, a kod greske (NE -1) ako nije.
//
//   int strcmp(const char *a, const char *b)                        <string.h>
//       Poredi dva stringa; vraca 0 ako su jednaki.
//
//   void pthread_exit(void *rezultat)                              <pthread.h>
//       Zavrsava TEKUCU nit; rezultat preuzima pthread_join. Pozvan u main-u
//       zavrsava samo glavnu nit - proces zivi dok rade ostale niti.
// =====================================================================
#include <stdio.h>
#include <string.h>	// strcmp
#include <unistd.h>	// sleep
#include <pthread.h>

// nit radi oko 5 sekundi
void *posao(void *arg){
	for(int i = 1; i <= 5; i++){
		printf("Nit radi... %d/5\n", i);
		sleep(1);
	}
	printf("Nit je zavrsila svoj posao.\n");
	return NULL;
}

int main(int argc, char *argv[]){
	pthread_t nit;
	pthread_create(&nit, NULL, posao, NULL);	// posljednji NULL - nit ne dobija argument

	sleep(2);	// main radi 2 s - krace od niti

	// argument "niti" u komandnoj liniji bira drugu varijantu
	if(argc > 1 && strcmp(argv[1], "niti") == 0){
		printf("main: pthread_exit - nit nastavlja\n");
		// zavrsava se SAMO glavna nit; ostale niti rade dalje,
		// a proces se gasi kad zavrsi i posljednja
		pthread_exit(NULL);
	}

	printf("main: return - gasi se cijeli proces\n");
	// return iz main-a = exit(0): jezgro gasi proces i SVE njegove niti,
	// iako nit jos nije zavrsila svoj posao
	return 0;
}
