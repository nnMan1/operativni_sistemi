// =====================================================================
// 10_signali_terminal.c -- obrada vise signala pomocu sigaction
// =====================================================================
// Proces koji reaguje na signale poslate iz terminala:
//   Ctrl+C              -> SIGINT  (brojimo, gasimo se tek na treci)
//   kill -USR1 <PID>    -> SIGUSR1 (ispise status i nastavlja)
//   kill <PID>          -> SIGTERM (uredan izlaz)
//   kill -9 <PID>       -> SIGKILL (ne moze se uhvatiti - proces nestaje odmah)
//   Ctrl+Z / fg         -> SIGTSTP / SIGCONT (pauza / nastavak)
// SIGKILL, SIGTSTP i SIGCONT program ne obradjuje - za njih vazi
// podrazumijevana akcija, koja radi upravo to sto je napisano.
//
// Ctrl+C i Ctrl+Z salje drajver terminala (dio jezgra). Komanda kill je
// obican program koji poziva sistemski poziv kill() - isto kao roditelj u 09.
//
// Pokretanje:   ./10_signali_terminal   (program ispise svoj PID)
// U DRUGOM terminalu: kill -USR1 <PID>, kill <PID>, kill -9 <PID>
// Poslije zavrsetka programa: echo $?
//   0   - program je zavrsio sam (3x Ctrl+C ili uhvacen SIGTERM)
//   137 - ubio ga je SIGKILL (128 + 9)
//
// Obrazac "zastavica": handler samo postavi globalnu promjenljivu, a sav
// pravi posao (printf, izlaz iz petlje) radi main. Razlog: handler moze
// prekinuti main u bilo kojoj tacki - cak i usred printf-a - pa printf
// u handleru nije bezbjedan (man 7 signal-safety).
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int sigemptyset(sigset_t *skup)                                 <signal.h>
//       Isprazni skup signala (sigset_t) - u njemu nema nijednog signala.
//
//   int sigaction(int sig, const struct sigaction *nova,
//                 struct sigaction *stara)                          <signal.h>
//       Preporuceni nacin da se odredi reakcija na signal sig. Reakcija se
//       opisuje strukturom: sa_handler (SIG_DFL, SIG_IGN ili funkcija),
//       sa_mask (signali blokirani dok handler radi), sa_flags (opcije).
//       Ako stara nije NULL, u nju upise prethodno podesavanje.
//       Vraca 0, ili -1 kod greske (npr. za SIGKILL i SIGSTOP).
//
//   pid_t getpid(void)                                              <unistd.h>
//       Vraca PID tekuceg procesa. Uvijek uspijeva.
//
//   unsigned sleep(unsigned sekunde)                                <unistd.h>
//       Uspava proces (nit) na zadati broj sekundi - proces je blokiran i ne
//       trosi procesor. Vraca 0, ili broj preostalih sekundi ako ga je
//       prekinuo signal.
// =====================================================================
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>	// sleep, getpid
#include <signal.h>	// sigaction, sigemptyset, SIGINT...

// Zastavice koje postavlja handler, a cita main.
//   volatile     - kompajler mora svaki put da cita vrijednost iz memorije.
//                  Bez toga bi mogao zakljuciti da se u petlji ne mijenja,
//                  drzati je u registru, i petlja ne bi primijetila signal.
//   sig_atomic_t - cijeli broj koji se cita i upisuje JEDNOM instrukcijom,
//                  pa signal ne moze da prekine upis "na pola".
volatile sig_atomic_t broj_sigint = 0;		// koliko je puta stigao SIGINT
volatile sig_atomic_t trazen_status = 0;	// 1 = stigao je SIGUSR1, treba ispisati status
volatile sig_atomic_t kraj = 0;			// 1 = stigao je SIGTERM, treba zavrsiti

// Jedan handler za tri signala - koji je stigao, vidi se iz argumenta sig.
// Handler radi sto manje: samo postavi zastavicu i vrati se.
void handler(int sig){
	if(sig == SIGINT) broj_sigint++;
	else if(sig == SIGUSR1) trazen_status = 1; //Podrazumijevana akcija je gašenje procesa.
	else if(sig == SIGTERM) kraj = 1;
}

int main(){
	// struct sigaction opisuje KAKO reagovati na signal
	struct sigaction sa;
	sa.sa_handler = handler;	// funkcija koja se poziva (moze i SIG_IGN ili SIG_DFL)
	sigemptyset(&sa.sa_mask);	// dok handler radi, ne blokiraj DODATNE signale
					// (signal koji se obradjuje blokiran je automatski)
	sa.sa_flags = 0;		// bez posebnih opcija - npr. bez SA_RESTART,
					// pa signal prekida sleep (vidi petlju ispod)

	// sigaction(koji signal, nova podesavanja, gdje sacuvati stara - NULL = nigdje)
	// Isto podesavanje (isti handler) koristimo za sva tri signala.
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGTERM, &sa, NULL);
	// SIGKILL i SIGSTOP se ne mogu podesiti - sigaction bi vratio -1 (EINVAL)

	printf("PID=%d. Probaj Ctrl+C, kill -USR1 %d, kill %d\n", getpid(), getpid(), getpid());

	int brojac = 0;
	// petlja se vrti dok handler ne postavi kraj ili dok ne stignu 3 SIGINT-a
	while(!kraj && broj_sigint < 3){
		sleep(1);	// signal prekida sleep, pa odmah reagujemo
		// brojac broji prolaze kroz petlju. Svaki signal skrati jedan sleep,
		// pa je "radim N s" priblizno vrijeme - malo vise od stvarnog.
		brojac++;

		// ovdje, u main-u (a ne u handleru), smijemo da koristimo printf
		if(trazen_status){
			printf("Status: radim %d s, primio %d x SIGINT\n", brojac, broj_sigint);
			trazen_status = 0;	// spustamo zastavicu - cekamo sljedeci SIGUSR1
		}
	}

	// iz petlje se izlazi uredno - ovdje bi isao kod za pospremanje
	// (zatvaranje fajlova, brisanje privremenih fajlova...)
	if(kraj) printf("Primio SIGTERM, izlazim uredno.\n");
	else printf("Tri puta Ctrl+C, dosta je.\n");
	return 0;
}
