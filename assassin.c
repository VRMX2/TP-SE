/* assassin.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <errno.h>

int main(void) {
    __pid_t pid;
    printf("Entrez le PID à tuer avec SIGINT: ");
    if (scanf("%d", &pid) != 1) {
        fprintf(stderr, "Lecture du PID échouée\n");
        return 1;
    }

    if (kill(pid, SIGINT) == -1) {
        perror("kill");
        return 1;
    }

    printf("SIGINT envoyé au PID %d\n", pid);
    return 0;
}
