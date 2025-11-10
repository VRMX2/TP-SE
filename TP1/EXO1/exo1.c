#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(){
	int pid = fork();
	if(pid == -1){
		perror("fork");
        exit(1);
	}
	if(pid == 0){
		printf("Début fils \n");
		printf("Processus fils de pid=%d, ppid=%d\n", getpid(), getppid());
		sleep(6);
        printf("Fin fils\n");
		exit(0);
	}
	sleep(2);
	printf("Processus père de pid=%d, ppid=%d, mon fils a pour pid=%d\n", getpid(), getppid(), pid);
	return 0;
}