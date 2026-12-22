// =====================================================================
// 09_signali_kill.c -- slanje signala iz programa: SIGTERM i SIGKILL
// =====================================================================
// Roditelj salje signale djetetu pomocu sistemskog poziva kill().
//   SIGTERM - "molba" da se proces zavrsi: dijete ga moze UHVATITI (pozvati
//             svoju funkciju i uredno se ugasiti) ili IGNORISATI;
//   SIGKILL - jezgro ubija proces bez pitanja: NE MOZE se uhvatiti,
//             ignorisati ni blokirati.
// Zato je pravilan redoslijed: prvo SIGTERM, sacekati, pa tek onda SIGKILL.
//
// Pokretanje:
//   ./09_signali_kill        -> dijete hvata SIGTERM i zavrsava uredno
//                               (roditelj: "dijete zavrsilo sa kodom 0")
//   ./09_signali_kill ignor  -> dijete ignorise SIGTERM i radi dalje, pa mu
//                               roditelj salje SIGKILL
//                               (roditelj: "dijete ubijeno signalom 9 (Killed)")
// U oba slucaja dijete prvo ispise "signal(SIGKILL): Invalid argument" -
// pokusaj da se uhvati SIGKILL ne uspijeva.
//
// Probajte:
//   - ./09_signali_kill | cat -> poruke "jos sam ziv" NESTANU. Kad izlaz nije
//     terminal, printf puni bafer, a ni _exit ni SIGKILL ga ne isprazne.
//   - Ctrl+C dok program radi -> ugase se i roditelj i dijete: Ctrl+C dobijaju
//     svi procesi grupe u prvom planu, a ne samo jedan proces.
//
// ---------------------------------------------------------------------
// Funkcije i makroi u ovom primjeru
// ---------------------------------------------------------------------
//   ssize_t write(int fd, const void *buf, size_t n)                <unistd.h>
//       Sistemski poziv: upise n bajtova iz buf u fajl deskriptor fd
//       (STDOUT_FILENO = 1 = standardni izlaz). Nema bafera - ispis je odmah.
//       Vraca broj upisanih bajtova ili -1.
//
//   void _exit(int kod)                                             <unistd.h>
//       Zavrsava proces ODMAH, bez praznjenja stdio bafera.
//       Za razliku od exit, bezbjedno se poziva iz handlera signala.
//
//   int strcmp(const char *a, const char *b)                        <string.h>
//       Poredi dva stringa; vraca 0 ako su jednaki.
//
//   pid_t fork(void)                                                <unistd.h>
//       Pravi novi proces (dijete) kao kopiju tekuceg procesa (roditelja).
//       Vraca: PID djeteta u roditelju, 0 u djetetu, -1 ako ne uspije.
//
//   sighandler_t signal(int sig, sighandler_t akcija)               <signal.h>
//       Odredjuje sta proces radi kad mu stigne signal sig: SIG_DFL
//       (podrazumijevana akcija), SIG_IGN (ignorisi) ili funkcija void f(int)
//       (handler). Samo REGISTRUJE reakciju - ne salje signal.
//       Vraca prethodnu akciju, ili SIG_ERR kod greske (npr. za SIGKILL).
//
//   void perror(const char *s)                                       <stdio.h>
//       Ispise s, dvotacku i opis posljednje greske iz errno, npr.
//       "execve: No such file or directory". Poziva se kad sistemski poziv
//       vrati -1 (on tada u globalnu promjenljivu errno upise kod greske).
//
//   pid_t getpid(void)                                              <unistd.h>
//       Vraca PID tekuceg procesa. Uvijek uspijeva.
//
//   unsigned sleep(unsigned sekunde)                                <unistd.h>
//       Uspava proces (nit) na zadati broj sekundi - proces je blokiran i ne
//       trosi procesor. Vraca 0, ili broj preostalih sekundi ako ga je
//       prekinuo signal.
//
//   int kill(pid_t pid, int sig)                                    <signal.h>
//       SALJE signal sig procesu pid. Ime je istorijsko - signal ne mora da
//       ubije proces. Vraca 0, ili -1 kod greske (proces ne postoji, nemamo
//       dozvolu...).
//
//   pid_t waitpid(pid_t pid, int *status, int opcije)             <sys/wait.h>
//       Kao wait, ali ceka odredjeno dijete (pid; -1 = bilo koje).
//       opcije: 0 = blokiraj dok dijete ne zavrsi;
//               WNOHANG = ne cekaj, samo provjeri da li je dijete zavrsilo.
//       Vraca: PID pokupljenog djeteta; 0 ako dijete jos radi (samo uz
//       WNOHANG); -1 kod greske (npr. nema takvog djeteta).
//
//   WIFSIGNALED(status)                                           <sys/wait.h>
//       Makro: tacno (!= 0) ako je dijete ubijeno signalom.
//
//   WTERMSIG(status)                                              <sys/wait.h>
//       Makro: broj signala koji je ubio dijete (npr. 9 za SIGKILL).
//       Ima smisla samo ako je WIFSIGNALED tacno.
//
//   char *strsignal(int sig)                                        <string.h>
//       Vraca tekstualni opis signala, npr. 9 -> "Killed".
//
//   WEXITSTATUS(status)                                           <sys/wait.h>
//       Makro: izlazni kod djeteta - broj koji je dijete dalo exit-u ili
//       return-u iz main-a (0..255). Ima smisla samo ako je WIFEXITED tacno.
//       status je int u koji jezgro "pakuje" vise podataka (kako je dijete
//       zavrsilo, izlazni kod, broj signala), a makro izdvaja jedan od njih;
//       na Linuxu je WEXITSTATUS(s) zapravo (s >> 8) & 0xFF.
// =====================================================================
#include <stdio.h>
#include <stdlib.h>
#include <string.h>	// strcmp, strsignal
#include <unistd.h>	// fork, sleep, write, _exit
#include <signal.h>	// signal, kill, SIGTERM, SIGKILL...
#include <sys/wait.h>	// waitpid i makroi

