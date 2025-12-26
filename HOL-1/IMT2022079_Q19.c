/*
* use ps -aux | grep <pid of child> to see status 
* it kills the child process after 100 secs 
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
int main(void){
    int x = fork();
    if(x < 0){
        printf("fork failed\n");
        exit(1);
    }
    if(x == 0){
        while(1){}
    }else{
        printf("parent pid : %d\n",getpid());
        printf("child pid : %d\n",x);
        char inp;
        printf("mode [running(a)/sleeping(b)/stopped(c)] : ");
        scanf("%c",&inp);
        switch (inp){
            case 'a':
                kill(x,SIGCONT);
                break;
            case 'b':
                kill(x,SIGUSR1);
                break;
            case 'c':
                kill(x,SIGSTOP);
                break;
            default:
                printf("please choose from a/b/c\n");
                break;
        }
        sleep(100);
        kill(x,SIGKILL);
    }
    return 0;
}