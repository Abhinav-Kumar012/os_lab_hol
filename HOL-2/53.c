#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <signal.h>
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
void timer(){
    printf("10 seconds and 10 ms has passed\n");
}
int main(void){
    struct itimerval timer_it = {
        .it_value.tv_sec = 10,
        .it_value.tv_usec = 10,
        .it_interval.tv_sec = 10,
        .it_interval.tv_usec = 10
    };
    char choice = 'p';
    printf("choose [ITIMER_REAL(a)/ITIMER_VIRTUAL(b)/ITIMER_PROF(c)] : ");
    scanf("%c",&choice);
    switch (choice){
        case 'a' :
            signal(SIGALRM, timer);
            setitimer(ITIMER_REAL, &timer_it, NULL);
            break;
        case 'b' :
            signal(SIGVTALRM, timer);
            setitimer(ITIMER_VIRTUAL, &timer_it, NULL);
            break;
        case 'c' :
            signal(SIGPROF, timer);
            setitimer(ITIMER_PROF, &timer_it, NULL);
            break;
        default:
            exit_seq("please choose from a/b/c");
            break;
    }
    while (1){}
    return 0;
}