#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

pid_t pid_fils;
int tour = 0; 

void handler_pere(int sig) {
	tour = 1;
}

void handler_fils(int sig) {
	tour = 1;
}

int main() {
    pid_fils = fork();

    if (pid_fils < 0) {
        perror("Erreur fork");
        exit(1);
    }

    if (pid_fils == 0) {
		signal(SIGUSR1, handler_fils);

        for (char c = 'a'; c <= 'z'; c += 3) {
            pause(); 
            if (tour) {
                for (int i = 0; i < 3 && c + i <= 'z'; i++)
                    putchar(c + i);
                fflush(stdout);
                tour = 0;
                kill(getppid(), SIGUSR2);
            }
        }
        exit(0);
    } else {
		signal(SIGUSR2, handler_pere);
        sleep(1); 

        for (char c = 'A'; c <= 'Z'; c += 3) {
            for (int i = 0; i < 3 && c + i <= 'Z'; i++)
                putchar(c + i);
            fflush(stdout);
            kill(pid_fils, SIGUSR1); 
            pause(); 
        }

        wait(NULL);
        putchar('\n');
    }

    return 0;
}
