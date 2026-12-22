// =====================================================================
// zad28.c -- kopija c5/zad28.c iz Materijali/sistemsko-programiranje
// =====================================================================
// Na slajdovima: sekcija 5, oznaka "c5/zad28.c (ispravljeno)".
// Ispravke u odnosu na original (original u Materijali nije mijenjan):
//   - provjera open-a
//   - dodat close(fd)
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

struct student{
    int brIndeksa;
    char ime[50];
    float prosjek;
};

int main(){
      int fd = open("studenti.bin", O_RDONLY);
      if(fd == -1){
          perror("open error");
          exit(1);
      }
      
      struct student temp;
      int rd_count;
      
      while((rd_count=read(fd, &temp, sizeof(struct student)))>0){
              printf("Broj indeksa: %d\n", temp.brIndeksa);
              printf("Ime: %s\n", temp.ime);
              printf("Prosjek: %.2f\n", temp.prosjek);
              printf("-------------------------------\n");
      }
      
      close(fd);
      return 0;

}
