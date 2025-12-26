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
    int id = semget(key,1,DEFAULT_MODE);
    if(id == -1){
        exit_seq("semget failed");
    }
    struct sembuf sb = {
        .sem_num = 0,
        .sem_op = -1,
        .sem_flg = SEM_UNDO
    };
    if(-1 == semop(id,&sb,1)){
        exit_seq("semop failed");
    }
    printf("locked section start\n");
    int fd = open("ticket_info.bin",O_RDWR | O_EXCL,DEFAULT_MODE);
    if(fd < 0){
        exit_seq("file not opened");
    }
    lseek(fd,0L,SEEK_SET);
    ticket t;
    if(read(fd,&t,sizeof(ticket)) != sizeof(ticket)){
        exit_seq("read failed");
    }
    printf("current status : \ntrain name : %s\ntickets avl : %d\n",t.tname,t.no_of_seats_avl);
    t.no_of_seats_avl += 1;
    lseek(fd,0L,SEEK_SET);
    if(write(fd,&t,sizeof(ticket)) != sizeof(ticket)){
        exit_seq("write failed");
    }
    printf("new status : \ntrain name : %s\ntickets avl : %d\n",t.tname,t.no_of_seats_avl);
    sb.sem_op = 1;
    close(fd);
    if(-1 == semop(id,&sb,1)){
        exit_seq("semop failed - 2");
    }
    printf("locked section end\n");
    // printf("%d\n",semctl(id,0,GETVAL));
    return 0;
}