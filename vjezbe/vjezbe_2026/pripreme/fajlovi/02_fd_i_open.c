// =====================================================================
// 02_fd_i_open.c -- file descriptori i open()
// =====================================================================
// Otvorena datoteka u programu je predstavljena cijelim brojem: file
// descriptor (fd). Jezgro vodi tabelu otvorenih fajlova za svaki proces,
// a fd je indeks u toj tabeli. Svaki novi proces dobija 0, 1 i 2:
//   0 = stdin, 1 = stdout, 2 = stderr
// open() uvijek vraca NAJMANJI slobodan broj, pa prvi novi fajl dobija 3.
//
// Pokretanje:   ./02_fd_i_open
//
// Probajte:
//   ./02_fd_i_open > /dev/null     -> ispis ide u /dev/null, fd ostaju isti
//   ls -l /proc/$$/fd              -> otvoreni fd-ovi trenutnog shella
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int open(const char *putanja, int flagovi, mode_t prava)     <fcntl.h>
//       Otvara ili pravi fajl. Vraca fd, ili -1 uz postavljen errno.
//       Flagovi: jedan od O_RDONLY, O_WRONLY, O_RDWR, pa po potrebi
//                O_CREAT (napravi fajl), O_TRUNC (isprazni),
//                O_EXCL (sa O_CREAT: greska ako fajl vec postoji).
//       prava se koriste samo uz O_CREAT (vidi 08_umask.c).
//
//   int close(int fd)                                            <unistd.h>
//       Oslobadja fd. Poslije close-a isti broj moze da dobije sljedeci open.
//
//   void perror(const char *poruka)                              <stdio.h>
//       Ispise "poruka: opis greske" na stderr, na osnovu errno.
//
//   STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO                   <unistd.h>
//       Imenovane konstante za 0, 1 i 2.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int main(void) {
    printf("stdin=%d stdout=%d stderr=%d\n",
           STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO);

    // Novi fajl: prvi slobodan broj je 3
    int fd = open("podaci.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open podaci.txt");
        exit(1);
    }
    printf("open je vratio fd=%d\n", fd);
    close(fd);

    // Ponovo otvoren fajl dobija isti broj jer je prethodni zatvoren
    fd = open("podaci.txt", O_RDONLY);
    printf("poslije close-a, sljedeci open je vratio fd=%d\n", fd);
    close(fd);

    // O_EXCL uz O_CREAT: greska ako fajl vec postoji
    fd = open("podaci.txt", O_WRONLY | O_CREAT | O_EXCL, 0644);
    if (fd == -1) {
        printf("O_EXCL: errno=%d (%s)\n", errno, strerror(errno));
    } else {
        close(fd);
    }

    // Nepostojeci fajl bez O_CREAT
    fd = open("ne_postoji.txt", O_RDONLY);
    if (fd == -1) {
        perror("open ne_postoji.txt");
    }

    return 0;
}
