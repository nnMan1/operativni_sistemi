#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

    char *ime = getenv("IME");
    char *prezime = getenv("PREZIME");

    printf("Ime i prezime: %s %s\n", ime, prezime);

    int x;
    scanf("%d", &x);

    printf("%d\n", x * x);

    return 0;
}