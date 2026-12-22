#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/stat.h>

int main(int argc, char* argv[]) {

    if(mkdir(argv[1], 0755) == -1) {
        printf("Neuspjesno pravljenje direktorijuma\n");
        exit(1);
    }

    printf("Direktorijum uspjesno napravljen\n");

    struct stat st;
    stat("test", &st);

    printf("Privilegije %d\n", st.st_mode);

    return 0;
}