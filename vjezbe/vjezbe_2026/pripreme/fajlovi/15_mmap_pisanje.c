// =====================================================================
// 15_mmap_pisanje.c -- izmjena fajla preko pokazivaca: MAP_SHARED
// =====================================================================
// Svako drugo slovo pretvara u veliko, direktno u mapiranoj memoriji.
// Nema write()-a: dodjela fajl[i] = ... mijenja fajl.
//
//   MAP_SHARED:   izmjena ide u fajl i vide je svi koji ga koriste
//   MAP_PRIVATE:  izmjena ostaje u ovom procesu (copy-on-write)
//
// Pokretanje:
//   echo "operativni sistemi" > tekst.txt
//   ./15_mmap_pisanje tekst.txt private; cat tekst.txt   -> isti kao prije
//   ./15_mmap_pisanje tekst.txt shared;  cat tekst.txt   -> izmijenjen
//
// Primjer prati video: Jacob Sorber, "How to Map Files into Memory in C",
// https://www.youtube.com/watch?v=m7E9piHcfr4
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   void *mmap(void *adr, size_t n, int zastita, int flagovi,    <sys/mman.h>
//              int fd, off_t pomjeraj)
//       Za pisanje treba PROT_READ | PROT_WRITE. Uz MAP_SHARED fajl mora
//       biti otvoren sa O_RDWR; sa O_RDONLY mmap vrati EACCES.
//
//   int toupper(int c)                                           <ctype.h>
//       Vraca veliko slovo; znakove koji nisu slova ne mijenja.
//
//   Mapiranje ne moze da produzi fajl. Za to treba ftruncate() prije mmap-a
//   (vidjeti 17_mmap_kopiranje.c).
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Upotreba: %s fajl shared|private\n", argv[0]);
        exit(1);
    }
    int flag = MAP_SHARED;
    if (strcmp(argv[2], "private") == 0)
        flag = MAP_PRIVATE;

    int fd = open(argv[1], O_RDWR);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        exit(1);
    }

    char *fajl = mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, flag, fd, 0);
    if (fajl == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    printf("u memoriji: ");
    for (off_t i = 0; i < st.st_size; i++) {
        if (i % 2 == 0)
            fajl[i] = toupper((unsigned char)fajl[i]);
        putchar(fajl[i]);
    }

    munmap(fajl, st.st_size);
    close(fd);
    return 0;
}
