#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
#include <signal.h>
void seg_faul_hd(){
    printf("Segmentation fault caught\n");
    exit(0);
}
void sig_int_hd(){
    printf("\nSIGINT received\n");
    exit(0);
}
void fp_error_hd(){
    printf("Floating point error caught\n");
    exit(0);
}
void alarm_hd(int signum){
    printf("Signal received (alarm related)\n");
}
int main(void){
    int choice, x, y;
    printf("Choose an option: [(1)SIGSEGV/(2)SIGINT/(3)SIGFPE/(4)SIGALRM (alarm system call)/(5)SIGALRM (setitimer system call)/(6)SIGVTALRM (setitimer system call)/(7)SIGPROF (setitimer system call)]\n");
    scanf("%d", &choice);

    struct itimerval timer_it ={
        .it_value = {
            .tv_sec = 2,
            .tv_usec = 0
        },
        .it_interval = {
            .tv_sec = 2,
            .tv_usec = 0
        }
    };
    switch (choice){
        case 1:
            signal(SIGSEGV, seg_faul_hd);
            char *str;
            str = NULL;
            printf("%c\n", *(str + 1));
            printf("No segmentation fault\n");
            break;
        case 2:
            signal(SIGINT, sig_int_hd);
            printf("Waiting 5 seconds for SIGINT\n");
            sleep(5);
            break;
        case 3:
            x = 3;
            y = 0;
            signal(SIGFPE, fp_error_hd);
            printf("%d\n", x / y);
            printf("No error\n");
            break;
        case 4:
            signal(SIGALRM, alarm_hd);
            while (1){
                printf("Alarm set\n");
                alarm(2);
                sleep(3);
            }
            break;
        case 5:
            signal(SIGALRM, alarm_hd);
            setitimer(ITIMER_REAL, &timer_it, NULL);
            while (1){}
            break;
        case 6:
            signal(SIGVTALRM, alarm_hd);
            setitimer(ITIMER_VIRTUAL, &timer_it, NULL);
            while (1){}
            break;
        case 7:
            signal(SIGPROF, alarm_hd);
            setitimer(ITIMER_PROF, &timer_it, NULL);
            while (1){}
            break;
        default:
            printf("Invalid choice\n");
            break;
        }
    return 0;
}