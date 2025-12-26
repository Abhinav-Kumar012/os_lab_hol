/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#define DEFAULT_MODE 0644
int main(int argc,char* argv[]){
    if(argc != 2){
        printf("command to use : %s <file name>\n",argv[0]);
        exit(1);
    }
    int fd = open(argv[1],O_EXCL | O_RDONLY,DEFAULT_MODE);
    if(fd < 0){
        printf("file not found\n");
        exit(1);
    }
    int record_number = -1,no_of_rec = -1,record = -1;
    no_of_rec = lseek(fd,0,SEEK_END)/sizeof(int);
    printf("enter record number : ");
    scanf("%d",&record_number);
    if(record_number > no_of_rec){
        printf("record number out of bounds\n");
        exit(1);
    }
    struct flock lock;
    lock.l_pid = getpid();
    lock.l_type = F_RDLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = (record_number-1)*sizeof(int);
    lock.l_len = sizeof(int);
    int stat1 = -1,stat2 = -1,stat3 = -1;
    stat1 = fcntl(fd,F_SETLK,&lock);
    if(stat1 == -1){
        printf("lock wasn't aquired\n");
        exit(1);
    }
    stat2 = lseek(fd,(record_number-1)*sizeof(int),SEEK_SET);
    stat3 = read(fd,&record,sizeof(int));
    printf("record : %d\n",record);
    if(stat2 < 0 || stat3 != sizeof(int)){
        printf("read failed\n");
        exit(1);
    }
    lock.l_type = F_UNLCK;
    stat1 = fcntl(fd,F_SETLK,&lock);
    if(stat1 == -1){
        printf("unlocking failed\n");
        exit(1);
    }
    close(fd);
    return 0;
}