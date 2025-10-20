

#include <stdio.h>
#include <stdlib.h>      // exit()
#include <unistd.h>      // fork(), getpid(), getppid(), sleep()
#include <sys/types.h>   // pid_t
#include <sys/wait.h>    // wait()
#include <errno.h>       // errno

int main(void) {
    pid_t pid;
    int status;
    
    printf("\n=== DEBUT DU PROGRAMME ===\n");
    printf("Processus initial: PID=%d, PPID=%d\n\n", getpid(), getppid());
    
    // Création du processus fils
    pid = fork();
    
    if (pid == -1) {
        /* Gestion d'erreur en cas d'échec du fork */
        perror("Erreur lors du fork");
        exit(EXIT_FAILURE);
    }
    
    if (pid == 0) {
        /*************************************
         * CODE DU PROCESSUS FILS
         *************************************/
        printf("┌─────────────────────────────────────┐\n");
        printf("│       PROCESSUS FILS ACTIF          │\n");
        printf("└─────────────────────────────────────┘\n");
        printf("  → PID du fils    : %d\n", getpid());
        printf("  → PPID (père)    : %d\n", getppid());
        printf("  → Le fils va dormir 6 secondes...\n\n");
        
        sleep(6);
        
        printf("┌─────────────────────────────────────┐\n");
        printf("│    PROCESSUS FILS SE TERMINE        │\n");
        printf("└─────────────────────────────────────┘\n");
        printf("  → Fin du fils (PID=%d)\n\n", getpid());
        
        exit(EXIT_SUCCESS); // Fin normale du processus fils
    }
    
    /*************************************
     * CODE DU PROCESSUS PÈRE
     *************************************/
    printf("┌─────────────────────────────────────┐\n");
    printf("│       PROCESSUS PÈRE ACTIF          │\n");
    printf("└─────────────────────────────────────┘\n");
    printf("  → PID du père    : %d\n", getpid());
    printf("  → PPID (grand-père): %d\n", getppid());
    printf("  → PID du fils créé: %d\n", pid);  // MODIFICATION: affichage du PID du fils
    printf("  → Le père va dormir 2 secondes...\n\n");
    
    sleep(2);
    
    printf("┌─────────────────────────────────────┐\n");
    printf("│   LE PÈRE ATTEND LA FIN DU FILS     │\n");
    printf("└─────────────────────────────────────┘\n");
    
    // Attente de la fin du processus fils (BONNE PRATIQUE)
    if (wait(&status) == -1) {
        perror("Erreur lors du wait");
        exit(EXIT_FAILURE);
    }
    
    if (WIFEXITED(status)) {
        printf("  → Le fils (PID=%d) s'est terminé normalement\n", pid);
        printf("  → Code de retour: %d\n", WEXITSTATUS(status));
    } else {
        printf("  → Le fils s'est terminé anormalement\n");
    }
    
    printf("\n=== FIN DU PROGRAMME ===\n");
    printf("Le processus père (PID=%d) se termine.\n\n", getpid());
    
    return EXIT_SUCCESS;
}

