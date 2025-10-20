#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    int n;
    pid_t pid;
    
    // Demander le nombre de fils à créer
    printf("Entrez le nombre de processus fils à créer : ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Erreur : nombre invalide\n");
        exit(EXIT_FAILURE);
    }
    
    printf("\n=== Processus père (PID=%d) démarre la création de %d fils ===\n\n", 
           getpid(), n);
    
    // Création de n processus fils
    for (int i = 0; i < n; i++) {
        pid = fork();
        
        if (pid == -1) {
            // Erreur lors du fork
            perror("Erreur fork");
            exit(EXIT_FAILURE);
        }
        
        if (pid == 0) {
            // Code du processus fils
            pid_t mon_pid = getpid();
            pid_t pid_pere = getppid();
            
            printf("Fils %d de PID %d : Bonjour, le PID de mon père est %d\n", 
                   i + 1, mon_pid, pid_pere);
            
            // Attendre 6 secondes
            sleep(6);
            
            printf("Fils %d de PID %d : Au revoir, le PID de mon père est %d\n", 
                   i + 1, mon_pid, getppid());
            
            exit(EXIT_SUCCESS);  // Le fils termine son exécution
        }
        
        // Le père continue la boucle pour créer les autres fils
    }
    
    // Code du père : attendre la fin de tous les fils
    printf("\n=== Processus père (PID=%d) attend la fin de tous ses fils ===\n\n", 
           getpid());
    
    for (int i = 0; i < n; i++) {
        int status;
        pid_t fils_termine = wait(&status);
        
        if (fils_termine > 0) {
            if (WIFEXITED(status)) {
                printf("Père : Le fils (PID=%d) s'est terminé avec le code %d\n", 
                       fils_termine, WEXITSTATUS(status));
            }
        }
    }
    
    printf("\n=== Processus père (PID=%d) : Tous les fils ont terminé ===\n", 
           getpid());
    
    return EXIT_SUCCESS;
}