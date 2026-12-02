#include <stdio.h>
#include <stdlib.h>

int main() {
    char *ime = getenv("IME");
    char *broj_indexa = getenv("BROJ_INDEXA");
    char *smjer = getenv("SMJER");

    printf("IME: %s\nBr index: %s\nSmjer: %s\n", ime, broj_indexa, smjer);

    return 0;
}