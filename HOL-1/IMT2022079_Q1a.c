/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc, char* argv[]){
    if(argc != 3){
        printf("please mention file names %s <file for making symlink> <name of symlink>\n",argv[0]);
        exit(1);
    }
    int s = symlink(argv[1],argv[2]);
    if(s!=0){
        printf("link creation failed\n");
    }
    return 0;
}