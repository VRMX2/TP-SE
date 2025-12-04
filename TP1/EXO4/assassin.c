#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main(void){
    pid_t pid;
    printf("Enter a process ID to terminate: ");
    if(scanf("%d", &pid) != 1){
        fprintf(stderr, "Invalid input.\n");
        return 1;
    }

    if(kill(pid, SIGKILL) == -1){
        perror("Failed to terminate process");
        return 1;
    }
    printf("Process %d has been terminated.\n", pid);
    
    return 0;
}