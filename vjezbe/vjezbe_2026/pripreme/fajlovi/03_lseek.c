// =====================================================================
// 03_lseek.c -- pozicija u fajlu i lseek()
// =====================================================================
// Svaki otvoreni fajl ima pokazivac pozicije (offset). read() i write()
// ga pomjeraju za broj prenesenih bajtova. lseek() ga postavlja direktno.
//
// Pokretanje:   ./03_lseek
//   -> pravi pozicija.txt sa sadrzajem ABC; provjerite i u shellu:
//      cat pozicija.txt
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   off_t lseek(int fd, off_t offset, int odakle)                <unistd.h>
//       Pomjera pokazivac pozicije. Vraca novu poziciju od pocetka fajla.
//       odakle: SEEK_SET (od pocetka), SEEK_CUR (od tekuce pozicije),
//               SEEK_END (od kraja fajla).
//       lseek(fd, 0, SEEK_CUR) samo vrati trenutnu poziciju.
//
//   ssize_t read(int fd, void *buf, size_t n)                    <unistd.h>
//   ssize_t write(int fd, const void *buf, size_t n)             <unistd.h>
//       Vracaju broj prenesenih bajtova (0 na kraju fajla pri read-u).
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main(void) {
    int fd = open("pozicija.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // 1) Pisanje pomjera pokazivac
    write(fd, "ABC", 3);
    printf("posle write-a, pozicija = %lld\n",
           (long long)lseek(fd, 0, SEEK_CUR));          // 3

    // 2) Vracanje na pocetak i citanje
    lseek(fd, 0, SEEK_SET);
    char buf[4] = {0};
    read(fd, buf, 3);
    printf("procitano sa pocetka: %s\n", buf);          // ABC

    close(fd);
    return 0;
}
