// =====================================================================
// 20_dijeljena_memorija.c -- dijeljena memorija izmedju roditelja i djeteta: shm_open()
// =====================================================================
// fork() kopira adresni prostor, pa obicna promjenljiva (int shared_var)
// posle fork-a ima dvije nezavisne kopije: dijete promijeni svoju, a
// roditelj vidi staru vrijednost (vidi 02_adresni_prostor.c u procesima).
//
// Ovdje se promjenljiva nalazi u DIJELJENOJ memoriji:
//   1) shm_open("/my_shm", ...) napravi objekat dijeljene memorije; ime
//      pocinje sa "/", a vidljivo je u /dev/shm
//   2) ftruncate() postavi velicinu na sizeof(int); sadrzaj je nula
//   3) mmap(..., MAP_SHARED, ...) mapira objekat u oba procesa. Mapiranje
//      je napravljeno PRIJE fork-a, pa dijete nasljedjuje isto mapiranje
//   4) Dijete doda 10, roditelj saceka dijete (wait) i ispise vrijednost
//
// Ocekivani ispis (oba procesa vide istu promjenljivu):
//   Child prints shared_var = 10
//   Parent prints shared_var = 10
//
// Zakomentarisane linije (int shared_var = 50; i *shared_var = 60;) pokazuju
// da se pocetna vrijednost moze postaviti kroz pokazivac, ali je ovdje nula
// jer ftruncate daje prazan objekat (nule).
//
// Prevodjenje: na novijim glibc verzijama nije potrebno; na starijim sistemima dodati -lrt
// Na kraju: munmap (skida mapiranje), shm_unlink (brise objekat), close (fd).
//
// ---------------------------------------------------------------------
// Funkcije u ovom primjeru
// ---------------------------------------------------------------------
//   int shm_open(const char *ime, int flagovi, mode_t prava)     <sys/mman.h>
//       Otvara ili pravi objekat dijeljene memorije; vraca fd.
//   int shm_unlink(const char *ime)                              <sys/mman.h>
//       Brise ime objekta; memorija nestaje kad je svako prestane koristiti.
//   int ftruncate(int fd, off_t n)                               <unistd.h>
//       Postavlja velicinu objekta (ovdje sizeof(int)).
//   void *mmap(void *adr, size_t n, int zastita, int flagovi,
//              int fd, off_t pomjeraj)                           <sys/mman.h>
//       MAP_SHARED: izmjene vidi svaki proces koji je mapirao objekat.
//   int munmap(void *adr, size_t n)                              <sys/mman.h>
//       Skida mapiranje.
// =====================================================================

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <sys/mman.h>

int main(){
	pid_t pid;
	
	//int shared_var = 50;
	int* shared_var;
	int sh_fd = shm_open("/my_shm", O_CREAT | O_RDWR, 0644);
	int size = sizeof(int);
	
	ftruncate(sh_fd, size);
	shared_var = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, sh_fd, 0);
	/**shared_var = 60;*/	
	pid = fork();
	if(pid < 0){
		exit(1);	
	}
	if(pid==0){
		// child
		*shared_var += 10;
		printf("Child prints shared_var = %d\n", *shared_var);
		exit(0);
	}else{
		// parent
		wait(NULL);
		printf("Parent prints shared_var = %d\n", *shared_var);
	}
	
	munmap(shared_var, size);
	shm_unlink("/my_shm");
	close(sh_fd);
	return 0;
}
