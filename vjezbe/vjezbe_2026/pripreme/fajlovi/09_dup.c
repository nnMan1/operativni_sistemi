// =====================================================================
// 09_dup.c -- dup(): kopija fd-a
// =====================================================================
// dup(fd) vraca NOVI fd (najmanji slobodan broj) koji pokazuje na ISTI
// otvoreni fajl kao fd. Fajl se ne kopira i ne otvara ponovo: oba broja
// dijele isti offset, pa upisi preko jednog i drugog idu jedan iza drugog.
// Zatvaranje jednog broja ne zatvara fajl dok postoji drugi.
//
// Pokretanje:
//   ./09_dup
//   cat dup.txt          -> AAA, BBB, CCC (jedan ispod drugog)
//
// ---------------------------------------------------------------------
// Funkcije u ovom primjeru
// ---------------------------------------------------------------------
//   int dup(int fd)                                              <unistd.h>
//       Novi fd (najmanji slobodan) za isti otvoreni fajl.
//       Vraca novi fd, ili -1 uz errno.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main(void) {
    int fd = open("dup.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    int kopija = dup(fd);            // novi fd, isti otvoreni fajl
    if (kopija == -1) {
        perror("dup");
        exit(1);
    }
    printf("fd=%d kopija=%d\n", fd, kopija);

    write(fd, "AAA\n", 4);           // offset 0 -> 4
    write(kopija, "BBB\n", 4);       // nastavlja od 4: isti offset
    close(fd);                       // fajl ostaje otvoren preko kopije
    write(kopija, "CCC\n", 4);
    close(kopija);
    return 0;
}
