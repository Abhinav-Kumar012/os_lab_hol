/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
int main(void){
    int x = fork();
    int y = fork();
    if(x < 0 || y < 0){
        printf("fork failed\n");
        exit(1);
    }
    if(x!=0 && y!=0){
        int stat = -1;
        waitpid(x,&stat,0);
        printf("child status : %d\n",WEXITSTATUS(stat));
    }else{
        exit(1);
    }
    return 0;
}