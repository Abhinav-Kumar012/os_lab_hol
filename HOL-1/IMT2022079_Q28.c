/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/resource.h>
#define NEW_NICE 1
int main(void){
    int priority = getpriority(PRIO_PROCESS,getpid());
    if(priority < 0){
        printf("priority fetch failed\n");
        exit(1);
    }
    printf("old priority : %d\n",priority);
    int stat = nice(NEW_NICE);
    if(stat == -1){
        printf("nice value setting failed\n");
        exit(1);
    }
    priority = getpriority(PRIO_PROCESS,getpid());
    if(priority < 0){
        printf("priority fetch failed\n");
        exit(1);
    }
    printf("new priority : %d\n",priority);
    return 0;
}