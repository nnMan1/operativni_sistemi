#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

int main(int argc, char* argv[]) {

    printf("1. printf\n");
    write(STDOUT_FILENO, "2. write\n", 9);

    printf("3. printf\n");
    write(STDOUT_FILENO, "4. write\n", 9);
    fflush(stdout);

    printf("5. printf\n");
    write(STDOUT_FILENO, "6. write\n", 9);

    return 0;
}