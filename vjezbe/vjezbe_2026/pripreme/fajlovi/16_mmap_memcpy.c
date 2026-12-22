// =====================================================================
// 16_mmap_memcpy.c -- izmjena dijela fajla: memcpy() i msync()
// =====================================================================
// U mapiranom fajlu je pozicija samo indeks: fajl + 11 je bajt 11.
// memcpy() tu prepise 7 bajtova; nema lseek()-a ni write()-a.
// msync() zatim ceka da izmjena stigne na disk.
//
// Pokretanje:
//   echo "operativni sistemi" > tekst.txt
//   ./16_mmap_memcpy tekst.txt; cat tekst.txt     -> operativni SISTEMI
//   strace -e trace=lseek,write,msync ./16_mmap_memcpy tekst.txt
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   void *memcpy(void *cilj, const void *izvor, size_t n)        <string.h>
//       Kopira tacno n bajtova. Obicna funkcija, nije sistemski poziv.
//       strcpy() bi upisao i '\0' na kraju, pa bi pokvario bajt iza.
//       Oblasti se ne smiju preklapati (inace memmove()).
//
//   int msync(void *adr, size_t n, int flagovi)                  <sys/mman.h>
//       Upisuje izmjene mapiranja (MAP_SHARED) na disk.
//       MS_SYNC: ceka da upis zavrsi;  MS_ASYNC: ne ceka.
//       adr mora biti pocetak stranice, npr. adresa koju je vratio mmap().
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Upotreba: %s fajl\n", argv[0]);
        exit(1);
    }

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
    if (st.st_size < 18) {                       // mijenjamo bajtove 11..17
        fprintf(stderr, "Fajl je prekratak\n");
        exit(1);
    }

    char *fajl = mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (fajl == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }

    memcpy(fajl + 11, "SISTEMI", 7);             // bajtovi 11..17

    if (msync(fajl, st.st_size, MS_SYNC) == -1) {
        perror("msync");
        exit(1);
    }

    munmap(fajl, st.st_size);
    close(fd);
    return 0;
}
