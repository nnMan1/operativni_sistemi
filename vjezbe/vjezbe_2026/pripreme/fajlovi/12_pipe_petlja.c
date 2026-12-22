// =====================================================================
// 12_pipe_petlja.c -- pipe se cita u petlji, kao fajl
// =====================================================================
// Roditelj cita fajl i salje ga kroz pipe. Dijete cita iz pipe-a, pretvara
// slova u velika i pise na stdout. Isto kao u shellu:
//      cat pozdrav.txt | tr a-z A-Z
//
// Petlja je ista kao za fajl: read() vraca broj bajtova, a 0 na kraju.
// Kraj kod pipe-a znaci: niko vise nema otvoren kraj za pisanje. Zato dijete
// mora da zatvori svoju kopiju fd[1]; inace read() ceka zauvijek.
//
// Pokretanje:
//   printf "prvi red\ndrugi red\n" > pozdrav.txt
//   ./12_pipe_petlja pozdrav.txt
//
//   Probati: zakomentarisati close(fd[1]) u djetetu -> program visi (Ctrl+C).
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int pipe(int fd[2])                                          <unistd.h>
//       Pravi pipe: fd[0] je kraj za citanje, fd[1] kraj za pisanje.
//       Vraca 0, ili -1 pri gresci.
//
//   ssize_t read(int fd, void *buf, size_t n)                    <unistd.h>
//       Na praznom pipe-u ceka podatke. Vraca 0 kad su svi krajevi za
//       pisanje zatvoreni.
//
//   ssize_t write(int fd, const void *buf, size_t n)             <unistd.h>
//       Na punom pipe-u ceka da neko procita. Ako niko nema otvoren kraj za
//       citanje, proces dobije signal SIGPIPE.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Upotreba: %s fajl\n", argv[0]);
        exit(1);
    }

    int ulaz = open(argv[1], O_RDONLY);
    if (ulaz == -1) {
        perror("open");
        exit(1);
    }

    int fd[2]; //fd[0] - sluzi za citanje
                //fd[1] - sluzi za pisanje
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    char buf[4096];
    ssize_t n;

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    }

    if (pid == 0) {                     // dijete: cita iz pipe-a
        close(fd[1]);                   // ne pise; bez ovoga read ceka zauvijek
        while ((n = read(fd[0], buf, sizeof buf)) > 0) {
            for (ssize_t i = 0; i < n; i++)
                buf[i] = toupper((unsigned char)buf[i]);
            write(STDOUT_FILENO, buf, n);
        }
        close(fd[0]);
        exit(0);
    }

    close(fd[0]);                       // roditelj: ne cita iz pipe-a
    while ((n = read(ulaz, buf, sizeof buf)) > 0)
        write(fd[1], buf, n);
    close(ulaz);
    close(fd[1]);                       // kraj podataka: read u djetetu vrati 0
    wait(NULL);
    return 0;
}
