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
        printf("use the comand : %s <file name>\n",argv[0]);
        exit(1);
    }
    int fd = open(argv[1],O_CREAT | O_RDONLY,DEFAULT_MODE);
    int mode = fcntl(fd,F_GETFL);
    switch(mode){
        case 32768 :
            printf("O_CREAT | O_RDONLY\n");
            break;
        case 33792 : 
            printf("O_APPEND\n");
            break;
        case 32770 : 
            printf("O_RDWR\n");
            break;
        case 32769 : 
            printf("O_WRONLY\n");
            break;
        default :
            printf("mode = %d\n",mode);
            break;
    }
    close(fd);
    return 0;
}