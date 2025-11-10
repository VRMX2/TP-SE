/* infini.c */
#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("infini: pid=%d, ppid=%d\n", getpid(), getppid());
    while (1) {
        /* boucle infinie : affiche un point toutes les secondes pour voir que ça tourne */
        putchar('.');
        fflush(stdout);
        sleep(1);
    }
	return 0;
}
