#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>

void ispisi_prava(mode_t m) {

    if(S_ISDIR(m)) putchar('d');
    if(S_ISREG(m)) putchar('-'); //obican fajl
    if(S_ISLNK(m)) putchar('s'); //symbolic link

    putchar(m & S_IRUSR ? 'r': '-'); //da li vlasnik ima pravo citanja
    // putchar(m & 0400 ? 'r': '-'); //da li vlasnik ima pravo citanja
    putchar(m & S_IWUSR ? 'w':'-'); //da li vlasnik ima pravo pisanja
    // putchar(m & 0200 ? 'w':'-'); //da li vlasnik ima pravo pisanja
    putchar(m & S_IXUSR ? 'x':'-'); //da li vlasnik ima pravo izvrsavanja
    // putchar(m & 0100 ? 'w':'-'); //da li vlasnik ima pravo izvrsavanja

    putchar(m & S_IRGRP ? 'r': '-'); //da li vlasnik ima pravo citanja
    putchar(m & S_IWGRP ? 'w':'-'); //da li vlasnik ima pravo pisanja
    putchar(m & S_IXGRP ? 'x':'-'); //da li vlasnik ima pravo izvrsavanja

    putchar(m & S_IROTH ? 'r': '-'); //da li vlasnik ima pravo citanja
    putchar(m & S_IWOTH ? 'w':'-'); //da li vlasnik ima pravo pisanja
    putchar(m & S_IXOTH ? 'x':'-'); //da li vlasnik ima pravo izvrsavanja
    printf("\n");

}

int main(int argc, char* argv[]) {

    struct stat st;
    stat("out.txt", &st);

    printf("Inode: %d\n", st.st_ino);
    printf("Br tvrd lnik: %d\n", st.st_nlink);

    if(link("out.txt", "out1.txt") == -1) {
        printf("Linak nije uspj napravljen\n");
    } else {
        printf("Link upjesno napravljen\n");
    }

    stat("out.txt", &st);
    printf("Br tvrd lnik: %d\n", st.st_nlink);

    printf("UID: %d\n", st.st_uid);
    printf("GID: %d\n", st.st_gid);

    printf("Size: %dB\n", st.st_size);
    printf("Vrijeme posl prist: %d\n", st.st_atim);
    ispisi_prava(st.st_mode);




    return 0;
}