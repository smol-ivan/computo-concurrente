#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define N 2

int main() {
    int i, status = 0;
    pid_t pid, pid_raiz;
    pid_raiz = getpid();

    for (i = 0; i < N; i++) {
        if ((pid = fork()) == 0) {
            printf("Soy el proceso hijo: %d y mi padre es  %d \n", getpid(),
                   getppid());
        } else {
            if (pid == -1) {
                printf("Error en la creacion de proceso \n");
                exit(1);
            } else {
                printf("Soy el proceso padre: %d \n", getpid());
                wait(&status);
                if (pid_raiz == getpid()) {
                    printf("El numero de proceso que somos es de: %d \n",
                           WEXITSTATUS(status) + 1);
                    exit(0);
                } else {
                    exit(WEXITSTATUS(status) + 1);
                }
            }
        }
    }
    sleep(3);
    return 0;
}
