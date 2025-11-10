#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>

int compteur = 0;
pid_t pid_destinataire = 0;
// Gestionnaire de signal pour le processus M (Minute)
void handler_minute(int sig) {
compteur++;
printf("Minutes: %d\n", compteur);
if (compteur >= 60) {
compteur = 0;
printf("Minutes remises à zéro, signal envoyé à H\n");
kill(pid_destinataire, SIGUSR1);
}
}
// Gestionnaire de signal pour le processus H (Heure)
void handler_heure(int sig) {
compteur++;
printf("Heures: %d\n", compteur);
if (compteur >= 24) {
compteur = 0;
printf("Heures remises à zéro\n");
}
}
int main() {
pid_t pid_H, pid_M, pid_S;
int heure_init, minute_init, seconde_init;
// Demander l'heure initiale
printf("Entrez l'heure initiale (HH MM SS): ");
scanf("%d %d %d", &heure_init, &minute_init, &seconde_init);

pid_H = fork();
if (pid_H == 0) {
// Processus H
compteur = heure_init;
signal(SIGUSR1, handler_heure);
printf("Processus H démarré (PID: %d), Heures initiales: %d\n", getpid(),
compteur);
while(1) {
pause(); // Attendre le signal
}
exit(0);
}
// Créer le processus M (Minute)
pid_M = fork();
if (pid_M == 0) {
// Processus M
compteur = minute_init;
pid_destinataire = pid_H; // M doit envoyer à H
signal(SIGUSR1, handler_minute);
printf("Processus M démarré (PID: %d), Minutes initiales: %d\n",
getpid(), compteur);
while(1) {
pause(); // Attendre le signal
}
exit(0);
}
// Créer le processus S (Seconde)
pid_S = fork();
if (pid_S == 0) {
// Processus S
compteur = seconde_init;
printf("Processus S démarré (PID: %d), Secondes initiales: %d\n",
getpid(), compteur);
while(1) {
sleep(1); // Attendre 1 seconde
compteur++;
printf("Secondes: %d\n", compteur);

if (compteur >= 60) {
compteur = 0;
printf("Secondes remises à zéro, signal envoyé à M\n");
kill(pid_M, SIGUSR1); // Envoyer signal à M
}
}
exit(0);
}
// Processus parent
printf("\nProcessus parent (PID: %d)\n", getpid());
printf("PID de H: %d\n", pid_H);
printf("PID de M: %d\n", pid_M);
printf("PID de S: %d\n", pid_S);
printf("\nHorloge démarrée... (Ctrl+C pour arrêter)\n\n");
// Attendre les processus fils (ne se terminera jamais normalement)
wait(NULL);
wait(NULL);
wait(NULL);
return 0;
}