// =====================================================================
// zad15.c -- kopija c4/zad15.c iz Materijali/sistemsko-programiranje
// =====================================================================
// Na slajdovima: sekcija 5, oznaka "c4/zad15.c (ispravljeno)".
// Ispravke u odnosu na original (original u Materijali nije mijenjan):
//   - write(STDOUT_FILENO, buffer, rd_count) umjesto printf("%s", buffer):
//     read ne dodaje '\0', pa printf cita i iza procitanih bajtova
//   - dodat close(fd)
// =====================================================================

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char* argv[]){
	int fd = open(argv[1], O_RDONLY); // O_WRONLY, O_RDWR

	if(fd < 0){
		printf("Greska u otvaranju fajla!\n");
		exit(1);
	}
	char buffer[4096];
	int rd_count = read(fd, buffer, 4096);

	while(rd_count > 0){
		write(STDOUT_FILENO, buffer, rd_count);  // ispravka: bafer nema '\0'
		rd_count = read(fd, buffer, 4096);
		if(rd_count < 0) break;
	}

	if(rd_count < 0)
		exit(1);
	close(fd);
	return 0;
}
