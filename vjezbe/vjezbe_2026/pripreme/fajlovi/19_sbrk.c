// =====================================================================
// 19_sbrk.c -- dodjela memorije pomjeranjem "break" pokazivaca: sbrk()
// =====================================================================
// Heap procesa je dio adresnog prostora iza podataka (vidi skriptu,
// poglavlje o procesima). Njegov kraj se zove "program break". sbrk(n)
// pomjera taj kraj za n bajtova i vraca STARI kraj, tj. pocetak novog
// bloka. Zato mem dobija adresu koja je odmah iza prethodnog heap-a.
//
// Program trazi 1000 int-ova (4000 B), upise i-ti element = 3*i, pa ispise
// prvih deset. Na kraju sbrk(-size) vraca break na pocetnu vrijednost.
//
// Ocekivani ispis:
//   mem[0]=0
//   mem[1]=3
//   ...
//   mem[9]=27
//
// Napomene:
//   - sbrk ne provjerava gresku: u urednom kodu treba provjeriti da li je
//     povratna vrijednost (void *)-1.
//   - U praksi se koristi malloc()/free(), koji sbrk() koristi ispod haube
//     za male blokove. sbrk je ovdje da se vidi mehanizam.
//
// ---------------------------------------------------------------------
// Funkcije u ovom primjeru
// ---------------------------------------------------------------------
//   void *sbrk(intptr_t n)                                        <unistd.h>
//       Pomjera program break za n bajtova. Vraca stari break, ili (void*)-1.
// =====================================================================

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int main(){
	int* mem;
	int n = 1000;
	int size = n*sizeof(int);
	mem = sbrk(size);
	
	for(int i=0; i<1000; i++){
		mem[i] = i*3;
	}

	for(int i=0; i<10; i++){
		printf("mem[%d]=%d\n", i, mem[i]);
	}

	sbrk(-size); // free
	return 0;

}