// Handler - funkcija koju jezgro poziva kad djetetu stigne SIGTERM.
// Mora imati oblik void ime(int); u sig jezgro proslijedi broj signala.
//
// ZASTO write, A NE printf?
//
// 1. Handler moze prekinuti program u BILO KOJOJ tacki - npr. dok je main
//    usred printf("jos sam ziv") u petlji ispod. printf nije jedna
//    operacija: upisuje tekst u zajednicki bafer za stdout i usput mijenja
//    njegovo stanje (dokle je bafer popunjen, kad ga treba isprazniti...).
//    Moguci scenario:
//
//      main:    printf("jos sam ziv") -> upisao je pola teksta u bafer,
//                                        a jos nije azurirao poziciju
//               <-- stize SIGTERM, main je zaustavljen ovdje
//      handler: printf("Primio sam SIGTERM") -> zatekne bafer napola izmijenjen
//
//    Posljedica: izmijesan ili dupliran ispis, pokvaren bafer, ili program
//    koji se zaglavi zauvijek (deadlock) - npr. ako printf interno pozove
//    malloc dok je main bio usred malloc-a, handler ceka bravu koju drzi
//    prekinuti main, a main ne moze da nastavi dok handler ne zavrsi.
//    Ovakva greska se javlja rijetko (999 puta radi, 1000. put zaglavi),
//    pa se ne moze otkriti testiranjem.
//
//
// 2. Handler zavrsava sa _exit, a _exit NE prazni stdio bafere. (exit bi ih
//    praznio, ali upravo zato nije bezbjedan u handleru - radio bi isto sto
//    i printf iz tacke 1.) Poruka napisana printf-om mogla bi ostati u
//    baferu i nestati zajedno sa procesom: na terminalu bi se mozda
//    ispisala (tamo se bafer prazni na '\n'), ali sa ./09_signali_kill | cat
//    bi nestala. write ispisuje odmah, pa se poruka nikad ne gubi.
//
// Kad nam ipak treba printf, koristi se obrazac iz 10_signali_terminal.c:
// handler samo postavi zastavicu, a printf poziva main kad je primijeti.
void obrada_sigterm(int sig){

	//    Zato se u handleru smiju koristiti samo ASYNC-SIGNAL-SAFE funkcije
	//    (spisak: man 7 signal-safety). write, _exit, kill, waitpid jesu;
	//    printf, malloc, free, exit NISU.
	//    write je direktan sistemski poziv: nema bafer niti ikakvo stanje u
	//    memoriji procesa, pa nema sta da se zatekne napola izmijenjeno -
	//    bajtovi idu pravo jezgru.

	const char poruka[] = "[DIJETE] Primio sam SIGTERM, pospremam i izlazim.\n";
	// write(gdje, sta, koliko bajtova)
	//   STDOUT_FILENO = 1 = deskriptor standardnog izlaza (isti u koji pise i printf)
	//   sizeof(poruka) - 1 = duzina teksta bez zavrsnog '\0'. Radi samo zato
	//   sto je poruka NIZ; da je pokazivac (const char *poruka), sizeof bi dao
	//   velicinu pokazivaca (8), pa bi trebalo koristiti strlen.
	//
	//   sizeof NIJE funkcija, nego operator koji racuna KOMPAJLER u toku
	//   prevodjenja. U izvrsnom programu na ovom mjestu stoji gotov broj (50),
	write(STDOUT_FILENO, poruka, sizeof(poruka) - 1);
	_exit(0);	// zavrsi odmah, sa izlaznim kodom 0 ("uredan" kraj); NE exit - vidi tacku 2
}

