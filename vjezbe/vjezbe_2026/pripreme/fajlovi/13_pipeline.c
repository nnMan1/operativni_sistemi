// =====================================================================
// 13_pipeline.c -- cjevovod kao u shellu: ls folder | wc -l
// =====================================================================
// Shell za svaku komandu pravi po jedno dijete, a pipe ih povezuje:
//      ls:  fd 1 (stdout) -> kraj pipe-a za pisanje
//      wc:  fd 0 (stdin)  -> kraj pipe-a za citanje
// Ni ls ni wc ne znaju da rade sa pipe-om: pisu na 1 i citaju sa 0.
//
// Pokretanje:
//   mkdir folder; touch folder/a.txt folder/b.txt folder/c.txt
//   ./13_pipeline folder          -> 3
//   ls folder | wc -l             -> 3
//
//   Probati: zakomentarisati close(fd[1]) u roditelju -> wc nikad ne dobije
//   kraj ulaza, pa program visi (Ctrl+C).
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int pipe(int fd[2])                                          <unistd.h>
//       fd[0] je kraj za citanje, fd[1] kraj za pisanje.
//
//   int dup2(int stari, int novi)                                <unistd.h>
//       Poslije poziva i "novi" pokazuje na ono na sta pokazuje "stari".
//
//   int execlp(const char *program, const char *arg0, ..., NULL) <unistd.h>
//       Zamjenjuje program u procesu; otvoreni fd-ovi ostaju. Vraca se samo
//       ako nije uspio.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

static void greska(const char *poruka) {
    perror(poruka);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Upotreba: %s folder\n", argv[0]);
        exit(1);
    }

    int fd[2];
    if (pipe(fd) == -1)
        greska("pipe");

    pid_t p1 = fork();
    if (p1 == -1)
        greska("fork");
    if (p1 == 0) {                      // prvo dijete: ls folder
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        execlp("ls", "ls", argv[1], NULL);
        greska("ls");
    }

    pid_t p2 = fork();
    if (p2 == -1)
        greska("fork");
    if (p2 == 0) {                      // drugo dijete: wc -l
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        close(fd[1]);
        execlp("wc", "wc", "-l", NULL);
        greska("wc");
    }

    close(fd[0]);                       // roditelj ne koristi pipe
    close(fd[1]);                       // bez ovoga wc nikad ne dobije kraj
    waitpid(p1, NULL, 0);
    waitpid(p2, NULL, 0);
    return 0;
}
