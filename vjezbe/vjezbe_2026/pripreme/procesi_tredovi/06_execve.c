// =====================================================================
// 06_execve.c -- fork + execve: pokretanje drugog programa
// =====================================================================
// execve() ZAMJENJUJE program koji proces izvrsava novim programom: kod,
// podaci, hip i stek starog programa nestaju, ucitava se novi program i
// krece od svog main-a. PID ostaje isti, kao i otvoreni fajlovi.
// Ako uspije, execve se NIKAD ne vraca - nema vise koda u koji bi se vratio.
//
// Tipicna upotreba: fork() + execve() u djetetu. Roditelj ostaje svoj
// program i ceka dijete - tako shell pokrece svaku komandu.
//
// Pokretanje:   ./06_execve
//
// Sta posmatrati:
//   - dijete ispise poruku, a zatim se pretvori u "ls -l /tmp";
//   - roditelj ispise izlazni kod ls-a (0 = uspjeh);
//   - ls vidi SAMO okruzenje iz envp (LANG=C), ne promjenljive shell-a,
//     pa je npr. format datuma engleski cak i kad je sistem na drugom jeziku.
//
// Probajte:
//   - "/bin/ls" promijeniti u "/bin/lsx" -> "execve: No such file or directory",
//     a roditelj ispise kod 1 (iz exit(1) ispod execve);
//   - "/tmp" promijeniti u nepostojeci direktorijum -> ls vraca kod 2;
//   - ./06_execve | cat -> poruka "[DIJETE] ... pokrecem /bin/ls" NESTANE:
//     printf je ostao u baferu, a execve brise memoriju starog programa
//     zajedno sa baferom. Lijek: fflush(stdout) prije execve (kao u 07).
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
//   int execve(const char *putanja, char *const argv[],
//              char *const envp[])                                  <unistd.h>
//       Zamjenjuje program tekuceg procesa programom iz fajla putanja; PID
//       ostaje isti. argv - argumenti novog programa, envp - njegovo okruzenje;
//       oba niza se zavrsavaju sa NULL. Trazi PUNU putanju (ne pretrazuje PATH).
//       Ako uspije, NE vraca se; vraca -1 samo kod greske.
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
#include <stdio.h>
#include <stdlib.h>	// exit
#include <unistd.h>	// fork, execve
#include <sys/wait.h>	// waitpid, WEXITSTATUS

int main(){
	pid_t pid = fork();

	if(pid == 0){
		printf("[DIJETE] PID=%d, pokrecem /bin/ls\n", getpid());

		// argv - argumenti novog programa; ls ih dobija kao argv svog main-a.
		//   argv[0] je po konvenciji ime programa. Niz MORA da se zavrsi sa
		//   NULL - tako novi program zna koliko argumenata ima.
		char *argv[] = {"ls", "-l", "/tmp", NULL};
		// envp - promjenljive okruzenja oblika "IME=vrijednost", takodje sa NULL na kraju
		char *envp[] = {"LANG=C", NULL};

		// execve trazi PUNU putanju do programa i ne pretrazuje PATH
		// (za to sluze execlp i execvp, vidi 07 i 08)
		execve("/bin/ls", argv, envp);

		// ovdje se stize SAMO ako execve nije uspio
		// (npr. fajl ne postoji ili nije izvrsni)
		perror("execve");
		exit(1);
	}

	int status;
	waitpid(pid, &status, 0);	// cekamo dijete - koje je sada program ls
	// WEXITSTATUS(status) = izlazni kod koji je ls vratio iz SVOG main-a
	printf("[RODITELJ] ls je zavrsio sa kodom %d\n", WEXITSTATUS(status));
	return 0;
}
