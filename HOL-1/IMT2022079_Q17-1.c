/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#define DEFAULT_MODE 0644
int main(int argc,char* argv[]){
    if(argc != 3){
        printf("command to use : %s <file name> <number to write>\n",argv[0]);
        exit(1);
    }
    int fd = open(argv[1],O_CREAT | O_WRONLY,DEFAULT_MODE);
    if(fd < 0){
        printf("file not opened\n");
        exit(1);
    }
    int num = 0;
    sscanf(argv[2],"%d",&num);
    int stat = write(fd,&num,sizeof(int));
    close(fd);
    if(stat != sizeof(int)){
        printf("write failed\n");
        exit(1);
    }
    return 0;
}