#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

volatile sig_atomic_t signal_recu = 0;
pid_t autre_pid;

void gestionnaire_signal(int sig) {
    if (sig == SIGUSR1) {
        signal_recu = 1;
    }
}

void attendre_signal() {
    while (!signal_recu)
        pause();
    signal_recu = 0;
}

void envoyer_signal() {
    kill(autre_pid, SIGUSR1);
}

void processus_fils() {
    char min[] = "abcdefghijklmnopqrstuvwxyz";
    int idx = 0;
	int groupes[] = {3, 3, 4, 5, 6, 5};
    int nb = 6;

    for (int g = 0; g < nb; g++) {
        attendre_signal();
        for (int i = 0; i < groupes[g]; i++)
            putchar(min[idx++]);
        fflush(stdout);
        envoyer_signal();
    }
}

void processus_parent() {
    char maj[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int idx = 0;
    int groupes[] = {1, 2, 3, 4, 5, 6, 6}; 
    int nb = 7;

    for (int g = 0; g < nb; g++) {
        for (int i = 0; i < groupes[g]; i++)
            putchar(maj[idx++]);
        fflush(stdout);
        if (g < nb - 1) {
            envoyer_signal();
            attendre_signal();
        }
    }
    putchar('\n');
}

int main() {
    struct sigaction sa;
    sa.sa_handler = gestionnaire_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGUSR1, &sa, NULL);

    pid_t pid = fork();
    if (pid == 0) {
        autre_pid = getppid();
        processus_fils();
        exit(0);
    } else {
        autre_pid = pid;
        usleep(100000);
        processus_parent();
        wait(NULL);
    }
    return 0;
}
