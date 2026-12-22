// =====================================================================
// 02_adresni_prostor.c -- svaki proces ima SVOJ adresni prostor
// =====================================================================
// Dijete dobija KOPIJU adresnog prostora roditelja: kod, globalne
// promjenljive (data), hip (heap) i stek. Od trenutka fork()-a procesi su
// nezavisni - izmjena u jednom procesu se NE vidi u drugom.
//
// Adrese promjenljivih su iste u oba procesa, ali vrijednosti nisu. To je
// zato sto su adrese VIRTUELNE: jezgro i MMU istu virtuelnu adresu u dva
// procesa preslikavaju na razlicite fizicke lokacije u memoriji.
// Jezgro kopiranje radi lijeno (copy-on-write): stranica memorije se
// zaista kopira tek kad neki od procesa upise nesto u nju.
//
// Pokretanje:   ./02_adresni_prostor
//
// Sta posmatrati:
//   - dijete ispise 110, 120, 130, a roditelj poslije toga 10, 20, 30;
//   - adrese (%p) su u oba procesa IDENTICNE.
//     (Pri svakom pokretanju adrese su drugacije jer jezgro namjerno
//     mijenja raspored memorije - ASLR - ali roditelj i dijete se slazu.)
//
// Uporediti sa 12_niti_dijele_memoriju.c - tamo main VIDI izmjene niti.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   void *malloc(size_t n);  void free(void *p)                     <stdlib.h>
//       malloc zauzme n bajtova na hipu i vrati adresu (NULL ako ne uspije);
//       free oslobodi memoriju koju je vratio malloc.
//
//   pid_t fork(void)                                                <unistd.h>
//       Pravi novi proces (dijete) kao kopiju tekuceg procesa (roditelja).
//       Vraca: PID djeteta u roditelju, 0 u djetetu, -1 ako ne uspije.
//
//   void exit(int kod)                                              <stdlib.h>
//       Zavrsava proces sa izlaznim kodom kod (0 = uspjeh, ostalo = greska).
//       Prije toga isprazni stdio bafere (sve sto je printf zadrzao).
//       return kod; iz main-a radi isto.
//
//   pid_t wait(int *status)                                       <sys/wait.h>
//       Ceka da zavrsi BILO KOJE dijete i "pokupi" ga (nema vise zombija).
//       Ako status nije NULL, upise u *status podatke o zavrsetku djeteta
//       (citaju se makroima WIFEXITED, WEXITSTATUS...).
//       Vraca: PID zavrsenog djeteta; -1 ako proces nema (vise) djece.
// =====================================================================
#include <stdio.h>
#include <stdlib.h>	// malloc, free, exit
#include <unistd.h>	// fork
#include <sys/wait.h>	// wait

int globalna = 10;	// data segment

int main(){
	int lokalna = 20;			// stek
	int *dinamicka = malloc(sizeof(int));	// heap
	*dinamicka = 30;

	// poslije fork-a dijete ima svoje kopije SVE TRI promjenljive
	pid_t pid = fork();

	if(pid == 0){
		// dijete mijenja sve tri promjenljive - ali samo SVOJE kopije
		globalna += 100;
		lokalna += 100;
		*dinamicka += 100;
		// %p ispisuje adresu; printf za %p ocekuje void*, zato (void*)
		printf("[DIJETE]   globalna=%d (%p)\n", globalna, (void*)&globalna);
		printf("[DIJETE]   lokalna=%d  (%p)\n", lokalna, (void*)&lokalna);
		printf("[DIJETE]   dinamicka=%d (%p)\n", *dinamicka, (void*)dinamicka);
		free(dinamicka);	// dijete oslobadja SVOJU kopiju hip memorije
		exit(0);		// dijete zavrsava ovdje i ne izvrsava kod roditelja ispod
	}

	wait(NULL);	// sacekamo da dijete zavrsi izmjene

	// roditelj vidi stare vrijednosti: izmjene su se desile u drugom procesu
	printf("[RODITELJ] globalna=%d (%p)\n", globalna, (void*)&globalna);
	printf("[RODITELJ] lokalna=%d  (%p)\n", lokalna, (void*)&lokalna);
	printf("[RODITELJ] dinamicka=%d (%p)\n", *dinamicka, (void*)dinamicka);

	free(dinamicka);	// roditelj oslobadja svoju kopiju
	return 0;
}
