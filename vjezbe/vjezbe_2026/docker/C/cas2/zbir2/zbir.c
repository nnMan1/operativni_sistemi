#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {

    printf("%s %s\n", argv[1], argv[2]);
    fflush(stdout);
    
    int a=atol(argv[1]);
    int b=atol(argv[2]);
    printf("%d + %d = %d", a, b, a+b);

    return 0;
}