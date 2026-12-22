// =====================================================================
// 18_mmap_brzina.c -- nasumican pristup: mmap() i lseek() + read()
// =====================================================================
// Milion puta procita jedan bajt sa nasumicne pozicije u fajlu.
//   read:  svaki bajt kosta dva sistemska poziva (lseek i read)
//   mmap:  jedan sistemski poziv na pocetku, zatim obican pristup nizu
//
// Zbir procitanih bajtova se ispisuje da se vidi da obje verzije citaju
// isto (srand sa istim sjemenom daje iste pozicije).
//
// Pokretanje:
//   head -c 64M /dev/urandom > veliki.bin
//   time ./18_mmap_brzina veliki.bin read
//   time ./18_mmap_brzina veliki.bin mmap
//   strace -c -e trace=lseek,read,mmap ./18_mmap_brzina veliki.bin read
//
// Pokrenuti svaku verziju vise puta: prvo citanje ide sa diska, a poslije
// je fajl u kesu jezgra. Ideja mjerenja je iz videa: Jacob Sorber, "How to
// Map Files into Memory in C", https://www.youtube.com/watch?v=m7E9piHcfr4
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>

#define N 1000000

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Upotreba: %s fajl mmap|read\n", argv[0]);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }
    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        exit(1);
    }
    if (st.st_size == 0) {
        fprintf(stderr, "Fajl je prazan\n");
        exit(1);
    }

    long zbir = 0;
    srand(1);                                   // iste pozicije u obje verzije

    if (strcmp(argv[2], "mmap") == 0) {
        unsigned char *fajl = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
        if (fajl == MAP_FAILED) {
            perror("mmap");
            exit(1);
        }
        for (int i = 0; i < N; i++) {
            off_t poz = rand() % st.st_size;
            zbir += fajl[poz];
        }
        munmap(fajl, st.st_size);
    } else {
        for (int i = 0; i < N; i++) {
            off_t poz = rand() % st.st_size;
            unsigned char c;
            lseek(fd, poz, SEEK_SET);
            if (read(fd, &c, 1) != 1) {
                perror("read");
                exit(1);
            }
            zbir += c;
        }
    }

    printf("zbir = %ld\n", zbir);
    close(fd);
    return 0;
}
