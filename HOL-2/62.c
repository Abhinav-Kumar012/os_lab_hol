#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <bits/sigaction.h>
int main(void){
    struct sigaction action;
    memset(&action,0,sizeof(action));
    action.sa_handler = SIG_IGN;
    printf("SIGINT ignores\n");
    sigaction(SIGINT,&action,NULL);
    sleep(5);
    memset(&action,0,sizeof(action));
    action.sa_handler = SIG_DFL;
    printf("SIGINT restored\n");
    sigaction(SIGINT,&action,NULL);
    sleep(5);
    return 0;
}