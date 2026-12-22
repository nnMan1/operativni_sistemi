// =====================================================================
// zad21a.c -- kopija c4/zad21a.c iz Materijali/sistemsko-programiranje
// =====================================================================
// Na slajdovima: sekcija 7, oznaka "c4/zad21a.c (ispravljeno)".
// Ispravke u odnosu na original (original u Materijali nije mijenjan):
//   - provjera open-a: u originalu fstat dobije fd -1 i javi
//     "Bad file descriptor" umjesto pravog uzroka
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

int main(int argc, char* argv[]){
    if(argc!=2){
      printf("Pogresan broj argumenata!\n");
      exit(1);
    }
    
    struct stat attr;
    int fd = open(argv[1], O_RDONLY);
    if(fd == -1){
      perror("Greska u otvaranju");
      exit(3);
    }
    if(fstat(fd, &attr)==-1){
      perror("Greska u citanju atributa");
      exit(2);
    }
    
    printf("Velicina fajla je %ld bajtova.\n",attr.st_size);
    printf("Vrijeme poslednjeg pristupanja: %ld\n", attr.st_atime);    
    printf("Vrijeme poslednjeg modifikovanja: %ld\n", attr.st_mtime);  
    printf("Vrijeme poslednjeg pristupanja: %s\n", ctime(&attr.st_atime));
    
    
    return 0;
}
