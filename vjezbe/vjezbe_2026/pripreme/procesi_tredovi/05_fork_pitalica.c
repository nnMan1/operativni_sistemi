// =====================================================================
// 05_fork_pitalica.c -- koliko procesa nastaje?
// =====================================================================
// Pitanje za studente: koliko puta ce se ispisati "Zdravo"?
//
// Odgovor: 2^3 = 8.
// Svaki fork() udvostruci broj procesa, jer i novo dijete nastavlja od
// iste tacke i izvrsava PREOSTALE fork()-ove:
//   poslije 1. fork-a:  2 procesa
//   poslije 2. fork-a:  4 procesa  (oba procesa izvrse 2. fork)
//   poslije 3. fork-a:  8 procesa  (sva 4 procesa izvrse 3. fork)
//
// Stablo procesa (P = pocetni proces):
//   P
//   +-- dijete iz 1. fork-a
//   |   +-- dijete iz 2. fork-a
//   |   |   +-- dijete iz 3. fork-a
//   |   +-- dijete iz 3. fork-a
//   +-- dijete iz 2. fork-a
//   |   +-- dijete iz 3. fork-a
//   +-- dijete iz 3. fork-a
//
// Pokretanje:   ./05_fork_pitalica
// Iz ispisanih parova (PID, roditelj) moze se nacrtati ovo stablo.
//
// Dodatno pitanje: sta se desi ako se iz 04_vise_procesa.c izbaci exit(i)
// iz djeteta? (Isti efekat: 2^5 = 32 procesa.)
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   pid_t fork(void)                                                <unistd.h>
//       Pravi novi proces (dijete) kao kopiju tekuceg procesa (roditelja).
//       Vraca: PID djeteta u roditelju, 0 u djetetu, -1 ako ne uspije.
//
//   pid_t getpid(void)                                              <unistd.h>
//       Vraca PID tekuceg procesa. Uvijek uspijeva.
//
//   pid_t getppid(void)                                             <unistd.h>
//       Vraca PID roditelja tekuceg procesa. Uvijek uspijeva.
//
//   pid_t wait(int *status)                                       <sys/wait.h>
//       Ceka da zavrsi BILO KOJE dijete i "pokupi" ga (nema vise zombija).
//       Ako status nije NULL, upise u *status podatke o zavrsetku djeteta
//       (citaju se makroima WIFEXITED, WEXITSTATUS...).
//       Vraca: PID zavrsenog djeteta; -1 ako proces nema (vise) djece.
// =====================================================================
#include <stdio.h>
#include <unistd.h>	// fork, getpid, getppid
#include <sys/wait.h>	// wait

int main(){
	fork();	// povratna vrijednost se ignorise - i roditelj i dijete idu dalje
	fork();	// ovo izvrsavaju 2 procesa -> nastaju jos 2
	fork();	// ovo izvrsavaju 4 procesa -> nastaju jos 4

	// ovu liniju izvrsava svih 8 procesa
	printf("Zdravo iz procesa %d (roditelj %d)\n", getpid(), getppid());

	// Svaki proces ceka SVOJU djecu (wait vraca -1 kad djece vise nema ili
	// ih proces nikad nije ni imao). Bez ovoga bi roditelj mogao zavrsiti prije
	// djeteta, pa bi dijete kao roditelja ispisalo proces koji ga je usvojio.
	while(wait(NULL) > 0);
	return 0;
}
