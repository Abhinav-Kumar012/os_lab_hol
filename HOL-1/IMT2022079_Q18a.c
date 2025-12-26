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
    int fd = open(argv[1],O_CREAT | O_WRONLY,DEFAULT_MODE);
    if(fd < 0){
        printf("file not found\n");
        exit(1);
    }
    int rec = -1;
    struct flock lock;
    lock.l_pid = getpid();
    lock.l_type = F_WRLCK;
    lock.l_whence = SEEK_END;
    lock.l_start = 0;
    lock.l_len = sizeof(int);
    int stat1 = -1,stat2 = -1,stat3 = -1;
    stat1 = fcntl(fd,F_SETLK,&lock);
    if(stat1 == -1){
        printf("lock wasn't aquired\n");
        exit(1);
    }
    printf("enter a record (a number) : ");
    scanf("%d",&rec);
    stat2 = lseek(fd,0,SEEK_END);
    stat3 = write(fd,&rec,sizeof(int));
    if(stat2 < 0 || stat3 != sizeof(int)){
        printf("write failed\n");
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