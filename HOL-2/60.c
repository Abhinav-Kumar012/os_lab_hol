#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
int main(void){
    printf("SIGINT ignored\n");
    signal(SIGINT, SIG_IGN);
    sleep(5);
    printf("SIGINT restored\n");
    signal(SIGINT, SIG_DFL);
    sleep(5);
    return 0;
}