#include <stdio.h>
#include <unistd.h>
#include <signal.h>
int main(void){
    int pid;
    printf("Enter pid of process to stop\n");
    scanf("%d", &pid);
    kill(pid, SIGSTOP);
    return 0;
}