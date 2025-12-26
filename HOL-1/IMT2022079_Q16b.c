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
    struct flock lock;
    lock.l_pid = getpid();
    lock.l_type = F_RDLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = 0;
    int stat1 = -1,stat2 = -1;
    stat1 = fcntl(fd,F_SETLK,&lock);
    if(stat1 == -1){
        printf("file not locked\n");
        exit(1);
    }
    lock.l_type = F_UNLCK;
    char fx = '\0';
    printf("press enter to unlock : ");
    scanf("%c",&fx);
    stat2 = fcntl(fd,F_SETLK,&lock);
    if(stat2 == -1){
        printf("file didnt unlock\n");
        exit(1);
    }
    close(fd);
    return 0;
}