#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <bits/sigaction.h>
/*
    * will not work SIGSTOP and SIGKILL cannot be caught
*/
void catch (int sig){
    printf("Signal Caught - %d\n", sig);
    exit(0);
}
int main(void){
    printf("pid (reciever): %d\n", getpid());
    struct sigaction ac;
    memset(&ac, 0, sizeof(ac));
    ac.sa_handler = catch;
    sigaction(SIGSTOP, &ac, NULL);
    while(1){}
    return 0;
}