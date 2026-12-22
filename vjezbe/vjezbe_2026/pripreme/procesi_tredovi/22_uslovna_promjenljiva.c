// =====================================================================
// 22_uslovna_promjenljiva.c -- ograniceni bafer sa uslovnim promjenljivim
// =====================================================================
// Isti problem kao 21_proizvodjac_potrosac.c (bafer od VELICINA mjesta,
// brz proizvodjac, spor potrosac), ali bez semafora: mutex + dvije
// USLOVNE PROMJENLJIVE (pthread_cond_t).
//
// Uslovna promjenljiva je "red cekanja" na kom nit spava dok neki USLOV
// ne postane tacan. Sam uslov je obican izraz nad zajednickim podacima
// (ovdje: broj == VELICINA, broj == 0), pa se provjerava pod mutex-om:
//
//   pthread_mutex_lock(&brava);
//   while (bafer pun)                         // uslov se provjerava u WHILE
//       pthread_cond_wait(&ne_pun, &brava);
//   ... stavi u bafer ...
//   pthread_cond_signal(&ne_prazan);          // javi potrosacu
//   pthread_mutex_unlock(&brava);
//
// pthread_cond_wait radi tri stvari: (1) otkljuca mutex i (2) uspava nit -
// ovo dvoje u JEDNOM nedjeljivom koraku, pa signal ne moze da promakne
// izmedju njih; (3) kad je nit probudjena, ponovo zakljuca mutex prije nego
// sto se vrati. Zato je poslije wait-a mutex opet zakljucan.
//
// Zasto WHILE, a ne if: probudjena nit ne dobija mutex odmah, pa je druga
// nit moze pretesti i promijeniti stanje (npr. drugi potrosac uzme
// element); a dozvoljena su i "lazna" budjenja, bez signala. Poslije
// budjenja uslov se zato UVIJEK provjerava ponovo.
//
// Razlika od semafora: semafor PAMTI sem_post (broj se uveca), a
// pthread_cond_signal kad niko ne ceka NE ostavlja nikakav trag. Zato se
// stanje drzi u zajednickoj promjenljivoj (broj), a uslovna promjenljiva
// sluzi samo za spavanje i budjenje.
//
// Pokretanje:   ./22_uslovna_promjenljiva
// Sta posmatrati: kao u 21, ali se sada vidi i KADA nit ceka - poruke
// "bafer pun, cekam" i "bafer prazan, cekam" ispisuju se prije
// pthread_cond_wait (sa sem_wait to nije moguce: ne zna se unaprijed da
// li ce nit cekati).
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   pthread_cond_t c = PTHREAD_COND_INITIALIZER;                  <pthread.h>
//       Pravi uslovnu promjenljivu sa podrazumijevanim osobinama. Za uslovnu
//       promjenljivu u strukturi ili na hipu: pthread_cond_init(&c, NULL),
//       a na kraju pthread_cond_destroy(&c).
//
//   int pthread_cond_wait(pthread_cond_t *c, pthread_mutex_t *m)   <pthread.h>
//       Poziva se sa ZAKLJUCANIM m. Otkljuca m i uspava nit (nedjeljivo);
//       kad je nit probudjena, ponovo zakljuca m i tek onda se vrati.
//       Vraca 0, ili kod greske.
//
//   int pthread_cond_signal(pthread_cond_t *c)                     <pthread.h>
//       Probudi JEDNU nit koja ceka na c (ako nijedna ne ceka - nista se ne
//       desi, signal se ne pamti). Vraca 0, ili kod greske.
//
//   int pthread_cond_broadcast(pthread_cond_t *c)                  <pthread.h>
//       Probudi SVE niti koje cekaju na c. (Ovdje se ne koristi.)
//
//   pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;                <pthread.h>
//   int pthread_mutex_lock(pthread_mutex_t *m)
//   int pthread_mutex_unlock(pthread_mutex_t *m)
//       Mutex: lock zakljuca (ili ceka dok se ne otkljuca), unlock otkljuca.
//
//   int usleep(useconds_t mikrosekunde)                             <unistd.h>
//       Kao sleep, ali u MIKROsekundama (1 s = 1000000 us).
//
//   int pthread_create(pthread_t *nit, const pthread_attr_t *attr,
//                      void *(*funkcija)(void *), void *arg)       <pthread.h>
//       Pravi novu nit koja izvrsava funkcija(arg). Vraca 0, ili kod greske.
//
//   int pthread_join(pthread_t nit, void **rezultat)               <pthread.h>
//       Ceka da nit zavrsi (kao waitpid za procese). Vraca 0, ili kod greske.
// =====================================================================
#include <stdio.h>
#include <unistd.h>	// usleep
#include <pthread.h>

#define VELICINA 3	// broj mjesta u baferu
#define UKUPNO 8	// koliko brojeva proizvodjac napravi

int bafer[VELICINA];
int u = 0, iz = 0;	// gdje proizvodjac pise, odakle potrosac cita
int broj = 0;		// koliko je elemenata u baferu - od njega zavise USLOVI

pthread_mutex_t brava = PTHREAD_MUTEX_INITIALIZER;	// stiti bafer, u, iz, broj
pthread_cond_t ne_pun = PTHREAD_COND_INITIALIZER;	// ovdje ceka proizvodjac: "ima li mjesta?"
pthread_cond_t ne_prazan = PTHREAD_COND_INITIALIZER;	// ovdje ceka potrosac: "ima li elemenata?"

void *proizvodjac(void *arg){
	for(int i = 1; i <= UKUPNO; i++){
		pthread_mutex_lock(&brava);
		while(broj == VELICINA){		// pun bafer - cekaj
			printf("proizvodjac: bafer pun, cekam\n");
			pthread_cond_wait(&ne_pun, &brava);	// otkljuca bravu i spava; prije povratka je opet zakljuca
		}
		bafer[u] = i;
		u = (u + 1) % VELICINA;
		broj++;
		printf("proizvodjac: stavio %d   (u baferu: %d)\n", i, broj);
		pthread_cond_signal(&ne_prazan);	// probudi potrosaca, ako ceka
		pthread_mutex_unlock(&brava);
	}
	return NULL;
}

void *potrosac(void *arg){
	for(int i = 1; i <= UKUPNO; i++){
		pthread_mutex_lock(&brava);
		while(broj == 0){			// prazan bafer - cekaj
			printf("    potrosac: bafer prazan, cekam\n");
			pthread_cond_wait(&ne_prazan, &brava);
		}
		int x = bafer[iz];
		iz = (iz + 1) % VELICINA;
		broj--;
		printf("    potrosac: uzeo %d    (u baferu: %d)\n", x, broj);
		pthread_cond_signal(&ne_pun);		// probudi proizvodjaca, ako ceka
		pthread_mutex_unlock(&brava);

		usleep(300000);			// "obrada" traje 0,3 s - potrosac je spor
	}
	return NULL;
}

int main(){
	pthread_t p, k;
	pthread_create(&k, NULL, potrosac, NULL);	// potrosac prvi: naci ce prazan bafer
	usleep(100000);					// da potrosac sigurno stigne do wait-a
	pthread_create(&p, NULL, proizvodjac, NULL);
	pthread_join(p, NULL);
	pthread_join(k, NULL);
	return 0;
}
