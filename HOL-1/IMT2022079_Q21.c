/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#define DEFAULT_MODE 0644
int main(int argc,char* argv[]){
    if(argc != 3){
        printf("command to use : %s <file name> <phrase to write>\n",argv[0]);
        exit(1);
    }
    int fd = open(argv[1],O_CREAT | O_WRONLY,DEFAULT_MODE);
    if(fd < 0){
        printf("file not opened\n");
        exit(1);
    }
    int x = fork();
    if(x < 0){
        printf("fork failed\n");
        exit(1);
    }
    write(fd,argv[2],strlen(argv[2])*sizeof(char));
    close(fd);
    return 0;
}