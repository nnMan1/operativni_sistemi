#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int main(int argc, char* argv[]) {

    if(argc != 2) {
        printf("Potrebno je predati putanju do fajla\n");
        exit(3);
    }

    int fd = open(argv[1], O_RDONLY);
    if(fd == -1) {
        printf("Fajl nije uspjesno otvoren\n");
        exit(1);
    }

    char buffer[4096];
    int rd_count = read(fd, buffer, 4096);

    while(rd_count > 0) {
        write(1, buffer, rd_count);
        rd_count = read(fd, buffer, 4096);
    }

    if(rd_count < 0) {
        printf("Greska pri citanju\n");
        exit(2);
    }

    close(fd);

    return 0;
}