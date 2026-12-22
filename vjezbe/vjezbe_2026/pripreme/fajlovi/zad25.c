// =====================================================================
// zad25.c -- kopija c4/zad25.c iz Materijali/sistemsko-programiranje
// =====================================================================
// Na slajdovima: sekcija 13, oznaka "c4/zad25.c (ispravljeno)".
// Ispravke u odnosu na original (original u Materijali nije mijenjan):
//   - provjera opendir-a
//   - stat na putanji dir/ime (snprintf), a ne na d_name: d_name je ime
//     bez putanje, pa je original radio samo za tekuci direktorijum
//   - imeNajveceg inicijalizovan na "" (bez obicnih fajlova ispis smeca)
//   - dodati closedir i '\n' na kraju ispisa
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <string.h>

int main(int argc, char* argv[])
{

    if(argc!=2)
    { 
      printf("Nedovoljan broj argumenata");
      exit(1);
    }
    
    DIR* dir = opendir(argv[1]);
    if(dir == NULL)
    {
      perror("opendir");
      exit(2);
    }
    
    struct dirent* entry;
    
    entry=readdir(dir);
    
    long max=0;
    char imeNajveceg[250] = "";
    
    struct stat attr;
    while (entry!=NULL)
    { 
      if(entry->d_type== DT_REG)

      {char putanja[512];
      snprintf(putanja, sizeof putanja, "%s/%s", argv[1], entry->d_name);
      stat(putanja,&attr);
      long size=attr.st_size;
      
      if(size>max)
      {
      max=size;
      strcpy(imeNajveceg,entry->d_name);
      
      }
      }
      entry=readdir(dir);
    }
    
    closedir(dir);
    printf("%s %ld\n", imeNajveceg, max);
    
    return 0;
    
}
