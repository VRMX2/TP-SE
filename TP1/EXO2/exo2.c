#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(){
	pid_t f1, f2, f3;
	int status, result, val1, val2, val3;

	printf("Parent PID: %d Start\n", getpid());

	f1 = fork();
	if(f1 == -1){
		perror("Fork failed");
		exit(EXIT_FAILURE);
	}
	if(f1 == 0){
		// First child process
		printf("First Child PID: %d, Parent PID: %d\n", getpid(), getppid());
        exit(5);
	}

	f2 = fork();
	if(f2 == -1){
		perror("Fork failed");
		exit(EXIT_FAILURE);
	}
	if(f2 == 0){
		// second child process
		printf("Second Child PID: %d, Parent PID: %d\n", getpid(), getppid());
        exit(10);
	}

	f3 = fork();
	if(f3 == -1){
		perror("Fork failed");
		exit(EXIT_FAILURE);
	}
	if(f3 == 0){
		// Third child process
		printf("Third Child PID: %d, Parent PID: %d\n", getpid(), getppid());
        exit(3);
	}

	printf("Parent PID: %d Waiting for children to terminate...\n", getpid());

	waitpid(f1, &status, 0);
	if(WIFEXITED(status)){
		val1 = WEXITSTATUS(status);
        printf("First Child PID: %d terminated with exit code: %d\n", f1, val1);
	}
	waitpid(f2, &status, 0);
    if(WIFEXITED(status)){
        val2 = WEXITSTATUS(status);
        printf("Second Child PID: %d terminated with exit code: %d\n", f2, val2);
	}
    waitpid(f3, &status, 0);
    if(WIFEXITED(status)){
        val3 = WEXITSTATUS(status);
        printf("Third Child PID: %d terminated with exit code: %d\n", f3, val3);
    }

    result = val1 + val2 + val3;
	printf("Sum of exit codes: %d + %d + %d = %d\n", val1, val2, val3, result);
	printf("Parent PID: %d End\n", getpid());


    return 0;
}