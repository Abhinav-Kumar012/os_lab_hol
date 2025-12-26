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
    if(x!=0){
        printf("parent pid : %d\n",getpid());
        printf("child pid : %d\n",x);
    }
    return 0;
}