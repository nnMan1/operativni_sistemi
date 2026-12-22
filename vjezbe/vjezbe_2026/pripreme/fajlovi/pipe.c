// =====================================================================
// pipe.c -- kopija c5/zad29.c iz Materijali/sistemsko-programiranje
// =====================================================================
// Na slajdovima: sekcija 10, oznaka "pipe.c (c5/zad29.c, ispravljeno)".
// Ispravke u odnosu na original (original u Materijali nije mijenjan):
//   - svaki proces odmah zatvara kraj pipe-a koji ne koristi
//   - provjera fork-a i read-a
//   - roditelj ceka dijete: wait()
// =====================================================================

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
      pid_t pid;

      int pipefd[2];

      if(pipe(pipefd)==-1){
            perror("pipe error");
            exit(1);
      }

      pid = fork();
      if(pid==-1){
            perror("fork error");
            exit(1);
      }

      if(pid!=0){
            // parent
            close(pipefd[0]);             // roditelj ne cita
            int number = 29;
            write(pipefd[1], &number, sizeof(int));
            close(pipefd[1]);
            wait(NULL);
      }else{
            // child
            close(pipefd[1]);             // dijete ne pise
            int receivedNum;
            if(read(pipefd[0], &receivedNum, sizeof(int)) != sizeof(int)){
                  fprintf(stderr, "read error\n");
                  exit(1);
            }
            printf("Child received a number: %d\n", receivedNum);
            close(pipefd[0]);
      }

      return 0;
}
