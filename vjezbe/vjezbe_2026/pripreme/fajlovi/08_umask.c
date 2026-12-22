// =====================================================================
// 08_umask.c -- prava pri kreiranju fajla, umask i chmod
// =====================================================================
// Pri kreiranju fajla navodimo prava, ali se ona maskiraju sa umask-om:
//   stvarna prava = zadana & ~umask
// Ako je zadano 0666 i umask 022, dobija se 0644.
//
// Prava mijenja i chmod() i to ne zavisi od umask-a.
//
// Pokretanje:  ./08_umask
//   -> ispisuje prava fajla za razlicite umask-ove i posle chmod-a
//   Provjera u shellu:  umask ; ls -l fajl_*.txt
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   mode_t umask(mode_t nova)                                    <sys/stat.h>
//       Postavlja novi umask i vraca stari. Vazi za ovaj proces i njegovu djecu.
//
//   int chmod(const char *putanja, mode_t prava)                 <sys/stat.h>
//       Postavlja prava fajla direktno (bez maskiranja).
//
//   int creat(const char *putanja, mode_t prava)                 <fcntl.h>
//       Skracenica za open(putanja, O_WRONLY|O_CREAT|O_TRUNC, prava).
//
//   Osmice: 0644 = rw-r--r--, 0600 = rw-------, 0755 = rwxr-xr-x
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

static void ispisi(const char *ime) {
    struct stat st;
    if (stat(ime, &st) == -1) {
        perror(ime);
        return;
    }
    printf("%-12s prava = %o\n", ime, st.st_mode & 0777);
}

int main(void) {
    // Umask 022: fajl zadat sa 0666 dobija 0644
    mode_t stari = umask(022);
    int fd = creat("fajl_022.txt", 0666);
    close(fd);
    ispisi("fajl_022.txt");

    // Umask 0: zadana prava se ne maskiraju
    umask(0);
    fd = creat("fajl_000.txt", 0666);
    close(fd);
    ispisi("fajl_000.txt");

    // Umask 077: samo vlasnik ima pristup
    umask(077);
    fd = creat("fajl_077.txt", 0666);
    close(fd);
    ispisi("fajl_077.txt");

    // chmod ne koristi umask
    chmod("fajl_077.txt", 0644);
    ispisi("fajl_077.txt");

    umask(stari);   // vrati umask kakav je bio
    return 0;
}
