#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>


union semun{
    int val;
    struct semid_ds *buf;
    unsigned short *array;
}

struct sembuf{
    short sem_num;
    short sem_op;
    short sem_flg;
}

int p(int semid, int numsem){
    struct sembuf operation;
    operation.sem_num = numsem;
    operation.sem_op = -1;
    operation.sem_flg = 0;

    if(semop(semid,&operation,1)==-1){
        perror('error');
        return -1;
    }

    return 0;
}

int v(int semid, int numsem){
    struct sembuf operation;
    operation.sem_num = numsem;
    operation.sem_op = 1;
    operation.sem_flg = 0;

    if(semop(semid,&operation,1)==-1){
        perror('error');
        return -1;
    }

    return 0;
}

int z(int semid, int numsem){
    struct sembuf operation;
    operation.sem_num = numsem;
    operation.sem_op = 0;
    operation.sem_flg = 0;

    if(semop(semid,&operation,1)==-1){
        perror('error');
        return -1;
    }

    return 0;
}



void barriere(int semid,int n){
    p(semid,1);

    int compteur = semctl(semid,0,GETVAL);
    compteur++;

    union semun arg;
    arg.val = compteur;
    semctl(semid,0,SETVAL,arg);

    if(compteur == n){
        for(int i=0; i<n-1;i++){
            v(senid,2);
        }
        v(semid,1);
    }else{
        v(semid,1);
        p(semid,2);
    }


    p(semid,1);

    int compteur = semctl(semid,0,GETVAL);
    compteur--;

    union semun arg;
    arg.val = compteur;
    semctl(semid,0,SETVAL,arg);

    if(compteur == 0){
        v(senid,1);
    }else{
        v(semid,1);
        p(senid,2);
    }

}




int semdestroy(int semid){
    if(semctl(semid,0,IPC_RMID)== -1){
        perror("erorr destruction semaphore");
        return -1;
    }
    return 0;
}






int main() {

    key_t cle = ftok("barriere.c", 65);
    if (cle == -1) {
        perror("Erreur ftok");
        exit(1);
    }

    int N = 5;  // nombre de processus à synchroniser par la barrière

    // Création du groupe de 3 sémaphores :
    // sem[0] = compteur
    // sem[1] = mutex
    // sem[2] = file d'attente
    int semid = semget(cle, 3, IPC_CREAT | 0666);
    if (semid == -1) {
        perror("Erreur semget");
        exit(1);
    }

    // ----------------------------
    // Initialisation des sémaphores
    // ----------------------------
    union semun arg;

    // compteur = 0
    arg.val = 0;
    semctl(semid, 0, SETVAL, arg);

    // mutex = 1
    arg.val = 1;
    semctl(semid, 1, SETVAL, arg);

    // file d'attente = 0
    arg.val = 0;
    semctl(semid, 2, SETVAL, arg);


    printf("\n=== Test de la barrière avec %d processus ===\n\n", N);

    // ----------------------------
    // Création des processus
    // ----------------------------
    for (int i = 0; i < N; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("Erreur fork");
            exit(1);
        }

        if (pid == 0) {
            // PROCESSUS FILS
            printf("Processus %d arrive à la barrière\n", getpid());

            barriere(semid, N);

            printf("Processus %d passe la barrière\n", getpid());
            exit(0);
        }
    }

    // ----------------------------
    // Le père attend tous les fils
    // ----------------------------
    for (int i = 0; i < N; i++)
        wait(NULL);

    printf("\nTous les processus ont passé la barrière.\n");

    // ----------------------------
    // Destruction du groupe de sémaphores
    // ----------------------------
    semdestroy(semid);

    return 0;
}
