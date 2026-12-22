// =====================================================================
// 12_niti_dijele_memoriju.c -- niti DIJELE adresni prostor
// =====================================================================
// Isti eksperiment kao 02_adresni_prostor.c, ali sa niti umjesto procesa.
// Za razliku od fork-a, nit NE dobija kopiju memorije: sve niti jednog
// procesa vide iste globalne promjenljive, isti hip i isti kod.
// Svaka nit ima samo svoj stek i svoje registre.
//
// Pokretanje:   ./12_niti_dijele_memoriju
//
// Sta posmatrati:
//   - nit promijeni globalna i *dinamicka na 110 i 130;
//   - main poslije toga vidi IZMIJENJENE vrijednosti, na istim adresama.
//     U 02 je roditelj vidio stare vrijednosti (10 i 30).
//
// Cijena dijeljenja: kad vise niti istovremeno mijenja iste podatke,
// nastaju greske (vidi 16_trka_niti.c).
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   void *malloc(size_t n);  void free(void *p)                     <stdlib.h>
//       malloc zauzme n bajtova na hipu i vrati adresu (NULL ako ne uspije);
//       free oslobodi memoriju koju je vratio malloc.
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

int globalna = 10;	// segment podataka - zajednicki za sve niti

void *posao(void *arg){
	// void* se u C-u automatski pretvara u int*, pa kast nije potreban
	int *dinamicka = arg;	// isti pokazivac koji je main poslao

	// nit mijenja ISTU memoriju koju koristi i main - ne kopiju
	globalna += 100;
	*dinamicka += 100;
	printf("[NIT]  globalna=%d (%p), dinamicka=%d (%p)\n",
		globalna, (void*)&globalna, *dinamicka, (void*)dinamicka);
	return NULL;
}

int main(){
	int *dinamicka = malloc(sizeof(int));	// hip - takodje zajednicki za sve niti
	*dinamicka = 30;

	pthread_t nit;
	// niti saljemo pokazivac na hip memoriju (int* -> void* automatski)
	pthread_create(&nit, NULL, posao, dinamicka);
	// cekamo da nit zavrsi izmjene - tek onda citamo
	// (bez join-a bi main mogao procitati vrijednosti prije nego sto ih nit promijeni)
	pthread_join(nit, NULL);

	// main vidi izmjene koje je napravila nit
	printf("[MAIN] globalna=%d (%p), dinamicka=%d (%p)\n",
		globalna, (void*)&globalna, *dinamicka, (void*)dinamicka);

	free(dinamicka);	// jedna memorija -> jedan free (u 02 su bila dva, po jedan u svakom procesu)
	return 0;
}
