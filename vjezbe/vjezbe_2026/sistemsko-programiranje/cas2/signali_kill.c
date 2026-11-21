#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <string.h>

volatile sig_atomic_t cnt = 0; 

void obrada_sigterm(int sig) {
    const char poruka[] = "Primio sam signal SIGTERM. \n";
    write(STDOUT_FILENO, poruka, sizeof(poruka));
    // _exit(0);
}

void obrada_sigint(int sig) {
    const char poruka[] = "Primio sam signal SIGINT. \n";
    write(STDOUT_FILENO, poruka, sizeof(poruka));
    cnt++;
    // _exit(0);
}

int main() {

    pid_t pid = fork();

    if(pid == 0) {
        signal(SIGTERM, obrada_sigterm);
        // signal(SIGINT, SIG_IGN);
        signal(SIGINT, obrada_sigint);
        for(int i=0;;i++) {
            printf("[DIJETE]: Jos sam ziv: %d\n", i);
            sleep(1);
            if(cnt >= 3)
                break;
        }
    } else {
        printf("[RODITELJ]: Dijete ima pid %d\n", pid);
        signal(SIGINT, SIG_IGN);

        sleep(20);

        kill(pid, SIGTERM);
        sleep(2);

        int status;
        if(waitpid(pid, &status, WNOHANG) == 0) {
            printf("[RODITELJ]: dijete jos nije zavrsilo\n");
            kill(pid, SIGKILL);
            waitpid(pid, &status, 0);
        }

        if(WIFSIGNALED(status)) {
            printf("[RODITELJ]: Dijete je zavrsilo signalom %d (%s)\n", WTERMSIG(status), strsignal(WTERMSIG(status)));
        } else {
            printf("[RODIJETLJ]: dijete zavrsilo sa kodom %d\n", WEXITSTATUS(status));
        }
    }
}