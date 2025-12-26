/*
* use as sudo or else it will fail
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sched.h>
void print_policy(int policy){
    switch(policy){
        case SCHED_OTHER:
            printf("other policy\n");
            break;
        case SCHED_FIFO:
            printf("Fifo policy\n");
            break;
        case SCHED_RR:
            printf("round robin policy\n");
            break;
        default:
            printf("Unknown policy , policy = %d\n",policy);
            break;
    }
}
int main(void){
    int policy = sched_getscheduler(getpid());
    if(policy < 0){
        printf("policy fetch failed\n");
        exit(1);
    }
    printf("current policy : ");
    print_policy(policy);
    struct sched_param mod_priority = {99};
    int stat = sched_setscheduler(getpid(),SCHED_FIFO,&mod_priority);
    if(stat < 0){
        printf("policy change failed %d\n",stat);
        exit(1);
    }
    policy = sched_getscheduler(getpid());
    if(policy < 0){
        printf("policy fetch failed");
        exit(1);
    }
    printf("new policy : ");
    print_policy(policy);
    return 0;
}