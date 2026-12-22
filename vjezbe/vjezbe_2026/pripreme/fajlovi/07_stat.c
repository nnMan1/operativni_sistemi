// =====================================================================
// 07_stat.c -- metapodaci fajla: stat, lstat, tip i prava
// =====================================================================
// Fajl na disku ima i-node: strukturu sa metapodacima (vlasnik, prava,
// velicina, vrijeme izmjene, broj hard linkova, ...). Ime fajla je samo
// zapis u direktorijumu koji pokazuje na i-node. Zato isti fajl moze da
// ima vise imena (hard linkovi).
//
// stat() prati simbolicki link i vraca podatke o CILJU.
// lstat() ne prati link i vraca podatke o samom linku.
//
// Pokretanje:
//   ln -sf 07_stat.c veza.c
//   ./07_stat 07_stat.c veza.c /tmp
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int stat(const char *putanja, struct stat *st)               <sys/stat.h>
//   int lstat(const char *putanja, struct stat *st)              <sys/stat.h>
//       Popunjavaju strukturu struct stat. Vracaju 0, ili -1 uz errno.
//
//   st_ino    broj i-node-a         st_nlink  broj hard linkova
//   st_mode   tip + prava          st_size   velicina u bajtovima
//   st_uid    vlasnik (UID)        st_mtime  vrijeme zadnje izmjene
//
//   S_ISREG(m), S_ISDIR(m), S_ISLNK(m)   provjera tipa iz st_mode
//   S_IRUSR, S_IWUSR, S_IXUSR, ...       bitovi prava (vlasnik, grupa, ostali)
//
//   ssize_t readlink(const char *putanja, char *buf, size_t n)   <unistd.h>
//       Cita cilj simbolickog linka. NE dodaje '\0' na kraj.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>

// Ispis prava kao u ls: rwxr-xr-x
static void ispisi_prava(mode_t m) {
    putchar(m & S_IRUSR ? 'r' : '-');
    putchar(m & S_IWUSR ? 'w' : '-');
    putchar(m & S_IXUSR ? 'x' : '-');
    putchar(m & S_IRGRP ? 'r' : '-');
    putchar(m & S_IWGRP ? 'w' : '-');
    putchar(m & S_IXGRP ? 'x' : '-');
    putchar(m & S_IROTH ? 'r' : '-');
    putchar(m & S_IWOTH ? 'w' : '-');
    putchar(m & S_IXOTH ? 'x' : '-');
}

static const char *tip(mode_t m) {
    if (S_ISREG(m)) return "obican fajl";
    if (S_ISDIR(m)) return "direktorijum";
    if (S_ISLNK(m)) return "simbolicki link";
    return "ostalo";
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Upotreba: %s putanja...\n", argv[0]);
        exit(1);
    }

    for (int i = 1; i < argc; i++) {
        struct stat st;
        if (lstat(argv[i], &st) == -1) {     // lstat: ne prati link
            perror(argv[i]);
            continue;
        }

        printf("%s\n", argv[i]);
        printf("  tip:     %s\n", tip(st.st_mode));
        printf("  i-node:  %lu, hard linkova: %lu\n",
               (unsigned long)st.st_ino, (unsigned long)st.st_nlink);
        printf("  prava:   ");
        ispisi_prava(st.st_mode);
        printf(" (%o)\n", st.st_mode & 0777);
        printf("  vlasnik: UID %u, velicina %lld B\n",
               (unsigned)st.st_uid, (long long)st.st_size);

        char vrijeme[64];
        strftime(vrijeme, sizeof vrijeme, "%Y-%m-%d %H:%M",
                 localtime(&st.st_mtime));
        printf("  izmijenjen: %s\n", vrijeme);

        if (S_ISLNK(st.st_mode)) {
            char cilj[256];
            ssize_t n = readlink(argv[i], cilj, sizeof cilj - 1);
            if (n != -1) {
                cilj[n] = '\0';              // readlink ne dodaje '\0'
                printf("  pokazuje na: %s\n", cilj);
            }
            struct stat cst;
            if (stat(argv[i], &cst) == 0) {  // stat prati link
                printf("  cilj ima velicinu %lld B\n", (long long)cst.st_size);
            }
        }
        printf("\n");
    }
    return 0;
}
