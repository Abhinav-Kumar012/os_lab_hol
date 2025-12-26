/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
int main(void){
    int max_prio = sched_get_priority_max(SCHED_FIFO);
    int min_prio = sched_get_priority_min(SCHED_FIFO);
    if(max_prio < 0 || min_prio < 0){
        printf("couldn't get priority\n");
        exit(1);
    }
    printf("max priority : %d\n",max_prio);
    printf("min priority : %d\n",min_prio);
    return 0;
}