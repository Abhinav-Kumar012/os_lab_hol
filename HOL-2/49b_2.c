#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/shm.h>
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
    int key = ftok(".",'A');
    int sem_id = semget(key,1,DEFAULT_MODE);
    if(-1 == sem_id){
        exit_seq("semget failed");
    }
    struct sembuf s = {
        .sem_num = 0,
        .sem_op = -1,
        .sem_flg = IPC_NOWAIT
    };
    if(-1 == semop(sem_id,&s,1)){
        exit_seq("semop failed");
    }
    printf("in critical section\n");
    key_t key_2 = ftok(".",'p');
    int shm_id = shmget(key_2,100,IPC_CREAT | DEFAULT_MODE);
    char *ptr = shmat(shm_id,NULL,0);
    if((char *)-1 == ptr){
        exit_seq("shmat failed");
    }
    printf("string to be stores : ");
    scanf("%s",ptr);
    s.sem_op = 1;
    shmdt(ptr);
    if(-1 == semop(sem_id,&s,1)){
        exit_seq("semop failed 2");
    }
    printf("out of critical section\n");
    return 0;
}