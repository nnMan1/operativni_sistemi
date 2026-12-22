// =====================================================================
// 06_fork_bafer.c -- stdio bafer se kopira u dijete
// =====================================================================
// fork() kopira cijeli adresni prostor procesa, pa i stdio bafer.
// Ako u baferu ima neispisanog teksta, dijete dobija svoju kopiju i
// ispise je kada zavrsi (exit prazni bafer). Tekst se tada pojavi dva puta.
//
// U terminalu se bafer prazni na svaki '\n' (line buffering), pa je bafer
// prazan u trenutku fork-a. U fajlu ili pipe-u (full buffering) tekst je
// jos u baferu.
//
// Pokretanje:
//   ./06_fork_bafer              -> "zdravo" jednom
//   ./06_fork_bafer > f.txt      -> u f.txt "zdravo" dva puta
//   cat f.txt
//
// Ispravka: fflush(stdout) prije fork-a (odkomentarisati ispod).
//
// ---------------------------------------------------------------------
// Funkcije u ovom primjeru
// ---------------------------------------------------------------------
//   pid_t fork(void)                                             <unistd.h>
//       Pravi dijete: kopiju procesa, zajedno sa stdio baferom.
//
//   void exit(int status)                                        <stdlib.h>
//       Zavrsava proces; prije toga isprazni stdio bafere.
//
//   int fflush(FILE *tok)                                        <stdio.h>
//       Odmah salje sadrzaj bafera jezgru (poziva write).
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    printf("zdravo\n");      // u baferu, ako izlaz nije terminal
    // fflush(stdout);       // ispravka: isprazni bafer prije fork-a

    if (fork() == 0) {
        exit(0);             // dijete prazni svoju kopiju bafera
    }
    wait(NULL);
    return 0;                // roditelj prazni svoju
}
