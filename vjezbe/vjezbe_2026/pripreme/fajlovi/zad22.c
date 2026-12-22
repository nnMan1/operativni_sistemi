// =====================================================================
// zad22.c -- kopija c4/zad22.c iz Materijali/sistemsko-programiranje
// =====================================================================
// Na slajdovima: sekcija 13, oznaka "c4/zad22.c".
// Bez izmjena u odnosu na original.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>

int main(int argc, char* argv[]){
    
    if(mkdir(argv[1], 0755)==-1){
      perror("Greska!");
      exit(1);
    }
    
    printf("Napravljen direktorijum %s\n", argv[1]);
    return 0;
    
}
