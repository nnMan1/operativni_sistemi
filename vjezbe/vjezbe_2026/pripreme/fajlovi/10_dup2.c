// =====================================================================
// 10_dup2.c -- dup2(): stdout u fajl
// =====================================================================
// dup2(stari, novi): poslije poziva fd "novi" pokazuje na isti otvoreni
// fajl kao "stari". Ako je "novi" bio otvoren, jezgro ga prvo zatvori.
// dup2(fd, 1) mijenja samo red 1 u tabeli fd-ova: printf i dalje pise na
// fd 1, a fd 1 je sada fajl.
//
// Pokretanje:
//   ./10_dup2            -> na ekranu samo "open je vratio fd=3"
//   cat izlaz.txt        -> "Ovo ide u izlaz.txt"
//
// Nastavak (sacuvati ekran i vratiti stdout): 11_dup2_vrati.c
//
// ---------------------------------------------------------------------
// Funkcije u ovom primjeru
// ---------------------------------------------------------------------
//   int dup2(int stari, int novi)                                <unistd.h>
//       Zatvara "novi" ako je otvoren, pa ga cini kopijom "stari".
//       Vraca novi fd, ili -1 uz errno.
//
//   int fflush(FILE *tok)                                        <stdio.h>
//       Prije dup2: tekst koji ceka u baferu ide jos na ekran.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main(void) {
    int fd = open("izlaz.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }
    printf("open je vratio fd=%d\n", fd);   // jos na ekranu
    fflush(stdout);

    if (dup2(fd, STDOUT_FILENO) == -1) {    // fd 1 -> izlaz.txt
        perror("dup2");
        exit(1);
    }
    close(fd);                              // zatvara samo fd 3

    printf("Ovo ide u izlaz.txt\n");        // printf pise na fd 1
    return 0;
}
