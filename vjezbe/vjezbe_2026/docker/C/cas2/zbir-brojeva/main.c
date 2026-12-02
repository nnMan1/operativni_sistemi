#include <stdio.h>
#include <stdlib.h>

int main() {
    int a, b;
    printf("Unesite broj a: ");
    scanf("%d", &a);
    printf("Unesite broj b: ");
    scanf("%d", &b);

    printf("%d + %d = %d", a, b, a+b);
    return 0;
}