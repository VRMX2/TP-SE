/* infini_sigint.c */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

void sigint_handler(int signum) {
    /* handler simple : affiche et revient (ne termine pas) */
    printf("\nReceived signal %d: Hello ! I am here\n", signum);
    fflush(stdout);
    /* on retourne pour continuer l'exécution */
}

int main(void) {
    struct sigaction sa;
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0; /* pas de flags particuliers */

    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }

    printf("infini_sigint: pid=%d, ppid=%d\n", getpid(), getppid());
    /* boucle infinie, le processus reste en vie et répond au SIGINT */
    while (1) {
        pause(); /* attend un signal ; économise CPU */
    }

    return 0;
}
