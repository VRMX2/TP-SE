#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
	int pid;
    int status;
    int val_f1, val_f2, val_f3;

    // ===== Création du fils f1 =====
    pid = fork();
    if (pid == -1) {
        perror("fork f1");
        exit(1);
    }
    if (pid == 0) {
        printf("Fils f1 (pid=%d, ppid=%d) retourne 5\n", getpid(), getppid());
        exit(5); // retourne 5
    }

    // ===== Création du fils f2 =====
    pid = fork();
    if (pid == -1) {
        perror("fork f2");
        exit(1);
    }
    if (pid == 0) {
        printf("Fils f2 (pid=%d, ppid=%d) retourne 10\n", getpid(), getppid());
        exit(10); // retourne 10
    }

    // ===== Création du fils f3 =====
    pid = fork();
    if (pid == -1) {
        perror("fork f3");
        exit(1);
    }
    if (pid == 0) {
        printf("Fils f3 (pid=%d, ppid=%d) retourne 3\n", getpid(), getppid());
        exit(3); // retourne 3
    }

    // ===== Père : attendre les 3 fils =====
    for (int i = 0; i < 3; i++) {
        pid_t child_pid = wait(&status); // attendre un fils
        if (WIFEXITED(status)) {
            int code = WEXITSTATUS(status);
            printf("Père : fils (pid=%d) terminé avec code %d\n", child_pid, code);

            // on associe le code au bon fils
            if (code == 5) val_f1 = code;
            else if (code == 10) val_f2 = code;
            else if (code == 3) val_f3 = code;
        }
    }

    int resultat = val_f3 * val_f2 + val_f1;
    printf("\nRésultat final = %d × %d + %d = %d\n", val_f3, val_f2, val_f1, resultat);

    return 0;
}
