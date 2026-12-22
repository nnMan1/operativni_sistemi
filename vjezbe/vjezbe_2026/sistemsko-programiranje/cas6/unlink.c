#include <stdio.h>
#include <unistd.h>

int main() {

    if(symlink("test.txt", "test_sym.txt") == -1) {
        printf("Neuspjesno pravljenje sim linka\n");
    } else {
        printf("Simb link uspjesno napravljen\n");
    }

    if(rename("test_sym.txt", "test_simbolicki.txt") == -1) {
        printf("Rename nije uspio\n");
    } else {
        printf("Fajl uspejsno renamovan\n");
    }

    if(unlink("test_ln.txt") == -1) {
        printf("brisanje nije uspjelo\n");
    } else {
        printf("Fajl uspjesno obbrisan\n");
    }
    return 0;
}