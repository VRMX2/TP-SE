#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2, pid3, pid4, pid5;

    printf("P0 (pid=%d, ppid=%d) démarre\n", getpid(), getppid());

    // ======== Création de P1 ========
    pid1 = fork();
    if (pid1 == -1) {
        perror("Erreur fork P1");
        exit(1);
    }

    if (pid1 == 0) {  // ==== Processus P1 ====
        printf("P1 (pid=%d, ppid=%d)\n", getpid(), getppid());

        // ---- Création de P3 ----
        pid3 = fork();
        if (pid3 == -1) {
            perror("Erreur fork P3");
            exit(1);
        }
        if (pid3 == 0) {
            printf("P3 (pid=%d, ppid=%d)\n", getpid(), getppid());
            sleep(10);
            printf("P3 (pid=%d) termine\n", getpid());
            exit(0);
        }

        // ---- Création de P4 ----
        pid4 = fork();
        if (pid4 == -1) {
            perror("Erreur fork P4");
            exit(1);
        }
        if (pid4 == 0) {
            printf("P4 (pid=%d, ppid=%d)\n", getpid(), getppid());
            sleep(10);
            printf("P4 (pid=%d) termine\n", getpid());
            exit(0);
        }

        // ---- P1 attend P3 et P4 ----
        wait(NULL);
        wait(NULL);
        printf("P1 (pid=%d) termine\n", getpid());
        sleep(10);
        exit(0);
    }

    // ======== Création de P2 ========
    pid2 = fork();
    if (pid2 == -1) {
        perror("Erreur fork P2");
        exit(1);
    }

    if (pid2 == 0) {  // ==== Processus P2 ====
        printf("P2 (pid=%d, ppid=%d)\n", getpid(), getppid());
        sleep(10);
        printf("P2 (pid=%d) termine\n", getpid());
        exit(0);
    }

    // ======== P0 attend la fin de P1 et P2 ========
    wait(NULL);
    wait(NULL);
    printf("P0 : P1 et P2 terminés, création de P5...\n");

    // ======== Création de P5 ========
    pid5 = fork();
    if (pid5 == -1) {
        perror("Erreur fork P5");
        exit(1);
    }

    if (pid5 == 0) {
        printf("P5 (pid=%d, ppid=%d)\n", getpid(), getppid());
        sleep(10);
        printf("P5 (pid=%d) termine\n", getpid());
        exit(0);
    }

    // ======== P0 attend P5 ========
    wait(NULL);
    printf("P0 (pid=%d) termine\n", getpid());
    sleep(10);
    return 0;
}
