// =====================================================================
// 21_obilazak.c -- rekurzivni obilazak direktorijuma
// =====================================================================
// Ispisuje stablo direktorijuma, slicno komandi tree. Za svaki unos koristi
// lstat (da link ne bi pratio u beskonacnost) i rekurzivno ulazi samo u
// prave direktorijume.
//
// Pokretanje:  ./21_obilazak .        (ili ./21_obilazak neki_direktorijum)
//
// Ispis: ime, velicina za obicne fajlove, "->" za simbolicke linkove.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   DIR *opendir(const char *putanja)                            <dirent.h>
//   struct dirent *readdir(DIR *d)                               <dirent.h>
//   int closedir(DIR *d)                                         <dirent.h>
//       Citaju sadrzaj direktorijuma. readdir vraca NULL na kraju.
//       d_name je ime unosa (bez putanje).
//
//   int lstat(const char *putanja, struct stat *st)              <sys/stat.h>
//       Metapodaci unosa bez pracenja simbolickog linka.
//
//   int snprintf(char *buf, size_t n, const char *fmt, ...)      <stdio.h>
//       Pravi putanju u fiksnom baferu, bez prekoracenja.
//
//   Unosi "." i ".." se preskacu, inace bi obilazak islo unedogled.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <limits.h>
#include <sys/stat.h>

static void obidji(const char *putanja, int nivo) {
    DIR *d = opendir(putanja);
    if (d == NULL) {
        perror(putanja);
        return;
    }

    struct dirent *e;
    while ((e = readdir(d)) != NULL) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) {
            continue;
        }

        char puna[PATH_MAX];
        snprintf(puna, sizeof puna, "%s/%s", putanja, e->d_name);

        struct stat st;
        if (lstat(puna, &st) == -1) {
            perror(puna);
            continue;
        }

        for (int i = 0; i < nivo; i++) {
            printf("  ");
        }

        if (S_ISDIR(st.st_mode)) {
            printf("%s/\n", e->d_name);
            obidji(puna, nivo + 1);      // rekurzija samo u prave direktorijume
        } else if (S_ISLNK(st.st_mode)) {
            printf("%s -> (link)\n", e->d_name);
        } else {
            printf("%s (%lld B)\n", e->d_name, (long long)st.st_size);
        }
    }
    closedir(d);
}

int main(int argc, char *argv[]) {
    const char *start = argc > 1 ? argv[1] : ".";
    printf("%s\n", start);
    obidji(start, 1);
    return 0;
}
