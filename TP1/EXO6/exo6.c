#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

pid_t pidH, pidM, pidS;
int h = 10, m = 20, s = 30;

void handler_Minute(int sig)
{
    m++;
    if (m == 60)
    {
        m = 0;
		kill(pidH, SIGUSR1);
    }
}


void handler_Hour(int sig){
	h++;
    if(h == 24) h = 0;
}



int main(){
	pidH = fork();
	if(pidH == 0){
		signal(SIGUSR1, handler_Hour);
		while(1){
			pause();
		}
	}

	pidM = fork();
    if(pidM == 0){
        signal(SIGUSR1, handler_Minute);
        while(1){
            pause();
        }
	}
	pidS = fork();
    if(pidS == 0){
        while(1){
            sleep(1);
            s++;
            if(s == 60){
                s = 0;
                kill(pidM, SIGUSR1);
            }
        }
    }
    while(1){
        sleep(1);
		printf("time=> %02d:%02d:%02d\n", h, m, s);
    }
    return 0;
}