/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(void){
    int x = fork();
    if(x < 0){
        printf("fork failed\n");
        exit(1);
    }
    if(x == 0){
        printf("child pid : %d\n",getpid());
        sleep(1);
        printf("parent pid from child: %d\n",getppid());
    }else{
        printf("parent pid from parent : %d\n",getpid());
        return 0;
    }
    return 0;
}