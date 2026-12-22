// =====================================================================
// 21_proizvodjac_potrosac.c -- ograniceni bafer sa dva semafora i mutex-om
// =====================================================================
// Proizvodjac pravi brojeve i stavlja ih u bafer od VELICINA mjesta, a
// potrosac ih iz bafera uzima. Bafer je kruzni niz: proizvodjac pise na
// mjesto u, potrosac cita sa mjesta iz; oba indeksa idu ukrug (% VELICINA).
//
// Dva pravila koja moraju da vaze:
//   - proizvodjac ne smije da pise u PUN bafer   -> ceka slobodno mjesto
//   - potrosac ne smije da cita iz PRAZNOG bafera -> ceka element
// Za to sluze dva semafora:
//   slobodna - broj slobodnih mjesta, na pocetku VELICINA
//   zauzeta  - broj elemenata u baferu, na pocetku 0
// Proizvodjac: sem_wait(slobodna) ... stavi ... sem_post(zauzeta)
// Potrosac:    sem_wait(zauzeta)  ... uzmi  ... sem_post(slobodna)
//
// Treci, mutex, stiti sam bafer i brojac broj (koliko je elemenata u
// baferu): broj mijenjaju obje niti, a sa vise proizvodjaca bi i dva
// proizvodjaca mogla da pisu na isto mjesto u.
//
// Proizvodjac je brz, a potrosac spor (usleep), pa se bafer brzo napuni;
// tada proizvodjac ceka u sem_wait(&slobodna) i radi tempom potrosaca.
//
// Pokretanje:   ./21_proizvodjac_potrosac
// Sta posmatrati: "u baferu" nikad ne predje VELICINA; potrosac uzima
// brojeve redom kojim su stavljeni.
// Isti bafer sa uslovnim promjenljivim (pthread_cond_wait) umjesto
// semafora: 22_uslovna_promjenljiva.c.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   int sem_init(sem_t *s, int dijeljen, unsigned vrijednost)    <semaphore.h>
//       Pravi semafor sa pocetnom vrijednoscu vrijednost; dijeljen = 0 -
//       koriste ga niti jednog procesa. Vraca 0, ili -1 i postavi errno.
//
//   int sem_wait(sem_t *s)                                       <semaphore.h>
//       Ako je vrijednost > 0, umanji je za 1 i odmah se vrati; ako je 0,
//       ceka dok je neko ne poveca. Vraca 0, ili -1.
//
//   int sem_post(sem_t *s)                                       <semaphore.h>
//       Uveca vrijednost za 1 i probudi jednu nit koja ceka, ako je ima.
//
//   int sem_destroy(sem_t *s)                                    <semaphore.h>
//       Unisti semafor kad vise nije potreban.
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
#include <semaphore.h>

#define VELICINA 3	// broj mjesta u baferu
#define UKUPNO 8	// koliko brojeva proizvodjac napravi

int bafer[VELICINA];
int u = 0, iz = 0;	// gdje proizvodjac pise, odakle potrosac cita
int broj = 0;		// koliko je elemenata trenutno u baferu (za ispis)

sem_t slobodna;		// slobodna mjesta u baferu
sem_t zauzeta;		// elementi u baferu
pthread_mutex_t brava = PTHREAD_MUTEX_INITIALIZER;	// stiti bafer, u, iz, broj

void *proizvodjac(void *arg){
	for(int i = 1; i <= UKUPNO; i++){
		sem_wait(&slobodna);		// cekaj slobodno mjesto

		pthread_mutex_lock(&brava);
		bafer[u] = i;
		u = (u + 1) % VELICINA;
		broj++;
		printf("proizvodjac: stavio %d   (u baferu: %d)\n", i, broj);
		pthread_mutex_unlock(&brava);

		sem_post(&zauzeta);		// jedan element vise
	}
	return NULL;
}

void *potrosac(void *arg){
	for(int i = 1; i <= UKUPNO; i++){
		sem_wait(&zauzeta);		// cekaj element

		pthread_mutex_lock(&brava);
		int x = bafer[iz];
		iz = (iz + 1) % VELICINA;
		broj--;
		printf("    potrosac: uzeo %d    (u baferu: %d)\n", x, broj);
		pthread_mutex_unlock(&brava);

		sem_post(&slobodna);		// jedno slobodno mjesto vise
		usleep(300000);			// "obrada" traje 0,3 s - potrosac je spor
	}
	return NULL;
}

int main(){
	sem_init(&slobodna, 0, VELICINA);	// na pocetku su sva mjesta slobodna
	sem_init(&zauzeta, 0, 0);		// i nijedan element nije u baferu

	pthread_t p, k;
	pthread_create(&p, NULL, proizvodjac, NULL);
	pthread_create(&k, NULL, potrosac, NULL);
	pthread_join(p, NULL);
	pthread_join(k, NULL);

	sem_destroy(&slobodna);
	sem_destroy(&zauzeta);
	return 0;
}
