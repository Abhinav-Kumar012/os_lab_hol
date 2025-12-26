/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
int main(int argc,char* argv[]){
    if(argc!=3){
        printf("please use command %s <file name> <mode>\n",argv[0]);
        exit(1);
    }
    int mode = -1;
    int x = sscanf(argv[2],"%d",&mode);
    if(x != 1){
        printf("mode must be a integer\n");
        exit(1);
    }
    int p = creat(argv[1],mode);
    if(p==-1){
        printf("file creation failed\n");
        exit(1);
    }
    printf("%d\n",p);
    close(p);
    return 0;
}