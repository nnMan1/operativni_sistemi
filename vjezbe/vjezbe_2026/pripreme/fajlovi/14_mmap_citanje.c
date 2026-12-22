// =====================================================================
// 14_mmap_citanje.c -- cijeli fajl kao niz znakova: mmap()
// =====================================================================
// Umjesto malloc() + read() u petlji, trazimo od jezgra da poveze opseg
// adresa sa fajlom. Poslije toga je fajl[i] i-ti bajt fajla. Jezgro
// ucitava stranicu tek kad joj se prvi put pristupi (demand paging).
//
// Pokretanje:
//   echo "operativni sistemi" > tekst.txt
//   ./14_mmap_citanje tekst.txt
//
//   touch prazan.txt; ./14_mmap_citanje prazan.txt
//   -> mmap: Invalid argument     (opseg duzine 0 ne moze da se mapira)
//
// Primjer prati video: Jacob Sorber, "How to Map Files into Memory in C",
// https://www.youtube.com/watch?v=m7E9piHcfr4
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   void *mmap(void *adr, size_t n, int zastita, int flagovi,    <sys/mman.h>
//              int fd, off_t pomjeraj)
//       adr       NULL: jezgro bira adresu
//       n         koliko bajtova; ovdje velicina fajla
//       zastita   PROT_READ, PROT_WRITE
//       flagovi   MAP_PRIVATE ili MAP_SHARED
//       fd        otvoren fajl
//       pomjeraj  odakle u fajlu; 0 = od pocetka
//       Vraca adresu prvog bajta, ili MAP_FAILED (ne NULL!).
//
//   int munmap(void *adr, size_t n)                              <sys/mman.h>
//       Skida mapiranje; poslije toga se adresa ne smije koristiti.
//
//   int fstat(int fd, struct stat *st)                          <sys/stat.h>
//       st.st_size je velicina fajla u bajtovima.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Upotreba: %s fajl\n", argv[0]);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // 1) Koliko bajtova treba mapirati?
    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        exit(1);
    }
    printf("velicina fajla: %lld B\n", (long long)st.st_size);

    // 2) Cijeli fajl, samo za citanje, od pocetka
    char *fajl = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (fajl == -1) {
        perror("mmap");
        exit(1);
    }

    // 3) Fajl je sada obican niz znakova
    for (off_t i = 0; i < st.st_size; i++)
        printf("%c", fajl[i]);

    munmap(fajl, st.st_size);
    close(fd);
    return 0;
}
