// =====================================================================
// 05_bafer.c -- stdio bafer (printf) i sistemski poziv write()
// =====================================================================
// printf ne salje podatke jezgru odmah. Biblioteka (stdio) ih cuva u baferu
// i salje ih u blokovima. Ponasanje zavisi od toga gdje ide stdout:
//   - terminal:           line buffering  -> salje se na svaki '\n'
//   - fajl ili pipe:      full buffering  -> salje se tek kad se bafer
//                                            napuni, na fflush ili exit()
// write() ide direktno jezgru, bez bafera.
//
// Pokretanje:
//   ./05_bafer                 -> redoslijed je onakav kako je napisano
//   ./05_bafer > izlaz.txt     -> "write" redovi su prvi, "printf" na kraju
//   cat izlaz.txt
//
// Probajte i: ./05_bafer | cat   (pipe ponasa se kao fajl)
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int printf(const char *format, ...)                          <stdio.h>
//       Pise u stdout preko stdio bafera.
//
//   int fflush(FILE *f)                                          <stdio.h>
//       Isprazni bafer odmah (fflush(stdout) posle printf-a).
//
//   ssize_t write(int fd, const void *buf, size_t n)             <unistd.h>
//       Sistemski poziv: upis direktno u fd, bez bafera.
//
//   setvbuf(stdout, NULL, _IONBF, 0)                             <stdio.h>
//       Iskljucuje bafer za stdout (_IONBF). Vidi komentar u main-u.
// =====================================================================

#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    // Odkomentarisati za bez bafera: redoslijed bi bio isti i u fajlu
    // setvbuf(stdout, NULL, _IONBF, 0);

    printf("1. printf\n");
    write(STDOUT_FILENO, "2. write\n", 9);
    printf("3. printf\n");
    write(STDOUT_FILENO, "4. write\n", 9);

    // fflush(stdout) izbacuje sve sto je zadrzano (1, 3 i 5) odjednom.
    // Zato se redoslijed u fajlu/pipe-u razlikuje od redoslijeda u kodu.
    printf("5. printf sa fflush-om\n");
    fflush(stdout);
    write(STDOUT_FILENO, "6. write\n", 9);

    printf("7. printf na kraju\n");
    return 0;   // exit() prazni bafer
}
