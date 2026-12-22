// =====================================================================
// 03_wait_zombi.c -- waitpid, izlazni status i zombi procesi
// =====================================================================
// Kad proces zavrsi, jezgro ne brise odmah sve o njemu: cuva njegov PID i
// izlazni status dok ih roditelj ne preuzme pozivom wait/waitpid. Proces
// koji je zavrsio, a roditelj ga jos nije "pokupio", zove se ZOMBI: ne
// izvrsava se i ne zauzima memoriju, ali zauzima mjesto u tabeli procesa.
//
// Pokretanje:   ./03_wait_zombi
// U narednih 15 s, dok roditelj spava, u DRUGOM terminalu:
//   ps -o pid,ppid,stat,cmd --ppid <PID roditelja>
//   -> dijete ima stanje Z i oznaku <defunct>
// Poslije waitpid-a (u posljednjih 5 s) ista komanda vise ne prikazuje dijete.
//
// Probajte, dok je dijete zombi:
//   kill -9 <PID djeteta>    -> nista se ne desava: zombi je vec zavrsio
//   kill -9 <PID roditelja>  -> roditelj nestane, zombija usvaja PID 1
//                               (ili "subreaper") i odmah ga pokupi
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
//   void exit(int kod)                                              <stdlib.h>
//       Zavrsava proces sa izlaznim kodom kod (0 = uspjeh, ostalo = greska).
//       Prije toga isprazni stdio bafere (sve sto je printf zadrzao).
//       return kod; iz main-a radi isto.
//
//   unsigned sleep(unsigned sekunde)                                <unistd.h>
//       Uspava proces (nit) na zadati broj sekundi - proces je blokiran i ne
//       trosi procesor. Vraca 0, ili broj preostalih sekundi ako ga je
//       prekinuo signal.
//
//   pid_t waitpid(pid_t pid, int *status, int opcije)             <sys/wait.h>
//       Kao wait, ali ceka odredjeno dijete (pid; -1 = bilo koje).
//       opcije: 0 = blokiraj dok dijete ne zavrsi;
//               WNOHANG = ne cekaj, samo provjeri da li je dijete zavrsilo.
//       Vraca: PID pokupljenog djeteta; 0 ako dijete jos radi (samo uz
//       WNOHANG); -1 kod greske (npr. nema takvog djeteta).
//
//   WIFEXITED(status)                                             <sys/wait.h>
//       Makro: tacno (!= 0) ako je dijete zavrsilo normalno - pozivom exit
//       ili return-om iz main-a.
//
//   WEXITSTATUS(status)                                           <sys/wait.h>
//       Makro: izlazni kod djeteta - broj koji je dijete dalo exit-u ili
//       return-u iz main-a (0..255). Ima smisla samo ako je WIFEXITED tacno.
//       status je int u koji jezgro "pakuje" vise podataka (kako je dijete
//       zavrsilo, izlazni kod, broj signala), a makro izdvaja jedan od njih;
//       na Linuxu je WEXITSTATUS(s) zapravo (s >> 8) & 0xFF.
//
//   WIFSIGNALED(status)                                           <sys/wait.h>
//       Makro: tacno (!= 0) ako je dijete ubijeno signalom.
//
//   WTERMSIG(status)                                              <sys/wait.h>
//       Makro: broj signala koji je ubio dijete (npr. 9 za SIGKILL).
//       Ima smisla samo ako je WIFSIGNALED tacno.
// =====================================================================
#include <stdio.h>
#include <stdlib.h>	// exit
#include <unistd.h>	// fork, sleep, getpid
#include <sys/wait.h>	// waitpid i makroi WIFEXITED, WEXITSTATUS...

int main(){
	pid_t pid = fork();

	if(pid == 0){
		printf("[DIJETE]   PID=%d, zavrsavam sa exit(42)\n", getpid());
		// 42 je izlazni kod koji ce roditelj procitati.
		// Prenosi se samo najnizih 8 bita (0..255): exit(300) bi dao 44.
		exit(42);
	}

	// roditelj namjerno ne poziva wait odmah - za to vrijeme dijete je zombi
	printf("[RODITELJ] PID=%d, spavam 15s - dijete je sada zombi\n", getpid());
	sleep(15);

	int status;	// waitpid ovdje upisuje "zapakovane" podatke o zavrsetku djeteta
	// waitpid(koje dijete, gdje upisati status, opcije)
	//   pid - cekamo bas ovo dijete (-1 bi znacilo: bilo koje)
	//   0   - bez opcija: blokiraj dok dijete ne zavrsi (ovdje je vec zavrsilo)
	// Vraca PID pokupljenog djeteta; od tog trenutka zombija vise nema.
	pid_t zavrsio = waitpid(pid, &status, 0);

	// status se ne cita direktno, nego makroima iz <sys/wait.h>
	if(WIFEXITED(status)){
		// dijete je zavrsilo normalno (exit ili return iz main-a)
		printf("[RODITELJ] dijete %d je zavrsilo sa kodom %d\n", zavrsio, WEXITSTATUS(status));
	}else if(WIFSIGNALED(status)){
		// dijete je ubijeno signalom - ovdje se ne desava jer dijete
		// odmah zavrsi (vidi 09_signali_kill.c)
		printf("[RODITELJ] dijete %d je ubijeno signalom %d\n", zavrsio, WTERMSIG(status));
	}

	sleep(5);	// sada u ps vise nema zombija
	return 0;
}
