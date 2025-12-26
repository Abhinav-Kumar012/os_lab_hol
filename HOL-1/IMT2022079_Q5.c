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
    if(argc!=6){
        printf("command to use : %s <names of 5 files seperated by space>\n",argv[0]);
        exit(1);
    }
    printf("pid : %d\n",getpid());
    while(1){
        for(int i=1;i<=5;i++){
            int fd = open(argv[i],O_CREAT,DEFAULT_MODE);
            if(fd == -1){
                printf("file creation failed\n");
                exit(1);
            }
            close(fd);
        }
    }
    return 0;
}