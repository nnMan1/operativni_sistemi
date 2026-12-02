#include <stdlib.h>
#include <stdio.h>

int main() {

    char *ime = getenv("IME");
    char *br_ind = getenv("BROJ_INDEXA");
    char *smjer = getenv("SMJER");

    printf("Ime: %s\nBr. indexa:%s\nSmjer: %s\n", ime, br_ind, smjer);
    return 0;
}