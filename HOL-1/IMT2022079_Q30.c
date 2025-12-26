/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/stat.h>
int main(void){
    int x = fork();
    if(x < 0){
        printf("fork failed\n");
        exit(1);
    }
    if(x!=0){
        exit(0);
    }else{
        int s1 = setsid();
        if(s1 < 0){
            printf("setting session leader failed\n");
            exit(1);
        }
        chdir("/");
        umask(0);
        time_t cur_time;
        for(int i=0;i<10;i++){
            sleep(10);
            time(&cur_time);
            printf("current time : %s",ctime(&cur_time));
        }
    }
    return 0;
}