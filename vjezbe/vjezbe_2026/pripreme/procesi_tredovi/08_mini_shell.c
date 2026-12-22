// =====================================================================
// 08_mini_shell.c -- mini shell: citaj -> fork -> execvp -> waitpid
// =====================================================================
// Ovako u sustini radi bash:
//   1. ispise prompt i procita liniju sa tastature;
//   2. rastavi je na rijeci (ime programa + argumenti);
//   3. fork() - napravi dijete;
//   4. dijete execvp()-om postane trazeni program;
//   5. shell (roditelj) waitpid()-om ceka da komanda zavrsi, pa sve ispocetka.
//
// Pokretanje:   ./08_mini_shell
//   mini-shell> ls -l
//   mini-shell> sleep 3        (prompt se vraca tek poslije 3 s - shell ceka)
//   mini-shell> nepostoji      (execvp ne uspije -> kod 127, kao u bash-u)
//   mini-shell> exit           (ili Ctrl+D)
//
// Probajte:
//   - cd /tmp, pa pwd: direktorijum se NE mijenja. cd ne moze biti poseban
//     program - promijenio bi direktorijum samo djetetu, koje odmah zavrsi.
//     Zato je cd (kao i exit) ugradjena komanda koju izvrsava sam shell,
//     bez fork-a.
//   - sleep 100, pa Ctrl+C: ugase se i sleep i mini shell. Ctrl+C dobijaju
//     svi procesi grupe u prvom planu, a mini shell ne obradjuje SIGINT
//     (vidi 10_signali_terminal.c).
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int fflush(FILE *tok)                                            <stdio.h>
//       Odmah ispise sve sto je printf zadrzao u baferu toka (npr. stdout).
//
//   char *fgets(char *buf, int n, FILE *tok)                         <stdio.h>
//       Procita jednu liniju (najvise n-1 znakova, zajedno sa '\n') u buf i
//       doda '\0'. Vraca buf, ili NULL na kraju ulaza (Ctrl+D) ili kod greske.
//
//   char *strtok(char *s, const char *razdvajaci)                   <string.h>
//       Dijeli string na rijeci. Prvi poziv (sa s) vraca prvu rijec, svaki
//       sljedeci poziv sa NULL umjesto s vraca sljedecu rijec; NULL kad rijeci
//       vise nema. MIJENJA s: na kraj svake rijeci upise '\0'.
//
//   int strcmp(const char *a, const char *b)                        <string.h>
//       Poredi dva stringa; vraca 0 ako su jednaki.
//
//   pid_t fork(void)                                                <unistd.h>
//       Pravi novi proces (dijete) kao kopiju tekuceg procesa (roditelja).
//       Vraca: PID djeteta u roditelju, 0 u djetetu, -1 ako ne uspije.
//
//   int execvp(const char *program, char *const argv[])             <unistd.h>
//       Kao execve, ali: argumenti su u nizu zavrsenom sa NULL (v = vector);
//       program se trazi u direktorijumima iz PATH (p = path); okruzenje se
//       nasljeduje. Vraca -1 samo kod greske.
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
//   pid_t waitpid(pid_t pid, int *status, int opcije)             <sys/wait.h>
//       Kao wait, ali ceka odredjeno dijete (pid; -1 = bilo koje).
//       opcije: 0 = blokiraj dok dijete ne zavrsi;
//               WNOHANG = ne cekaj, samo provjeri da li je dijete zavrsilo.
//       Vraca: PID pokupljenog djeteta; 0 ako dijete jos radi (samo uz
//       WNOHANG); -1 kod greske (npr. nema takvog djeteta).
//
//   WEXITSTATUS(status)                                           <sys/wait.h>
//       Makro: izlazni kod djeteta - broj koji je dijete dalo exit-u ili
//       return-u iz main-a (0..255). Ima smisla samo ako je WIFEXITED tacno.
//       status je int u koji jezgro "pakuje" vise podataka (kako je dijete
//       zavrsilo, izlazni kod, broj signala), a makro izdvaja jedan od njih;
//       na Linuxu je WEXITSTATUS(s) zapravo (s >> 8) & 0xFF.
// =====================================================================
#include <stdio.h>	// printf, fgets, perror
#include <stdlib.h>	// exit
#include <string.h>	// strtok, strcmp
#include <unistd.h>	// fork, execvp
#include <sys/wait.h>	// waitpid

#define MAX_ARG 32	// najvise rijeci u komandi (zajedno sa imenom programa)

int main(){
	char linija[256];	// ovdje se smjesta procitana komanda

	while(1){
		printf("mini-shell> ");
		// prompt nema '\n', pa ga printf ne bi odmah ispisao - fflush ga salje na ekran
		fflush(stdout);

		// fgets cita jednu liniju, zajedno sa '\n' na kraju.
		// Vraca NULL kad ulaz zavrsi - na terminalu je to Ctrl+D.
		if(fgets(linija, sizeof(linija), stdin) == NULL) break;	// Ctrl+D

		// rastavimo liniju na rijeci
		// npr. "ls -l /tmp\n"  ->  argv = {"ls", "-l", "/tmp", NULL}
		char *argv[MAX_ARG];
		int argc = 0;
		// strtok vraca prvu rijec; razdvajaci su razmak, tab i novi red.
		// strtok MIJENJA niz linija: na kraj svake rijeci upise '\0', a argv[i]
		// pokazuju na pocetke rijeci unutar niza linija (nema kopiranja).
		char *rijec = strtok(linija, " \t\n");
		// MAX_ARG - 1: jedno mjesto ostavljamo za zavrsni NULL
		while(rijec != NULL && argc < MAX_ARG - 1){
			argv[argc++] = rijec;
			rijec = strtok(NULL, " \t\n");	// NULL = nastavi u istom stringu
		}
		argv[argc] = NULL;	// execvp zahtijeva da se niz argumenata zavrsi sa NULL

		if(argc == 0) continue;	// prazna linija - samo novi prompt
		if(strcmp(argv[0], "exit") == 0) break;

		pid_t pid = fork();
		if(pid == 0){
			// dijete postaje trazeni program; slovo p = program se trazi
			// u PATH-u, pa radi "ls", a ne samo "/bin/ls"
			execvp(argv[0], argv);
			// ovdje se stize samo ako program nije pronadjen ili pokrenut
			perror(argv[0]);
			exit(127);	// 127 = "komanda nije pronadjena" (konvencija iz bash-a)
		}

		// roditelj (shell) ceka da komanda zavrsi, tek onda novi prompt
		int status;
		waitpid(pid, &status, 0);
		// WEXITSTATUS(status) = izlazni kod komande (0 = uspjeh).
		// Napomena: ako je komanda ubijena signalom, WEXITSTATUS nema smisla -
		// tada treba provjeriti WIFSIGNALED i WTERMSIG (vidi 09).
		printf("[PID=%d, kod=%d]\n", pid, WEXITSTATUS(status));
	}

	printf("\nDovidjenja!\n");
	return 0;
}
