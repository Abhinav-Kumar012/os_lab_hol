/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#define MAX_LINE_SIZE 1000
int main(int argc,char* argv[]){
    if(argc != 2){
        printf("command to use : %s <file to read>\n",argv[0]);
        exit(1);
    }
    int fd = open(argv[1],O_RDONLY | O_EXCL);
    if(fd < 0){
        printf("file not found\n");
        exit(1);
    }
    char *buff_line = (char*)malloc(MAX_LINE_SIZE * sizeof(char));
    int k = -1;
    while(k!=0){
        k = read(fd,buff_line,MAX_LINE_SIZE);
        printf("%.*s\n",k,buff_line);
    }
    free(buff_line);
    close(fd);
    return 0;
}