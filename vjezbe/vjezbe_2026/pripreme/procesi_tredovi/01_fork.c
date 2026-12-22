// =====================================================================
// 01_fork.c -- fork(): pravljenje novog procesa
// =====================================================================
// fork() pravi novi proces (DIJETE) koji je kopija procesa koji ga je
// pozvao (RODITELJ). Dijete nastavlja izvrsavanje od iste tacke - odmah
// poslije fork(). Funkcija se poziva JEDNOM, a vraca se DVA puta:
//   u roditelju vraca PID djeteta (> 0)
//   u djetetu vraca 0
//   -1 ako nije uspio (dijete nije napravljeno)
// Po povratnoj vrijednosti svaki proces zna "ko je" i bira svoju granu if-a.
//
// Pokretanje:   ./01_fork
//
// Sta posmatrati:
//   - "Prije fork-a" se ispise jednom, a "Kraj programa" DVA puta;
//   - PPID djeteta je jednak PID-u roditelja;
//   - PPID roditelja je PID shell-a iz kog je program pokrenut;
//   - redoslijed linija [DIJETE] i [RODITELJ] nije uvijek isti -
//     o tome odlucuje rasporedjivac (scheduler).
//
// Probajte:   ./01_fork | cat
//   "Prije fork-a" se sada ispise DVA puta! Kad izlaz nije terminal, printf
//   ne ispisuje odmah, nego puni bafer. fork kopira i taj bafer, pa ga
//   kasnije isprazne oba procesa. Lijek: fflush(stdout) prije fork().
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   pid_t getpid(void)                                              <unistd.h>
//       Vraca PID tekuceg procesa. Uvijek uspijeva.
//
//   pid_t fork(void)                                                <unistd.h>
//       Pravi novi proces (dijete) kao kopiju tekuceg procesa (roditelja).
//       Vraca: PID djeteta u roditelju, 0 u djetetu, -1 ako ne uspije.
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
//   pid_t getppid(void)                                             <unistd.h>
//       Vraca PID roditelja tekuceg procesa. Uvijek uspijeva.
//
//   pid_t wait(int *status)                                       <sys/wait.h>
//       Ceka da zavrsi BILO KOJE dijete i "pokupi" ga (nema vise zombija).
//       Ako status nije NULL, upise u *status podatke o zavrsetku djeteta
//       (citaju se makroima WIFEXITED, WEXITSTATUS...).
//       Vraca: PID zavrsenog djeteta; -1 ako proces nema (vise) djece.
// =====================================================================
#include <stdio.h>	// printf, perror
#include <stdlib.h>	// exit
#include <unistd.h>	// fork, getpid, getppid
#include <sys/wait.h>	// wait

int main(){
	// do ovog trenutka postoji samo jedan proces
	// getpid() vraca PID tekuceg procesa
	printf("Prije fork-a: PID=%d\n", getpid());

	pid_t pid = fork();	// od ove linije postoje DVA procesa koja izvrsavaju isti kod

	if(pid < 0){
		// fork nije uspio (npr. dostignut je limit broja procesa)
		perror("fork");	// ispise "fork: " i opis greske iz errno
		exit(1);
	}

	if(pid == 0){
		// dijete: fork je vratio 0
		// getppid() vraca PID roditelja
		printf("[DIJETE]   PID=%d, PPID=%d, fork je vratio %d\n", getpid(), getppid(), pid);
	}else{
		// roditelj: fork je vratio PID djeteta
		printf("[RODITELJ] PID=%d, PPID=%d, fork je vratio %d\n", getpid(), getppid(), pid);
		// Cekamo da dijete zavrsi; NULL = ne zanima nas njegov izlazni status.
		// Bez wait-a roditelj bi mogao zavrsiti prvi: dijete bi ispisivalo
		// poslije prompta shell-a, a kao PPID bi vidjelo proces koji ga je usvojio.
		wait(NULL);
	}

	// ovu liniju izvrsavaju OBA procesa - poslije if-a njihovi putevi se spajaju
	printf("Kraj programa (PID=%d)\n", getpid());
	return 0;
}
