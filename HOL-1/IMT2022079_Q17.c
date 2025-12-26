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
    int fd = open(argv[1],O_EXCL | O_RDWR,DEFAULT_MODE);
    if(fd < 0){
        printf("file not found\n");
        exit(1);
    }
    int stat1 = -1,stat2 = -1,stat3 = -1,buff = -1;
    struct flock lock;
    lock.l_pid = getpid();
    lock.l_type = F_WRLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = sizeof(int);
    stat1 = fcntl(fd,F_SETLK,&lock);
    if(stat1 == -1){
        printf("locking failed\n");
        exit(1);
    }
    stat2 = lseek(fd,0,SEEK_SET);
    stat3 = read(fd,&buff,sizeof(int));
    if(stat2 != 0 || stat3 != sizeof(int)){
        printf("read failed\n");
        exit(1);
    }
    ++buff;
    printf("new ticket number : %d\n",buff);
    stat2 = lseek(fd,0,SEEK_SET);
    stat3 = write(fd,&buff,sizeof(int));
    if(stat2 != 0 || stat3 != sizeof(int)){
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