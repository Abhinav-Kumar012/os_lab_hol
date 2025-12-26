#include <unistd.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bits/sigaction.h>
static inline void exit_seq(char *a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
void catch (int sig){
    printf("Signal Caught - %d\n", sig);
    exit(0);
}
int main(){
    int choice = 0;
    printf("Enter 1 -> sigsegv 2 -> sigint 3 -> sigfpe : ");
    scanf("%d", &choice);
    struct sigaction action_sig;
    memset(&action_sig, 0, sizeof(action_sig));
    action_sig.sa_handler = catch;
    switch(choice){
        case 1 :
            sigaction(SIGSEGV, &action_sig, NULL);
            char *c = NULL;
            printf("%c", *c);
            break;
        case 2 :
            sigaction(SIGINT, &action_sig, NULL);
            while(1){}
            break;
        case 3 :
            sigaction(SIGFPE, &action_sig, NULL);
            int x, y = 0;
            x = 1 / y;
            printf("%d\n", x);
            break;
        default :
            exit_seq("invalid option");
            break;
    }
    return 0;
}