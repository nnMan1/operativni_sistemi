// =====================================================================
// 17_mmap_kopiranje.c -- kopiranje fajla: mmap() + memcpy() + msync()
// =====================================================================
// Izvor i odrediste su mapirani, pa je kopiranje fajla isto sto i
// kopiranje niza: jedan memcpy(). Nema petlje sa read() i write().
//
// Novi fajl ima velicinu 0, a mapiranje ne moze da ga produzi. Zato
// odrediste prvo dobije velicinu izvora: ftruncate().
//
// Pokretanje:
//   echo "operativni sistemi" > tekst.txt
//   ./17_mmap_kopiranje tekst.txt kopija.txt
//   cmp tekst.txt kopija.txt && echo isti
//   strace -e trace=read,write,msync ./17_mmap_kopiranje tekst.txt kopija.txt
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   void *memcpy(void *cilj, const void *izvor, size_t n)        <string.h>
//       Kopira n bajtova iz jedne memorije u drugu. Nije sistemski poziv.
//       Za razliku od strcpy() ne staje na '\0', pa radi i za binarne
//       fajlove. Oblasti se ne smiju preklapati (inace memmove()).
//
//   int msync(void *adr, size_t n, int flagovi)                  <sys/mman.h>
//       Upisuje izmjene mapiranja (MAP_SHARED) na disk.
//       MS_SYNC: ceka da upis zavrsi;  MS_ASYNC: ne ceka.
//       adr mora biti pocetak stranice, npr. adresa koju je vratio mmap().
//
//   int ftruncate(int fd, off_t n)                               <unistd.h>
//       Postavlja velicinu fajla na n bajtova.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

static void greska(const char *poruka) {
    perror(poruka);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Upotreba: %s izvor odrediste\n", argv[0]);
        exit(1);
    }

    int ulaz = open(argv[1], O_RDONLY);
    if (ulaz == -1)
        greska("open izvor");
    struct stat st;
    if (fstat(ulaz, &st) == -1)
        greska("fstat");

    // O_RDWR: za MAP_SHARED + PROT_WRITE nije dovoljno O_WRONLY
    int izlaz = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (izlaz == -1)
        greska("open odrediste");
    if (ftruncate(izlaz, st.st_size) == -1)          // 0 B -> velicina izvora
        greska("ftruncate");

    char *izvor = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, ulaz, 0);
    if (izvor == MAP_FAILED)
        greska("mmap izvor");
    char *cilj = mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, izlaz, 0);
    if (cilj == MAP_FAILED)
        greska("mmap odrediste");

    memcpy(cilj, izvor, st.st_size);                 // cijeli fajl odjednom

    if (msync(cilj, st.st_size, MS_SYNC) == -1)      // sacekaj upis na disk
        greska("msync");
    printf("kopirano %lld B\n", (long long)st.st_size);

    munmap(izvor, st.st_size);
    munmap(cilj, st.st_size);
    close(ulaz);
    close(izlaz);
    return 0;
}
