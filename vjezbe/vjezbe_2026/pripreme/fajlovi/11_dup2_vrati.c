// =====================================================================
// 11_dup2_vrati.c -- preusmjeravanje stdout-a: dup() i dup2()
// =====================================================================
// Shell radi "komanda > fajl" tako sto u djetetu zatvori fd 1 i otvori
// fajl, pa tek onda pozove exec. Program koji se izvrsava ne zna da je
// preusmjeren: sve sto pise na fd 1 ide u fajl.
//
// dup2(stari, novi) cini da fd "novi" pokazuje na isti otvoreni fajl kao
// "stari". Tako se stdout moze privremeno preusmjeriti i kasnije vratiti.
//
// Pokretanje:
//   ./11_dup2_vrati
//   cat izlaz.txt       -> sadrzi prvi printf i ispis djeteta
//                          (ispis pod "vracen" ide na ekran)
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int dup(int fd)                                              <unistd.h>
//       Pravi novi fd (najmanji slobodan broj) koji pokazuje na isti fajl.
//
//   int dup2(int stari, int novi)                                <unistd.h>
//       Zatvara "novi" ako je otvoren, pa ga cini kopijom "stari".
//       Vraca novi fd, ili -1 uz errno.
//
//   Fd-ovi koji nastaju pomocu dup-a dijele isti offset i status fajla.
//
//   fork() + execlp()  -> dijete nasljedjuje tabelu fd-ova, pa ako je
//   fd 1 preusmjeren, i exec-ovani program pise u fajl.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fd = open("izlaz.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Sacuvaj stari stdout (ekran) i preusmjeri stdout u fajl
    fflush(stdout);
    int ekran = dup(STDOUT_FILENO);
    dup2(fd, STDOUT_FILENO);
    close(fd);                       // fd 1 sad drzi fajl; fd je vise nepotreban

    printf("Ovo ide u izlaz.txt\n");
    fflush(stdout);   // bez ovoga bi ovaj red ostao u baferu i pojavio se
                      // poslije reda iz djeteta (fork i exec ne prazne bafer)

    // Dijete nasljedjuje fd 1, pa echo pise takodje u fajl
    pid_t pid = fork();
    if (pid == 0) {
        execlp("echo", "echo", "i ovo ide u izlaz.txt, iz djeteta", NULL);
        perror("execlp");
        exit(1);
    }
    wait(NULL);

    // Vrati stdout na ekran
    fflush(stdout);
    dup2(ekran, STDOUT_FILENO);
    close(ekran);

    printf("Vracen sam na ekran\n");
    return 0;
}
