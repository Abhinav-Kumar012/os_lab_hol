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
static inline void deadlock(char t,char q){
    key_t key_1 = ftok(".",(int)t);
    int id_1 = semget(key_1,1,DEFAULT_MODE | IPC_CREAT);
    if(-1 == id_1){
        exit_seq("semget failed 1");
    }
    senum s = {
        .value = 1
    };
    if(semctl(id_1,0,SETVAL,s) == -1){
        exit_seq("semctl failed");
    }
    struct sembuf sb = {
        .sem_num = 0,
        .sem_op = -1,
        .sem_flg = SEM_UNDO
    };
    if(-1 == semop(id_1,&sb,1)){
        exit_seq("semop failed");
    }
    sleep(1);
    key_t key_2 = ftok(".",(int)q);
    int id_2 = semget(key_2,1,DEFAULT_MODE);
    if(-1 == id_2){
        exit_seq("semget failed 2");
    }
    if(-1 == semop(id_2,&sb,1)){
        exit_seq("semop failed");
    }
    sb.sem_op = 1;
    if(-1 == semop(id_1,&sb,1)){
        exit_seq("semop failed");
    }
    if(-1 == semop(id_2,&sb,1)){
        exit_seq("semop failed");
    }
}
int main(void){
    int x = fork();
    if(x != 0){
        printf("in parent process , pid = %d\n",getpid());
        deadlock('a','b');
        printf("exit parent\n");
    }else{
        printf("in child process , pid = %d\n",getpid());
        deadlock('b','a');
        printf("exit child\n");
    }
    return 0;
}