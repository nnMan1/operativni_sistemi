// =====================================================================
// zad17.c -- kopija c4/zad17.c iz Materijali/sistemsko-programiranje
// =====================================================================
// Na slajdovima: sekcija 2, oznaka "c4/zad17.c".
// Bez izmjena u odnosu na original.
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc, char* argv[]){
	
	if(argc!=2){
		printf("Pogresan broj argumenata!\n");
		exit(1);
	}

	if(unlink(argv[1])==-1){
		perror("Error in deleting a file");
		exit(2);
	}

	printf("Uspjesno obrisan fajl %s\n", argv[1]);

	return 0;
}
