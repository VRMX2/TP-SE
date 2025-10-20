#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>


int main() {
    pid_t f1, f2, f3;
    int status;
    int val1 = 0, val2 = 0, val3 = 0;
    int resultat;
    
    printf("Processus père (PID: %d) - Début\n", getpid());
    
    // Création du fils f1
    f1 = fork();
    
    if (f1 == -1) {
        perror("Erreur fork f1");
        exit(1);
    }
    
    if (f1 == 0) {
        printf("Fils f1 (PID: %d) - Retourne la valeur 5\n", getpid());
        sleep(1); 
        exit(5);   
    }
    
    // Création du fils f2
    f2 = fork();
    
    if (f2 == -1) {
        perror("Erreur fork f2");
        exit(1);
    }
    
    if (f2 == 0) {
        printf("Fils f2 (PID: %d) - Retourne la valeur 10\n", getpid());
        sleep(2);  
        exit(10);  
    }
    
    // Création du fils f3
    f3 = fork();
    
    if (f3 == -1) {
        perror("Erreur fork f3");
        exit(1);
    }
    
    if (f3 == 0) {
        // Code du fils f3
        printf("Fils f3 (PID: %d) - Retourne la valeur 3\n", getpid());
        sleep(3); 
        exit(3);  
    }
    
    // Code du père - Attente des trois fils
    printf("\nPère attend la terminaison des fils...\n\n");
    
    // Attente du fils f1
    waitpid(f1, &status, 0);
    if (WIFEXITED(status)) {
        val1 = WEXITSTATUS(status);
        printf("Père: f1 (PID: %d) terminé avec la valeur %d\n", f1, val1);
    }
    
    // Attente du fils f2
    waitpid(f2, &status, 0);
    if (WIFEXITED(status)) {
        val2 = WEXITSTATUS(status);
        printf("Père: f2 (PID: %d) terminé avec la valeur %d\n", f2, val2);
    }
    
    // Attente du fils f3
    waitpid(f3, &status, 0);
    if (WIFEXITED(status)) {
        val3 = WEXITSTATUS(status);
        printf("Père: f3 (PID: %d) terminé avec la valeur %d\n", f3, val3);
    }
    
    // Calcul : 3 × 10 + 5
    resultat = val3 * val2 + val1;
    
    printf("\n========================================\n");
    printf("Calcul: %d × %d + %d = %d\n", val3, val2, val1, resultat);
    printf("========================================\n");
    
    printf("\nPère (PID: %d) - Fin du programme\n", getpid());
    
    return 0;
}