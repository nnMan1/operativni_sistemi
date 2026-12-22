// =====================================================================
// 01_unlink.c -- unlink() brise ime, a ne podatke
// =====================================================================
// unlink() uklanja ime iz direktorijuma i smanjuje broj linkova
// (st_nlink). Podaci se oslobadjaju tek kada su ispunjena oba uslova:
// broj linkova je 0 i nijedan proces nema fajl otvoren.
// Zato program moze da otvori fajl, obrise ga i nastavi da ga cita i
// pise preko fd-a. To je trik za privremene fajlove: nestanu sami, cak
// i kada program padne.
//
// Pokretanje:
//   ./01_unlink
//   ls privremeni.txt          -> ne postoji, iako ga je program pisao
//
// Probajte (u drugom terminalu, dok program spava 30 s na kraju):
//   ./01_unlink spavaj
//   ls -l /proc/$(pgrep 01_unlink)/fd     -> fd 3 -> ... (deleted)
//   lsof +L1                              -> otvoreni fajlovi bez imena
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int unlink(const char *putanja)                              <unistd.h>
//       Brise ime iz direktorijuma (isto sto i komanda rm).
//       Vraca 0, ili -1 uz errno.
//
//   int access(const char *putanja, int mod)                     <unistd.h>
//       Sa mod = F_OK provjerava samo da li ime postoji.
//       Vraca 0, ili -1 uz errno (ENOENT: nema ga).
//
//   int fstat(int fd, struct stat *st)                           <sys/stat.h>
//       Metapodaci preko fd-a; st_nlink je broj imena (hard linkova).
//
//   ssize_t readlink(const char *putanja, char *buf, size_t n)   <unistd.h>
//       Cita sadrzaj simbolickog linka. /proc/self/fd/N je link na fajl
//       otvoren pod brojem N; za obrisan fajl jezgro doda " (deleted)".
//       readlink ne dodaje '\0'.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

// Ispise: broj linkova, da li ime postoji i na sta pokazuje /proc/self/fd/N
static void stanje(int fd, const char *ime) {
    struct stat st;
    fstat(fd, &st);

    char proc[64], cilj[512];
    snprintf(proc, sizeof proc, "/proc/self/fd/%d", fd);
    ssize_t n = readlink(proc, cilj, sizeof cilj - 1);
    cilj[n > 0 ? n : 0] = '\0';
    char *kratko = strrchr(cilj, '/');      // samo ime, bez cijele putanje
    kratko = kratko ? kratko + 1 : cilj;

    printf("nlink=%ld, ime %s, fd %d -> %s\n",
           (long)st.st_nlink,
           access(ime, F_OK) == 0 ? "postoji" : "ne postoji",
           fd, kratko);
}

int main(int argc, char *argv[]) {
    const char *ime = "privremeni.txt";
    char buf[64] = {0};

    int fd = open(ime, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }
    write(fd, "Podaci i poslije brisanja\n", 26);

    printf("prije unlink-a:   ");
    stanje(fd, ime);

    if (unlink(ime) == -1) {                // brise samo ime
        perror("unlink");
        exit(1);
    }
    printf("poslije unlink-a: ");
    stanje(fd, ime);

    // fd i dalje vodi do istog i-node-a: podaci su tu
    lseek(fd, 0, SEEK_SET);
    read(fd, buf, sizeof buf - 1);
    printf("procitano preko fd-a: %s", buf);

    if (argc > 1 && strcmp(argv[1], "spavaj") == 0) {
        printf("spavam 30 s, PID %d\n", (int)getpid());
        fflush(stdout);
        sleep(30);
    }

    close(fd);                              // tek sada jezgro oslobadja podatke
    return 0;
}
