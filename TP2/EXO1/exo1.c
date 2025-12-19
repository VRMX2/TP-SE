#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>


int semcreate(key_t key, int n){
	int semid;
	semid = semget(key, n, IPC_CREAT | IPC_EXCL | 0666);
	if(semid == -1){
		printf("groupe existe deja\n");
        semid = semget(key, n, 0);
	}else{
        printf("groupe cree\n");
	}

	return semid;
}

int main(){
	key_t key = ftok(".", 'A');
	if(key == -1){
		perror("ftok");
		return 1;
	}

	semid = semcreate(key, 4);
	if(semid == -1){
		perror("error semcreate");
        return 1;
	}

	printf("Semaphore ID: %d\n", semid);
    
	return 0;
}