int main(int argc, char *argv[]){
	// argument "ignor" u komandnoj liniji bira drugu varijantu
	int ignorisi = (argc > 1 && strcmp(argv[1], "ignor") == 0);

	pid_t pid = fork();

	if(pid == 0){
		// ---------------- DIJETE ----------------
		// signal(koji signal, sta raditi kad stigne) samo REGISTRUJE reakciju:
		// ne salje signal i ne poziva handler odmah.
		if(ignorisi){
			signal(SIGTERM, SIG_IGN);	// SIG_IGN = jezgro ce SIGTERM jednostavno odbaciti
		}else{
			// Ime funkcije BEZ zagrada = pokazivac na funkciju ("pozovi je
			// kasnije, kad stigne signal"). Sa zagradama bi se pozvala odmah.
			signal(SIGTERM, obrada_sigterm);
		}
		// pokusaj da uhvatimo SIGKILL - ne uspijeva
		// (signal vraca SIG_ERR, a errno = EINVAL - "Invalid argument")
		if(signal(SIGKILL, obrada_sigterm) == SIG_ERR){
			perror("[DIJETE] signal(SIGKILL)");
		}

		// beskonacna petlja - dijete radi dok ga signal ne zaustavi
		while(1){
			printf("[DIJETE] PID=%d, jos sam ziv...\n", getpid());
			sleep(1);
		}
	}

	// ---------------- RODITELJ ----------------
	sleep(3);	// pustimo dijete da malo radi
	printf("[RODITELJ] saljem SIGTERM djetetu %d\n", pid);
	// kill(kome, koji signal). Ime je istorijsko - kill samo SALJE signal;
	// sta ce se desiti zavisi od toga kako je dijete podesilo SIGTERM.
	kill(pid, SIGTERM);

	sleep(3);	// dajemo djetetu vremena da se uredno ugasi

	int status;
	// waitpid sa opcijom WNOHANG ne ceka, nego samo provjeri dijete:
	//   vraca 0           -> dijete jos radi (ignorisalo je SIGTERM);
	//   vraca PID djeteta -> dijete je vec zavrsilo; waitpid ga je upravo
	//                        pokupio i upisao njegov status u status.
	if(waitpid(pid, &status, WNOHANG) == 0){
		printf("[RODITELJ] dijete jos zivi, saljem SIGKILL\n");
		kill(pid, SIGKILL);		// ovo dijete ne moze da sprijeci
		waitpid(pid, &status, 0);	// sada cekamo (blokirajuce) da ga jezgro ukloni
	}

	// kako je dijete zavrsilo?
	if(WIFSIGNALED(status)){
		// ubio ga je signal: WTERMSIG daje broj signala, a strsignal njegov opis
		printf("[RODITELJ] dijete ubijeno signalom %d (%s)\n", WTERMSIG(status), strsignal(WTERMSIG(status)));
	}else{
		// zavrsilo je samo - ovdje sa _exit(0) iz handlera
		printf("[RODITELJ] dijete zavrsilo sa kodom %d\n", WEXITSTATUS(status));
	}
	return 0;
}
