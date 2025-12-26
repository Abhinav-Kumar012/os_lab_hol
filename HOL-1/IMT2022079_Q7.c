/*
* name - Abhinav Kumar
* roll number - IMT2022079
*/
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>
#define MAX_BUFFER_SIZE 10000
#define DEFAULT_MODE 0644
int main(int argc,char *argv[]){
    if(argc != 3){
        printf("enter file name to read and write from in %s <file to read> <file to copy to>\n",argv[0]);
        exit(1);
    }
    char buff[MAX_BUFFER_SIZE] = {"\0"};
    int rfd = open(argv[1],O_RDONLY | O_EXCL);
    int wfd = open(argv[2],O_CREAT | O_WRONLY,DEFAULT_MODE);
    int x = 0;
    do{
        x = read(rfd,buff,MAX_BUFFER_SIZE*sizeof(char));
        write(wfd,buff,x);
    }while(x == MAX_BUFFER_SIZE*sizeof(char));
    close(rfd);
    close(wfd);
    return 0;
}
