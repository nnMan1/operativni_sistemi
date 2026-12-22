// =====================================================================
// 07_exec_isti_pid.c -- exec zadrzava PID; familija exec funkcija
// =====================================================================
// Program ispise svoj PID, a zatim se exec-om pretvori u komandu ps.
// ps ispise spisak procesa i u njemu je red sa ISTIM PID-om, ali sada sa
// komandom "ps -o pid,ppid,cmd". Isti proces, drugi program.
// Kod iza exec-a se ne izvrsava (ako je exec uspio).
//
// Varijante exec funkcija (sve su omotaci oko sistemskog poziva execve):
//   execl(putanja, arg0, arg1, ..., NULL)  - argumenti kao lista    (l = list)
//   execv(putanja, argv)                   - argumenti kao niz      (v = vector)
//   execlp / execvp                        - traze program u PATH-u (p = path)
//   execve(putanja, argv, envp)            - pravi sistemski poziv  (e = environment)
//
// Pokretanje:   ./07_exec_isti_pid
//
// Sta posmatrati:
//   - PID iz prve linije = PID u redu "ps -o pid,ppid,cmd";
//   - PPID tog reda = PID shell-a: exec ne pravi novi proces, roditelj je isti;
//   - linija "Ovo se ne ispisuje..." se zaista ne ispise.
//
// Probajte:   prvi argument "ps" promijeniti u "nepostojeci"
//   -> "execlp: No such file or directory", ispise se i posljednja linija,
//      a echo $? daje 1.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   pid_t getpid(void)                                              <unistd.h>
//       Vraca PID tekuceg procesa. Uvijek uspijeva.
//
//   int fflush(FILE *tok)                                            <stdio.h>
//       Odmah ispise sve sto je printf zadrzao u baferu toka (npr. stdout).
//
//   int execlp(const char *program, const char *arg0, ..., NULL)    <unistd.h>
//       Kao execve, ali: argumenti se navode jedan po jedan, zakljucno sa NULL
//       (l = list); program se trazi u direktorijumima iz PATH (p = path);
//       okruzenje se nasljeduje. Vraca -1 samo kod greske.
//
//   void perror(const char *s)                                       <stdio.h>
//       Ispise s, dvotacku i opis posljednje greske iz errno, npr.
//       "execve: No such file or directory". Poziva se kad sistemski poziv
//       vrati -1 (on tada u globalnu promjenljivu errno upise kod greske).
// =====================================================================
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>	// execlp, getpid

int main(){
	printf("Moj PID je %d, sad postajem 'ps'...\n", getpid());
	// Bez fflush bi se poruka izgubila kad je izlaz preusmjeren
	// (./07_exec_isti_pid | cat): printf je tada u baferu, a exec brise
	// memoriju starog programa zajedno sa baferom.
	fflush(stdout);	// isprazni bafer odmah, prije exec-a

	// execlp(program, argv[0], argv[1], ..., NULL)
	//   "ps"                 - program; zbog slova p trazi se u direktorijumima iz PATH
	//   "ps"                 - argv[0] novog programa (po konvenciji njegovo ime)
	//   "-o", "pid,ppid,cmd" - argumenti: prikazi samo kolone PID, PPID i komandu
	//   NULL                 - kraj liste argumenata
	execlp("ps", "ps", "-o", "pid,ppid,cmd", NULL);

	// ovdje se dolazi samo ako exec NIJE uspio
	perror("execlp");
	printf("Ovo se ne ispisuje ako je exec uspio.\n");
	return 1;
}
