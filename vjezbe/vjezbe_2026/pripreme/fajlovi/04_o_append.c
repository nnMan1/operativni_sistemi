// =====================================================================
// 04_o_append.c -- O_APPEND i trka pri pisanju iz dva procesa
// =====================================================================
// Dva procesa pisu u isti fajl. Ako svaki radi "lseek na kraj pa write",
// može se desiti da oba procesa vide isti kraj i da se upisi preklope:
// jedan bajt se prepise i dio podataka se izgubi.
//
// O_APPEND jezgro radi ATOMSKI: pomjeranje na kraj i upis su jedna operacija,
// pa nema preklapanja.
//
// Pokretanje:
//   ./04_o_append append   -> velicina je uvijek 160000 B (tacno)
//   ./04_o_append lseek    -> velicina cesto nije 160000 (gubitak podataka)
//
// Svaki proces upisuje 40000 puta po 2 bajta ("P\n" ili "D\n"), pa je
// ispravna velicina 2 * 40000 * 2 = 160000 B.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   O_APPEND (flag za open)                                      <fcntl.h>
//       Svaki write ide na kraj fajla, bez obzira na tekucu poziciju.
//
//   pid_t fork(void)                                             <unistd.h>
//       Pravi dijete koje ima svoju kopiju tabele fd-ova; oba procesa
//       dijele isti otvoreni fajl (isti offset) ako ga naslijede.
//
//   int wait(int *status)                                        <sys/wait.h>
//       Roditelj ceka da dijete zavrsi.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define BROJ_UPISA 40000

// Upis jednog reda. Mod "append": O_APPEND; mod "lseek": ručno na kraj.
static void pisi(const char *ime, const char *poruka, int append) {
    int flagovi = O_WRONLY | O_CREAT | (append ? O_APPEND : 0);
    int fd = open(ime, flagovi, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }
    for (int i = 0; i < BROJ_UPISA; i++) {
        if (!append) {
            lseek(fd, 0, SEEK_END);   // trka: drugi proces moze da upise izmedju
        }
        write(fd, poruka, 2);
    }
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2 || (strcmp(argv[1], "append") != 0 && strcmp(argv[1], "lseek") != 0)) {
        fprintf(stderr, "Upotreba: %s append|lseek\n", argv[0]);
        exit(1);
    }
    int append = strcmp(argv[1], "append") == 0;
    const char *ime = "log.txt";

    // Prazan fajl prije pocetka
    int fd = open(ime, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    close(fd);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    if (pid == 0) {
        pisi(ime, "D\n", append);   // dijete
        exit(0);
    }
    pisi(ime, "P\n", append);       // roditelj
    wait(NULL);

    struct stat st;
    stat(ime, &st);
    printf("rezim: %s, ocekivano 160000 B, dobijeno %lld B\n",
           argv[1], (long long)st.st_size);
    return 0;
}
