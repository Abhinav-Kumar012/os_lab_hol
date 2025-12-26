#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <fcntl.h>
#define DEFAULT_MODE 0644
typedef union senum_1 {
    int value;
    struct semid_ds *info;
    unsigned short *arr;
    struct seminfo *__info; //linux specific
} senum;
typedef struct ticket_nfo {
    char tname[100];
    int no_of_seats_avl;
} ticket;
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
    int fd = open("ticket_info.bin",O_RDWR | O_CREAT,DEFAULT_MODE);
    if(fd < 0){
        exit_seq("file not opened");
    }
    ticket t = {
        .tname = "local train",
        .no_of_seats_avl = 29
    };
    if(write(fd,&t,sizeof(ticket)) < sizeof(ticket)){
        exit_seq("write failed");
    }
    close(fd);
    printf("train name : %s\ntickets avilable : %d\n",t.tname,t.no_of_seats_avl);
    // printf("%d\n",semctl(id,0,GETVAL));
    return 0;
}