/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc,char* argv[]){
    if(argc < 2){
        printf("command to use : %s <command> <args>",argv[0]);
        exit(1);
    }
    char* args[argc];
    if(argc > 2){
        for(int i = 1;i < argc;i++){
            args[i-1] = argv[i];
        }
        args[argc - 1] = NULL;
    }
    int stat = execvp(argv[1],args);
    if(stat = -1){
        printf("failed to execute\n");
        exit(1);
    }
    return 0;
}