#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#define DEFAULT_MODE 0644
static inline void exit_seq(char* restrict a){
    fprintf(stderr,"%s\n",a);
    exit(EXIT_FAILURE);
}
int main(void){
    int key = ftok(".",'A');
    int id = semget(key,1,DEFAULT_MODE);
    if(-1 == id){
        exit_seq("semget failed");
    }
    if(-1 == semctl(id,0,IPC_RMID)){
        exit_seq("semctl failed");
    }
    return 0;
}