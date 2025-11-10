/* assassin.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int main(void) {
    pid_t pid;
    printf("Entrez le pid à tuer (SIGINT) : ");
    if (scanf("%d", &pid) != 1) {
        fprintf(stderr, "Lecture du PID échouée\n");
        return 1;
    }

    if (kill(pid, SIGINT) == -1) {
        perror("kill");
        return 1;
    }

    printf("SIGINT envoyé à %d\n", pid);
    return 0;
}
