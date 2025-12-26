#include <stdio.h>
#include <unistd.h>
#include <signal.h>
int main(void){
    if (!fork()){
        printf("Child process pid: %d\n", getpid());
        kill(getppid(), SIGKILL);
        printf("Parent process killed\n");
    }
    else{
        printf("Parent Process, pid: %d\n", getpid());
        while(1){}
    }
    return 0;
}