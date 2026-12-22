#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main() {

    int fd = open("novi.txt", O_WRONLY | O_CREAT | O_APPEND, 0664);

    if(fd == -1) {
        printf("Fajl nije uspjesno otvoren\n");
    }

    char poruka[] = "Hello world!\n";
    write(fd, poruka, sizeof(poruka) - 1);

    int fd1 = open("test.txt", O_RDONLY);
    if(fd1 == -1) {
        printf("Fajl nije uspjesno otvoren\n");
    }

    char buffer[4096];
    read(fd1, buffer, 4096);
    printf("Poruka: %s", buffer);

    close(fd);
    close(fd1);

    return 0;
}