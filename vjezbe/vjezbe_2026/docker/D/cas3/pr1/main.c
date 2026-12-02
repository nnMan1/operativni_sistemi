#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {

    char *ime = getenv("IME");
    printf("Vrijednost sistemske promejnjive IME je %s\n", ime);

    for(int i=0;i<argc;i++) {
        printf("argv[%d] = %s\n", i, argv[i]);
    }

    int x;
    scanf("%d", &x);

    // if(argc == 0) {
    //     perror("Broj argumenata mora biti veci od 0");
    //     return 1;
    // }

    // int x = atoi(argv[1]);

    printf("%d\n", x * x);

    return 0;
}