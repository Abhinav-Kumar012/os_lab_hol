#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#define DEFAULT_MODE 0644
union semun {
    int value;
    struct semid_ds *info;
    unsigned short *arr;
    struct seminfo *__info; //linux specific
};
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
int main(void){
    key_t key = ftok(".",'A');
    int id = semget(key,1,IPC_CREAT | DEFAULT_MODE);
    if(id == -1){
        exit_seq("semget failed");
    }
    union semun s;
    char choice = '\0';
    printf("choose an option [binary semaphore(a)/counting semaphore(b)] : ");
    scanf("%c",&choice);
    switch (choice){
        case 'a':
            s.value = 1;
            break;
        case 'b':
            int a = -1;
            printf("enter a number (positive only) : ");
            scanf("%d",&a);
            if(a < 0){
                exit_seq("enter a positive number");
            }
            s.value = a;
            break;
        default:
            exit_seq("enter only a or b");
            break;
    }
    int stat = semctl(id,0,SETVAL,s);
    if(stat != 0){
        exit_seq("semctl failed");
    }
    //printf("%d\n",semctl(id,0,GETVAL));
    return 0;
}