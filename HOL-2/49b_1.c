#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#define DEFAULT_MODE 0644
typedef union senum_1 {
    int value;
    struct semid_ds *info;
    unsigned short *arr;
    struct seminfo *__info; //linux specific
} senum;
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
    senum s = {
        .value = 1
    };
    if(semctl(id,0,SETVAL,s) == -1){
        exit_seq("semctl failed");
    }
    return 0;
}