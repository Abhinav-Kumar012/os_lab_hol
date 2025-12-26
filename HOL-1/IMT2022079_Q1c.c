/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
int main(int argc,char *argv[]){
    if(argc != 3){
        printf("please enter file name %s <name of fifo file> <mode>\n",argv[0]);
        exit(1);
    }
    int x = 0644;
    int p = sscanf(argv[2],"%d",&x);
    if(p != 1){
        printf("mode is a number like 0644 or 0700\n");
        exit(1);
    }
    int s = mkfifo(argv[1],x);
    if(s!=0){
        printf("fifo file creation failed\n");
    }
    return 0;
}