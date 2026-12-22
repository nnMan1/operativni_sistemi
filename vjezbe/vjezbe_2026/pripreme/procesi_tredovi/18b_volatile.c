// =====================================================================
// 18b_volatile.c -- kada volatile JESTE potreban: zastavica iz handlera
// =====================================================================
// U 16_trka_niti.c volatile ne bi pomogao: niti rade PARALELNO, svaka na
// svom jezgru, a volatile ne cini brojac++ atomskim. Ovdje je drugacije.
//
// main se vrti u petlji dok zastavica ne postane 1. Postavlja je handler
// za SIGALRM, koji stize poslije 1 s (alarm(1)). Handler NE radi paralelno
// sa main-om: signal prekine main, handler se izvrsi na istoj niti, pa
// main nastavi. Nema trke izmedju jezgara - jedini problem je KOMPAJLER:
//
//   while(!stani) krugova++;
//
// U tijelu petlje niko ne mijenja stani (nema ni poziva funkcija), pa
// optimizator (-O2) zakljuci da je stani u petlji uvijek ista: procita je
// JEDNOM, prije petlje, i napravi beskonacnu petlju. Handler upise 1 u
// memoriju, ali petlja tu memoriju vise ne cita.
//
// volatile kaze kompajleru: ova promjenljiva moze da se promijeni "sa
// strane" (handler, hardver), pa je citaj iz memorije pri SVAKOM pristupu.
// Tada petlja primijeti promjenu.
//
// Pravilo:
//   zastavica izmedju handlera i main-a -> volatile sig_atomic_t
//   podaci koje dijele NITI              -> mutex ili atomske operacije
//
// Kompajliranje - bitno je -O2 (make ovaj fajl kompajlira sa -O2):
//   gcc -Wall -O2 18b_volatile.c -o 18b_volatile
// Pokretanje:
//   ./18b_volatile       - volatile zastavica: zavrsi poslije 1 s
//   ./18b_volatile bez   - obicna zastavica: ne zavrsi nikad (Ctrl+C)
// Bez -O2 zavrse oba nacina: kompajler tada svaki put cita memoriju.
// Greska se pojavi tek kad se ukljuci optimizacija.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int strcmp(const char *a, const char *b)                        <string.h>
//       Poredi dva stringa; vraca 0 ako su jednaki.
//
//   sighandler_t signal(int sig, sighandler_t akcija)               <signal.h>
//       Odredjuje sta proces radi kad mu stigne signal sig: SIG_DFL
//       (podrazumijevana akcija), SIG_IGN (ignorisi) ili funkcija void f(int)
//       (handler). Samo REGISTRUJE reakciju - ne salje signal.
//       Vraca prethodnu akciju, ili SIG_ERR kod greske (npr. za SIGKILL).
//
//   unsigned alarm(unsigned sekunde)                                <unistd.h>
//       Trazi od jezgra da procesu posalje SIGALRM za zadati broj sekundi.
//       Ne ceka - vraca se odmah. Podrazumijevana akcija za SIGALRM je
//       gasenje procesa, zato prije alarm-a registrujemo handler.
//       Vraca broj sekundi preostalih do ranijeg alarma, ili 0.
//
//   sig_atomic_t                                                    <signal.h>
//       Cijeli broj koji se cita i upisuje JEDNOM instrukcijom, pa signal
//       ne moze da prekine upis "na pola".
// =====================================================================
#include <stdio.h>
#include <string.h>	// strcmp
#include <unistd.h>	// alarm
#include <signal.h>	// signal, SIGALRM, sig_atomic_t

// Dvije zastavice - razlikuju se SAMO u rijeci volatile.
volatile sig_atomic_t stani_volatile = 0;
sig_atomic_t stani_obicna = 0;

// Handler postavi obje zastavice; main u petlji gleda samo jednu.
void handler(int sig){
	stani_volatile = 1;
	stani_obicna = 1;
}

int main(int argc, char *argv[]){
	int bez = (argc > 1 && strcmp(argv[1], "bez") == 0);

	signal(SIGALRM, handler);
	alarm(1);	// za 1 s jezgro posalje SIGALRM ovom procesu

	printf("%s zastavica, cekam SIGALRM...\n", bez ? "Obicna" : "volatile");

	long krugova = 0;
	if(bez) while(!stani_obicna) krugova++;		// sa -O2: zastavica se procita samo jednom
	else    while(!stani_volatile) krugova++;	// zastavica se cita u svakom krugu

	printf("Petlja stala poslije %ld krugova.\n", krugova);
	return 0;
}
