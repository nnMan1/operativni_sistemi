// =====================================================================
// 04_vise_procesa.c -- vise djece i cekanje na svu djecu
// =====================================================================
// Roditelj u petlji pravi N djece. Svako dijete "radi" (spava) i+1 sekundi
// i zavrsava sa izlaznim kodom i. Roditelj ceka svu djecu, redom kojim
// zavrsavaju.
//
// Pokretanje:   ./04_vise_procesa
//
// Sta posmatrati:
//   - sva djeca rade ISTOVREMENO: program traje oko 5 s, a ne 1+2+3+4+5 = 15 s;
//   - "Zavrsio PID=..." se pojavljuje svake sekunde, redom kojim djeca zavrsavaju;
//   - izlazni kod svakog djeteta jednak je njegovom rednom broju i.
//
// Probajte:   zakomentarisati exit(i) u djetetu.
//   Dijete tada nastavlja petlju i pravi SVOJU djecu, ona svoju...
//   Umjesto 6 nastaje ukupno 2^5 = 32 procesa (vidi 05_fork_pitalica.c).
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
//   unsigned sleep(unsigned sekunde)                                <unistd.h>
//       Uspava proces (nit) na zadati broj sekundi - proces je blokiran i ne
//       trosi procesor. Vraca 0, ili broj preostalih sekundi ako ga je
//       prekinuo signal.
//
//   void exit(int kod)                                              <stdlib.h>
//       Zavrsava proces sa izlaznim kodom kod (0 = uspjeh, ostalo = greska).
//       Prije toga isprazni stdio bafere (sve sto je printf zadrzao).
//       return kod; iz main-a radi isto.
//
//   pid_t wait(int *status)                                       <sys/wait.h>
//       Ceka da zavrsi BILO KOJE dijete i "pokupi" ga (nema vise zombija).
//       Ako status nije NULL, upise u *status podatke o zavrsetku djeteta
//       (citaju se makroima WIFEXITED, WEXITSTATUS...).
//       Vraca: PID zavrsenog djeteta; -1 ako proces nema (vise) djece.
//
//   WEXITSTATUS(status)                                           <sys/wait.h>
//       Makro: izlazni kod djeteta - broj koji je dijete dalo exit-u ili
//       return-u iz main-a (0..255). Ima smisla samo ako je WIFEXITED tacno.
//       status je int u koji jezgro "pakuje" vise podataka (kako je dijete
//       zavrsilo, izlazni kod, broj signala), a makro izdvaja jedan od njih;
//       na Linuxu je WEXITSTATUS(s) zapravo (s >> 8) & 0xFF.
// =====================================================================
#include <stdio.h>
#include <stdlib.h>	// exit
#include <unistd.h>	// fork, sleep, getpid
#include <sys/wait.h>	// wait, WEXITSTATUS

#define N 5	// broj djece

int main(){
	for(int i = 0; i < N; i++){
		pid_t pid = fork();
		if(pid == 0){
			// dijete ima svoju kopiju promjenljive i, pa zna koje je po redu
			// dijete NE SMIJE nastaviti petlju, zato exit
			printf("Dijete %d (PID=%d) radi %d sekundi\n", i, getpid(), i + 1);
			sleep(i + 1);	// simulacija posla
			exit(i);	// izlazni kod = redni broj djeteta
		}
		// roditelj ne ceka: odmah ide u sljedeci krug i pravi sljedece dijete
	}

	// roditelj ceka svu djecu, redom kojim zavrsavaju
	int status;
	pid_t pid;
	// wait ceka BILO KOJE dijete i vraca njegov PID.
	// Kad djece vise nema, vraca -1 (errno = ECHILD) i petlja se zavrsava.
	while((pid = wait(&status)) > 0){
		// WEXITSTATUS(status) izdvaja iz status-a izlazni kod djeteta -
		// broj koji je dijete dalo exit-u, ovdje i
		printf("Zavrsio PID=%d, kod=%d\n", pid, WEXITSTATUS(status));
	}

	printf("Sva djeca su zavrsila.\n");
	return 0;
}
